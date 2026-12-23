#pragma once
#if defined(_WIN32)
# if defined(MENGINE_SHARED_BUILD)
#  define MENGINE_API __declspec(dllexport)
# elif defined(MENGINE_SHARED_USE)
#  define MENGINE_API __declspec(dllimport)
# else
#  define MENGINE_API
# endif
#elif defined(MENGINE_SHARED_BUILD)
# define MENGINE_API __attribute__((visibility("default")))
#else
# define MENGINE_API
#endif
