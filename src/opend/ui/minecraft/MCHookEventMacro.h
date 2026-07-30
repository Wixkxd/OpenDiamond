#pragma once

#include <vector>

#include <boost/preprocessor.hpp>
#include "libs/hook/InjectFunc.hpp"

// 型のみを抽出するヘルパーマクロ
#define MC_HOOK_EVENT_GET_TYPE(r, data, elem) BOOST_PP_TUPLE_ELEM(2, 0, elem)
// 変数名のみを抽出するヘルパーマクロ
#define MC_HOOK_EVENT_GET_NAME(r, data, elem) BOOST_PP_TUPLE_ELEM(2, 1, elem)

// タイプリストを生成
#define MC_HOOK_EVENT_TYPES(vars) \
    BOOST_PP_SEQ_ENUM(BOOST_PP_SEQ_TRANSFORM(MC_HOOK_EVENT_GET_TYPE, _, vars))

// 名前リストを生成
#define MC_HOOK_EVENT_NAMES(vars) \
    BOOST_PP_SEQ_ENUM(BOOST_PP_SEQ_TRANSFORM(MC_HOOK_EVENT_GET_NAME, _, vars))

// 型と変数名を結合するヘルパーマクロ
#define MC_HOOK_EVENT_CONCAT_TYPE_NAME(r, data, elem) \
    BOOST_PP_TUPLE_ELEM(2, 0, elem)                   \
    BOOST_PP_TUPLE_ELEM(2, 1, elem)

// タイプと名前を組み合わせるマクロ
#define MC_HOOK_EVENT_TYPES_AND_NAMES(vars) \
    BOOST_PP_SEQ_ENUM(BOOST_PP_SEQ_TRANSFORM(MC_HOOK_EVENT_CONCAT_TYPE_NAME, _, vars))

// 各タイプを出力するマクロ
#define MC_HOOK_EVENT_OUTPUT_TYPE(r, data, elem) \
    BOOST_PP_STRINGIZE(BOOST_PP_TUPLE_ELEM(2, 0, elem))

#define MC_HOOK_EVENT_SET_REGISTER 12

