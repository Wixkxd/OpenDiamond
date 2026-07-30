#pragma once

#include <type_traits>

#define MC_VFUNC(return_type, class_type, function_name, ...) \
	int flag_ ## function_name; \
	return_type (*function_name)(class_type *_this, ## __VA_ARGS__)

template<typename Ret, typename Type, typename... Args>
inline Ret mc_call_vfunc(Ret (*func)(Type*, Args...), Type *obj, Args... args)
{
    if (func)
        return func(obj, args...);
    else if constexpr (!std::is_void_v<Ret>)
        return Ret{};
}

namespace mc_ghs
{

struct Signature;

struct VTable
{
public:
    int flag_signature;
    Signature *type_signature;
};

} // namespace mc_ghs
