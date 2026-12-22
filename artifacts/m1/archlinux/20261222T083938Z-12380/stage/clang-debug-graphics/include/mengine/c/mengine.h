#ifndef MENGINE_C_API_H
#define MENGINE_C_API_H
#include <stdint.h>
#if defined(_WIN32) && defined(MENGINE_C_SHARED)
# if defined(MENGINE_C_BUILD)
#  define MENGINE_C_API __declspec(dllexport)
# else
#  define MENGINE_C_API __declspec(dllimport)
# endif
#elif defined(__GNUC__)
# define MENGINE_C_API __attribute__((visibility("default")))
#else
# define MENGINE_C_API
#endif
#ifdef __cplusplus
extern "C" {
#endif
#define MENGINE_C_ABI_VERSION 1u
typedef struct mengine_context mengine_context;
typedef enum mengine_status { MENGINE_OK=0, MENGINE_ERROR_INVALID_ARGUMENT=1, MENGINE_ERROR_INIT=2, MENGINE_ERROR_RUNTIME=3 } mengine_status;
typedef struct mengine_config_v1 { uint32_t struct_size; uint32_t abi_version; const char* application_name_utf8; int32_t width; int32_t height; uint8_t create_window; } mengine_config_v1;
MENGINE_C_API uint32_t mengine_abi_version(void);
MENGINE_C_API mengine_status mengine_context_create(const mengine_config_v1*,mengine_context** out_context);
MENGINE_C_API void mengine_context_destroy(mengine_context*);
#ifdef __cplusplus
}
#endif
#endif
