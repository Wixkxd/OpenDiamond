#pragma once
#ifndef MC_COMMON_H_
#define MC_COMMON_H

#include <assert.h>

#define MC_C_LINKAGE extern "C"
#define MC_LONGCALL __attribute__((longcall))
#define MC_LINK MC_C_LINKAGE MC_LONGCALL
#define MC_LINK_VAR MC_C_LINKAGE

#define MC_UNDEFINED_TYPE(type) unsigned int
#define MC_UNKNOWN_BYTES(bytes)

#define MC_CHECK_SIZE(type, size) static_assert(sizeof(type) == size, #type " has invalid size.")

#define INLINE inline
#define INLINE_CLASS_FUNC inline

#define mcfunc(ret, addr, ...) ((ret (*)(__VA_ARGS__))addr)

#endif