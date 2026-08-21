#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>

#define PROTOCOL_VERSION 1

typedef struct
{
    uint32_t version;
    uint32_t frame_number;
    uint32_t width;
    uint32_t height;
    uint32_t frame_size;
} FrameHeader;

#endif
