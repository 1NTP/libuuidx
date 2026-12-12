#include "uuidx.h"

#include <stdio.h>
#include <string.h>

int main(void) {
    char uuid[37];
    int result;

    if (uuidx_generate(NULL, sizeof(uuid)) != -1) {
        fprintf(stderr, "Expected NULL output to fail\n");
        return 1;
    }
    if (uuidx_generate(uuid, sizeof(uuid) - 1) != -1) {
        fprintf(stderr, "Expected a short buffer to fail\n");
        return 1;
    }

    result = uuidx_generate(uuid, sizeof(uuid));
    if (result != 0) {
        fprintf(stderr, "UUID generation failed\n");
        return 1;
    }
    if (strlen(uuid) != 36 || uuid[8] != '-' || uuid[13] != '-' ||
        uuid[18] != '-' || uuid[23] != '-' || uuid[14] != '4' ||
        (uuid[19] != '8' && uuid[19] != '9' &&
         uuid[19] != 'a' && uuid[19] != 'b')) {
        fprintf(stderr, "Generated UUID has an invalid format: %s\n", uuid);
        return 1;
    }

    printf("Generated UUID: %s\n", uuid);
    return 0;
}