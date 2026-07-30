
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define EXPORT_DECL(res, func, ...)     res (* func)(__VA_ARGS__) __attribute__((section(".data"))) = 0;

extern void (* addr_PrepareTitle_hook)(void) __attribute__((section(".data")));

void InitOSPatcher();

#ifdef __cplusplus
}
#endif