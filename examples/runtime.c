#include <dlfcn.h>
#include <stddef.h>
#include <stdio.h>

typedef int (*generate_function)(char *, size_t);

int main(void) {
    void *handle = dlopen("./build/libuuidx.so", RTLD_NOW);
    generate_function generate;
    const char *error;
    char uuid[37];

    if (!handle) {
        fprintf(stderr, "%s\n", dlerror());
        return 1;
    }

    dlerror();
    generate = (generate_function)dlsym(handle, "uuidx_generate");
    error = dlerror();
    if (error != NULL || generate == NULL) {
        fprintf(stderr, "%s\n", error != NULL ? error : "Function not found");
        dlclose(handle);
        return 1;
    }

    if (generate(uuid, sizeof(uuid)) != 0) {
        fprintf(stderr, "UUID generation failed\n");
        dlclose(handle);
        return 1;
    }
    printf("%s\n", uuid);

    if (dlclose(handle) != 0) {
        fprintf(stderr, "%s\n", dlerror());
        return 1;
    }

    return 0;
}