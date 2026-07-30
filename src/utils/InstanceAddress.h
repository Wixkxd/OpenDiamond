#pragma once

#ifdef __COMPILE_CEMU__
#define IA(v) ((v) - 0x502200ULL)
#else
#define IA(v) (v)
#endif

extern unsigned long long operator""_IA(unsigned long long v);
