#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define FRAME_SIZE 614400

static int recv_all(int fd, void *buffer, size_t length)
{
    size_t received = 0;
    char *ptr = buffer;

    while (received < length) {

        ssize_t n = recv(
            fd,
            ptr + received,
            length - received,
            0
        );

        if (n == 0)
            return 0;

        if (n < 0) {

            if (errno == EINTR)
                continue;

            perror("recv");
            return -1;
        }

        received += n;
    }

    return 1;
}

int main(void)
{
    int server_fd;
    int client_fd;

    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;

    socklen_t client_len = sizeof(client_addr);

    unsigned char *frame =
        malloc(FRAME_SIZE);

    if (!frame) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    server_fd = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    if (server_fd < 0) {
        perror("socket");
        free(frame);
        return EXIT_FAILURE;
    }

    int opt = 1;

    setsockopt(
        server_fd,
        SOL_SOCKET,
        SO_REUSEADDR,
        &opt,
        sizeof(opt)
    );

    memset(
        &server_addr,
        0,
        sizeof(server_addr)
    );

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(
        server_fd,
        (struct sockaddr *)&server_addr,
        sizeof(server_addr)
    ) < 0) {

        perror("bind");

        close(server_fd);
        free(frame);

        return EXIT_FAILURE;
    }

    if (listen(server_fd, 1) < 0) {

        perror("listen");

        close(server_fd);
        free(frame);

        return EXIT_FAILURE;
    }

    printf("\n");
    printf("====================================\n");
    printf(" Camera TCP Receiver\n");
    printf("====================================\n");
    printf("IP address : 192.168.1.20\n");
    printf("TCP port   : %d\n", PORT);
    printf("Frame size : %d bytes\n", FRAME_SIZE);
    printf("\n");

    printf("Waiting for Fedora sender...\n");

    client_fd = accept(
        server_fd,
        (struct sockaddr *)&client_addr,
        &client_len
    );

    if (client_fd < 0) {

        perror("accept");

        close(server_fd);
        free(frame);

        return EXIT_FAILURE;
    }

    printf("Fedora sender connected!\n");

    for (int frame_number = 1;
         frame_number <= 100;
         frame_number++) {

        int result =
            recv_all(
                client_fd,
                frame,
                FRAME_SIZE
            );

        if (result <= 0) {

            printf("Connection closed.\n");
            break;
        }

        uint64_t sum = 0;

        for (size_t i = 0;
             i < FRAME_SIZE;
             i += 2) {

            sum += frame[i];
        }

        double average_y =
            (double)sum /
            (FRAME_SIZE / 2);

        printf(
            "Frame %3d received | "
            "%d bytes | "
            "average Y = %.2f\n",
            frame_number,
            FRAME_SIZE,
            average_y
        );

        if (frame_number == 1) {

            FILE *file =
                fopen(
                    "../data/received/"
                    "received_frame_000.yuyv",
                    "wb"
                );

            if (file) {

                fwrite(
                    frame,
                    1,
                    FRAME_SIZE,
                    file
                );

                fclose(file);

                printf(
                    "First frame saved.\n"
                );
            }
        }
    }

    close(client_fd);
    close(server_fd);

    free(frame);

    printf("\nReceiver finished.\n");

    return EXIT_SUCCESS;
}
