#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include "../common/config.h"

static int send_all(
    int fd,
    const void *buffer,
    size_t length
)
{
    size_t sent = 0;

    const char *ptr = buffer;

    while (sent < length) {

        ssize_t n = send(
            fd,
            ptr + sent,
            length - sent,
            0
        );

        if (n < 0) {

            if (errno == EINTR)
                continue;

            perror("send");
            return -1;
        }

        if (n == 0)
            return -1;

        sent += n;
    }

    return 0;
}

int main(void)
{
    int sock;

    struct sockaddr_in server;

    sock = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(
        &server,
        0,
        sizeof(server)
    );

    server.sin_family = AF_INET;
    server.sin_port = htons(TCP_PORT);

    if (inet_pton(
        AF_INET,
        SERVER_IP,
        &server.sin_addr
    ) != 1) {

        fprintf(stderr, "Invalid server IP\n");

        close(sock);

        return EXIT_FAILURE;
    }

    printf("Connecting to %s:%d...\n",
           SERVER_IP,
           TCP_PORT);

    if (connect(
        sock,
        (struct sockaddr *)&server,
        sizeof(server)
    ) < 0) {

        perror("connect");

        close(sock);

        return EXIT_FAILURE;
    }

    printf("Connected to receiver.\n");

    /*
     * Camera data will be connected here
     * after we integrate the working V4L2
     * capture program.
     */

    printf("TCP sender ready.\n");

    close(sock);

    return EXIT_SUCCESS;
}
