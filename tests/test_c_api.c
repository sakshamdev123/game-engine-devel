#include "mengine/c/mengine.h"
#include <stdio.h>

int main(void) {
    if (mengine_abi_version() != MENGINE_C_ABI_VERSION) {
        fprintf(stderr, "C ABI version mismatch\n");
        return 1;
    }

    mengine_config_v1 config = {0};
    config.struct_size = (uint32_t)sizeof(config);
    config.abi_version = MENGINE_C_ABI_VERSION;
    config.application_name_utf8 = "MEngine C ABI test";
    config.width = 160;
    config.height = 90;
    config.create_window = 0;

    mengine_context* context = NULL;
    if (mengine_context_create(&config, &context) != MENGINE_OK || context == NULL) {
        fprintf(stderr, "C ABI context creation failed\n");
        return 2;
    }
    mengine_context_destroy(context);

    config.abi_version = MENGINE_C_ABI_VERSION + 1;
    if (mengine_context_create(&config, &context) != MENGINE_ERROR_INVALID_ARGUMENT) {
        fprintf(stderr, "C ABI version guard did not reject an incompatible config\n");
        return 3;
    }
    config.abi_version = MENGINE_C_ABI_VERSION;
    config.struct_size = 0;
    if (mengine_context_create(&config, &context) != MENGINE_ERROR_INVALID_ARGUMENT) {
        fprintf(stderr, "C ABI size guard did not reject a truncated config\n");
        return 4;
    }
    if (mengine_context_create(NULL, &context) != MENGINE_ERROR_INVALID_ARGUMENT ||
        mengine_context_create(&config, NULL) != MENGINE_ERROR_INVALID_ARGUMENT) {
        fprintf(stderr, "C ABI null-argument guard failed\n");
        return 5;
    }
    puts("C ABI tests passed");
    return 0;
}