#define MC_HOOK_EVENT_DEFINE(func, addr, retType, vars)                                     \
    struct func##_Hook_Registrar {                                                          \
        func##_Hook_Registrar() {                                                           \
            func##_Hook_GetInstance();                                                      \
        }                                                                                   \
    };                                                                                      \
    func##_Hook_Registrar func##_Hook_Registrar_obj;                                        \
    virtual void func##_Hook_GetArg(MC_HOOK_EVENT_TYPES(vars)) {}                           \
    virtual void func##_Hook_BeginCall() {}                                                 \
    virtual void func##_Hook_EndCall() {}                                                   \
    virtual void func##_Hook_GetResult(retType &data) {}                                    \
    virtual bool func##_Hook_SkipReal() { return false; }                                   \
    static hook::ReplaceFunc<retType, MC_HOOK_EVENT_TYPES(vars)> *func##_Hook_GetInstance() \
    {                                                                                       \
        static hook::ReplaceFunc<retType, MC_HOOK_EVENT_TYPES(vars)> func##_Obj;            \
        static int inited{-1};                                                              \
        if (inited != 2253)                                                                 \
        {                                                                                   \
            func##_Obj.init();                                                              \
            inited = 2253;                                                                  \
            func##_Obj.replace(addr, func##_Func, MC_HOOK_EVENT_SET_REGISTER);              \
        }                                                                                   \
        return &func##_Obj;                                                                 \
    }                                                                                       \
    static retType func##_Func(MC_HOOK_EVENT_TYPES_AND_NAMES(vars))                         \
    {                                                                                       \
        auto eventHandles = RetrieveHandlersSnapshot();                                      \
        bool stopReal = false;                                                              \
        retType result;                                                                     \
        for (auto &eventHandle : eventHandles)                                              \
        {                                                                                   \
            eventHandle->func##_Hook_GetArg(MC_HOOK_EVENT_NAMES(vars));                     \
            eventHandle->func##_Hook_BeginCall();                                           \
            if (!stopReal && eventHandle->func##_Hook_SkipReal())                           \
                stopReal = true;                                                            \
        }                                                                                   \
        if (!stopReal)                                                                      \
            result = func##_Hook_GetInstance()->real(MC_HOOK_EVENT_NAMES(vars));            \
        for (auto &eventHandle : eventHandles)                                              \
        {                                                                                   \
            eventHandle->func##_Hook_GetResult(result);                                     \
            eventHandle->func##_Hook_EndCall();                                             \
        }                                                                                   \
        return result;                                                                      \
    }

#define MC_HOOK_EVENT_DEFINE_PRECHECK(func, addr, retType, vars, precheck)                  \
    struct func##_Hook_Registrar {                                                          \
        func##_Hook_Registrar() {                                                           \
            func##_Hook_GetInstance();                                                      \
        }                                                                                   \
    };                                                                                      \
    func##_Hook_Registrar func##_Hook_Registrar_obj;                                        \
    virtual void func##_Hook_GetArg(MC_HOOK_EVENT_TYPES(vars)) {}                           \
    virtual void func##_Hook_BeginCall() {}                                                 \
    virtual void func##_Hook_EndCall() {}                                                   \
    virtual void func##_Hook_GetResult(retType &data) {}                                    \
    virtual bool func##_Hook_SkipReal() { return false; }                                   \
    static hook::ReplaceFunc<retType, MC_HOOK_EVENT_TYPES(vars)> *func##_Hook_GetInstance() \
    {                                                                                       \
        static hook::ReplaceFunc<retType, MC_HOOK_EVENT_TYPES(vars)> func##_Obj;            \
        static int inited{-1};                                                              \
        if (inited != 2253)                                                                 \
        {                                                                                   \
            func##_Obj.init();                                                              \
            inited = 2253;                                                                  \
            func##_Obj.replace(addr, func##_Func, MC_HOOK_EVENT_SET_REGISTER);              \
        }                                                                                   \
        return &func##_Obj;                                                                 \
    }                                                                                       \
    static retType func##_Func(MC_HOOK_EVENT_TYPES_AND_NAMES(vars))                         \
    {                                                                                       \
        precheck                                                                            \
        auto eventHandles = RetrieveHandlersSnapshot();                                      \
        bool stopReal = false;                                                              \
        retType result;                                                                     \
        for (auto &eventHandle : eventHandles)                                              \
        {                                                                                   \
            eventHandle->func##_Hook_GetArg(MC_HOOK_EVENT_NAMES(vars));                     \
            eventHandle->func##_Hook_BeginCall();                                           \
            if (!stopReal && eventHandle->func##_Hook_SkipReal())                           \
                stopReal = true;                                                            \
        }                                                                                   \
        if (!stopReal)                                                                      \
            result = func##_Hook_GetInstance()->real(MC_HOOK_EVENT_NAMES(vars));            \
        for (auto &eventHandle : eventHandles)                                              \
        {                                                                                   \
            eventHandle->func##_Hook_GetResult(result);                                     \
            eventHandle->func##_Hook_EndCall();                                             \
        }                                                                                   \
        return result;                                                                      \
    }

#define MC_HOOK_EVENT_VOID_DEFINE(func, addr, vars)                                         \
    struct func##_Hook_Registrar {                                                          \
        func##_Hook_Registrar() {                                                           \
            func##_Hook_GetInstance();                                                      \
        }                                                                                   \
    };                                                                                      \
    func##_Hook_Registrar func##_Hook_Registrar_obj;                                        \
    virtual void func##_Hook_GetArg(MC_HOOK_EVENT_TYPES(vars)) {}                           \
    virtual void func##_Hook_BeginCall() {}                                                 \
    virtual void func##_Hook_EndCall() {}                                                   \
    virtual bool func##_Hook_SkipReal() { return false; }                                   \
    static hook::ReplaceFunc<void, MC_HOOK_EVENT_TYPES(vars)> *func##_Hook_GetInstance()    \
    {                                                                                       \
        static hook::ReplaceFunc<void, MC_HOOK_EVENT_TYPES(vars)> func##_Obj;               \
        static int inited{-1};                                                              \
        if (inited != 2253)                                                                 \
        {                                                                                   \
            func##_Obj.init();                                                              \
            inited = 2253;                                                                  \
            func##_Obj.replace(addr, func##_Func, MC_HOOK_EVENT_SET_REGISTER);              \
        }                                                                                   \
        return &func##_Obj;                                                                 \
    }                                                                                       \
    static void func##_Func(MC_HOOK_EVENT_TYPES_AND_NAMES(vars))                            \
    {                                                                                       \
        auto eventHandles = RetrieveHandlersSnapshot();                                      \
        bool stopReal = false;                                                              \
        for (auto &eventHandle : eventHandles)                                              \
        {                                                                                   \
            eventHandle->func##_Hook_GetArg(MC_HOOK_EVENT_NAMES(vars));                     \
            eventHandle->func##_Hook_BeginCall();                                           \
            if (!stopReal && eventHandle->func##_Hook_SkipReal())                           \
                stopReal = true;                                                            \
        }                                                                                   \
        if (!stopReal)                                                                      \
            func##_Hook_GetInstance()->real(MC_HOOK_EVENT_NAMES(vars));                     \
        for (auto &eventHandle : eventHandles)                                              \
        {                                                                                   \
            eventHandle->func##_Hook_EndCall();                                             \
        }                                                                                   \
    }

#define MC_HOOK_EVENT_VOID_DEFINE_PRECHECK(func, addr, vars, precheck)                      \
    struct func##_Hook_Registrar {                                                          \
        func##_Hook_Registrar() {                                                           \
            func##_Hook_GetInstance();                                                      \
        }                                                                                   \
    };                                                                                      \
    func##_Hook_Registrar func##_Hook_Registrar_obj;                                        \
    virtual void func##_Hook_GetArg(MC_HOOK_EVENT_TYPES(vars)) {}                           \
    virtual void func##_Hook_BeginCall() {}                                                 \
    virtual void func##_Hook_EndCall() {}                                                   \
    virtual bool func##_Hook_SkipReal() { return false; }                                   \
    static hook::ReplaceFunc<void, MC_HOOK_EVENT_TYPES(vars)> *func##_Hook_GetInstance()    \
    {                                                                                       \
        static hook::ReplaceFunc<void, MC_HOOK_EVENT_TYPES(vars)> func##_Obj;               \
        static int inited{-1};                                                              \
        if (inited != 2253)                                                                 \
        {                                                                                   \
            func##_Obj.init();                                                              \
            inited = 2253;                                                                  \
            func##_Obj.replace(addr, func##_Func, MC_HOOK_EVENT_SET_REGISTER);              \
        }                                                                                   \
        return &func##_Obj;                                                                 \
    }                                                                                       \
    static void func##_Func(MC_HOOK_EVENT_TYPES_AND_NAMES(vars))                            \
    {                                                                                       \
        precheck                                                                            \
        auto eventHandles = RetrieveHandlersSnapshot();                                      \
        bool stopReal = false;                                                              \
        for (auto &eventHandle : eventHandles)                                              \
        {                                                                                   \
            eventHandle->func##_Hook_GetArg(MC_HOOK_EVENT_NAMES(vars));                     \
            eventHandle->func##_Hook_BeginCall();                                           \
            if (!stopReal && eventHandle->func##_Hook_SkipReal())                           \
                stopReal = true;                                                            \
        }                                                                                   \
        if (!stopReal)                                                                      \
            func##_Hook_GetInstance()->real(MC_HOOK_EVENT_NAMES(vars));                     \
        for (auto &eventHandle : eventHandles)                                              \
        {                                                                                   \
            eventHandle->func##_Hook_EndCall();                                             \
        }                                                                                   \
    }


// 参照付き版-----------------------------------------------------------------------------

// 型だけを抽出
#define MC_HOOK_EVENT_REF_GET_TYPE(r, data, elem) BOOST_PP_TUPLE_ELEM(3, 0, elem)
// 名前だけを抽出
#define MC_HOOK_EVENT_REF_GET_NAME(r, data, elem) BOOST_PP_TUPLE_ELEM(3, 1, elem)
// refフラグを抽出
#define MC_HOOK_EVENT_REF_GET_REF(r, data, elem) BOOST_PP_TUPLE_ELEM(3, 2, elem)

// ref付き型を出力 (ref=0なら & を付ける, ref=1ならそのまま)
#define MC_HOOK_EVENT_REF_GET_TYPE_RET(r, data, elem) \
    BOOST_PP_IIF(BOOST_PP_TUPLE_ELEM(3, 2, elem), \
        BOOST_PP_TUPLE_ELEM(3, 0, elem),          /* ref=1 → そのまま */ \
        BOOST_PP_TUPLE_ELEM(3, 0, elem)&)         /* ref=0 → & を付与 */

// タイプ列
#define MC_HOOK_EVENT_REF_TYPES(vars) \
    BOOST_PP_SEQ_ENUM(BOOST_PP_SEQ_TRANSFORM(MC_HOOK_EVENT_REF_GET_TYPE, _, vars))

// タイプ列 (参照付き)
#define MC_HOOK_EVENT_REF_TYPES_RET(vars) \
    BOOST_PP_SEQ_ENUM(BOOST_PP_SEQ_TRANSFORM(MC_HOOK_EVENT_REF_GET_TYPE_RET, _, vars))

// 名前列
#define MC_HOOK_EVENT_REF_NAMES(vars) \
    BOOST_PP_SEQ_ENUM(BOOST_PP_SEQ_TRANSFORM(MC_HOOK_EVENT_REF_GET_NAME, _, vars))

// 型と変数名を結合するヘルパーマクロ
#define MC_HOOK_EVENT_REF_CONCAT_TYPE_NAME(r, data, elem) \
    BOOST_PP_TUPLE_ELEM(3, 0, elem)                   \
    BOOST_PP_TUPLE_ELEM(3, 1, elem)

// タイプと名前を組み合わせるマクロ
#define MC_HOOK_EVENT_REF_TYPES_AND_NAMES(vars) \
    BOOST_PP_SEQ_ENUM(BOOST_PP_SEQ_TRANSFORM(MC_HOOK_EVENT_REF_CONCAT_TYPE_NAME, _, vars))

#define MC_HOOK_EVENT_REF_DEFINE(func, addr, retType, vars)                                     \
    struct func##_Hook_Registrar {                                                              \
        func##_Hook_Registrar() {                                                               \
            func##_Hook_GetInstance();                                                          \
        }                                                                                       \
    };                                                                                          \
    func##_Hook_Registrar func##_Hook_Registrar_obj;                                            \
    virtual void func##_Hook_GetArg(MC_HOOK_EVENT_REF_TYPES_RET(vars)) {}                       \
    virtual void func##_Hook_BeginCall() {}                                                     \
    virtual void func##_Hook_EndCall() {}                                                       \
    virtual void func##_Hook_GetResult(retType &data) {}                                        \
    virtual bool func##_Hook_SkipReal() { return false; }                                       \
    static hook::ReplaceFunc<retType, MC_HOOK_EVENT_REF_TYPES(vars)> *func##_Hook_GetInstance() \
    {                                                                                           \
        static hook::ReplaceFunc<retType, MC_HOOK_EVENT_REF_TYPES(vars)> func##_Obj;            \
        static int inited{-1};                                                                  \
        if (inited != 2253)                                                                     \
        {                                                                                       \
            func##_Obj.init();                                                                  \
            inited = 2253;                                                                      \
            func##_Obj.replace(addr, func##_Func, MC_HOOK_EVENT_SET_REGISTER);                  \
        }                                                                                       \
        return &func##_Obj;                                                                     \
    }                                                                                           \
    static retType func##_Func(MC_HOOK_EVENT_REF_TYPES_AND_NAMES(vars))                         \
    {                                                                                           \
        auto eventHandles = RetrieveHandlersSnapshot();                                          \
        bool stopReal = false;                                                                  \
        retType result;                                                                         \
        for (auto &eventHandle : eventHandles)                                                  \
        {                                                                                       \
            eventHandle->func##_Hook_GetArg(MC_HOOK_EVENT_REF_NAMES(vars));                     \
            eventHandle->func##_Hook_BeginCall();                                               \
            if (!stopReal && eventHandle->func##_Hook_SkipReal())                               \
                stopReal = true;                                                                \
        }                                                                                       \
        if (!stopReal)                                                                          \
            result = func##_Hook_GetInstance()->real(MC_HOOK_EVENT_REF_NAMES(vars));            \
        for (auto &eventHandle : eventHandles)                                                  \
        {                                                                                       \
            eventHandle->func##_Hook_GetResult(result);                                         \
            eventHandle->func##_Hook_EndCall();                                                 \
        }                                                                                       \
        return result;                                                                          \
    }

#define MC_HOOK_EVENT_VOID_REF_DEFINE(func, addr, vars)                                         \
    struct func##_Hook_Registrar {                                                              \
        func##_Hook_Registrar() {                                                               \
            func##_Hook_GetInstance();                                                          \
        }                                                                                       \
    };                                                                                          \
    func##_Hook_Registrar func##_Hook_Registrar_obj;                                            \
    virtual void func##_Hook_GetArg(MC_HOOK_EVENT_REF_TYPES_RET(vars)) {}                       \
    virtual void func##_Hook_BeginCall() {}                                                     \
    virtual void func##_Hook_EndCall() {}                                                       \
    virtual bool func##_Hook_SkipReal() { return false; }                                       \
    static hook::ReplaceFunc<void, MC_HOOK_EVENT_REF_TYPES(vars)> *func##_Hook_GetInstance()    \
    {                                                                                           \
        static hook::ReplaceFunc<void, MC_HOOK_EVENT_REF_TYPES(vars)> func##_Obj;               \
        static int inited{-1};                                                                  \
        if (inited != 2253)                                                                     \
        {                                                                                       \
            func##_Obj.init();                                                                  \
            inited = 2253;                                                                      \
            func##_Obj.replace(addr, func##_Func, MC_HOOK_EVENT_SET_REGISTER);                  \
        }                                                                                       \
        return &func##_Obj;                                                                     \
    }                                                                                           \
    static void func##_Func(MC_HOOK_EVENT_REF_TYPES_AND_NAMES(vars))                            \
    {                                                                                           \
        auto eventHandles = RetrieveHandlersSnapshot();                                          \
        bool stopReal = false;                                                                  \
        for (auto &eventHandle : eventHandles)                                                  \
        {                                                                                       \
            eventHandle->func##_Hook_GetArg(MC_HOOK_EVENT_REF_NAMES(vars));                     \
            eventHandle->func##_Hook_BeginCall();                                               \
            if (!stopReal && eventHandle->func##_Hook_SkipReal())                               \
                stopReal = true;                                                                \
        }                                                                                       \
        if (!stopReal)                                                                          \
            func##_Hook_GetInstance()->real(MC_HOOK_EVENT_REF_NAMES(vars));                     \
        for (auto &eventHandle : eventHandles)                                                  \
        {                                                                                       \
            eventHandle->func##_Hook_EndCall();                                                 \
        }                                                                                       \
    }

#define MC_HOOK_EVENT_INJECT_DEFINE(func, addr)                                                             \
    struct func##_Hook_Registrar {                                                                          \
        func##_Hook_Registrar() {                                                                           \
            func##_Hook_GetInstance();                                                                      \
        }                                                                                                   \
    };                                                                                                      \
    func##_Hook_Registrar func##_Hook_Registrar_obj;                                                        \
    virtual void func##_Hook_Call() {}                                                                      \
    static hook::InjectFunc *func##_Hook_GetInstance()                                                      \
    {                                                                                                       \
        static hook::InjectFunc func##_Obj;                                                                 \
        static int inited{-1};                                                                              \
        if (inited != 2253)                                                                                 \
        {                                                                                                   \
            func##_Obj.init();                                                                              \
            inited = 2253;                                                                                  \
            func##_Obj.inject(addr, (hook::InjectFunc::FuncType)func##_Func, MC_HOOK_EVENT_SET_REGISTER);   \
        }                                                                                                   \
        return &func##_Obj;                                                                                 \
    }                                                                                                       \
    static void func##_Func()                                                                               \
    {                                                                                                       \
        auto eventHandles = RetrieveHandlersSnapshot();                                                        \
        for (auto &eventHandle : eventHandles)                                                              \
        {                                                                                                   \
            eventHandle->func##_Hook_Call();                                                                \
        }                                                                                                   \
    }

