#define _GNU_SOURCE
#include "uuidx.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/random.h>

int uuidx_generate(char *output, size_t size) {
    uint8_t bytes[16];
    size_t offset = 0;
    int written;

    if (output == NULL || size < 37)
        return -1;

    while (offset < sizeof(bytes)) {
        ssize_t result = getrandom(bytes + offset, sizeof(bytes) - offset, 0);

        if (result < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (result == 0)
            return -1;

        offset += (size_t)result;
    }

    bytes[6] = (uint8_t)((bytes[6] & 0x0f) | 0x40);
    bytes[8] = (uint8_t)((bytes[8] & 0x3f) | 0x80);

    written = snprintf(
        output, size,
        "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        bytes[0], bytes[1], bytes[2], bytes[3],
        bytes[4], bytes[5],
        bytes[6], bytes[7],
        bytes[8], bytes[9],
        bytes[10], bytes[11], bytes[12],
        bytes[13], bytes[14], bytes[15]
    );

    return written == 36 ? 0 : -1;
}