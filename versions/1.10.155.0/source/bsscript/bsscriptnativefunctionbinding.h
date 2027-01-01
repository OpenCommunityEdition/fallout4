#pragma once
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"

// Binding functions of the game to scripts. The function for NAME of the script type OBJECT is called
//     mem_OBJECT_NAME          when scripts call it on an object, which is a CLASS in the game,
//     st_OBJECT_NAME           when they call it on the script type alone,
//     latentMem_, latentST_    when the script waits until the game calls IVirtualMachine::ReturnFromLatent.
// After the name come the type that the script gets and those of the N parameters. What takes only one expression can be written in place,
// with the parameters arg1, arg2... All of them bind to apVM.

namespace BSScript {

// The machine that the macros bind to. The long registration functions depend on this step: the compiler inlines only so much into one
// function.
inline IVirtualMachine *QBindTarget(const BSTSmartPointer<IVirtualMachine> &apVM) {
    return GetPtr(apVM);
}

}  // namespace BSScript

#define BIND_MEM(N, CLASS, OBJECT, NAME, ...)                                                                                              \
    BSScript::QBindTarget(apVM)->BindNativeMethod(                                                                                         \
        new BSScript::NativeFunction##N<CLASS, __VA_ARGS__>(#NAME, #OBJECT, mem_##OBJECT##_##NAME, apVM))

#define BIND_STATIC(N, OBJECT, NAME, ...)                                                                                                  \
    BSScript::QBindTarget(apVM)->BindNativeMethod(                                                                                         \
        new BSScript::NativeFunction##N<BSScript::StaticFunctionTag, __VA_ARGS__>(#NAME, #OBJECT, st_##OBJECT##_##NAME, apVM))

#define BIND_LATENT_MEM(N, CLASS, OBJECT, NAME, ...)                                                                                       \
    BSScript::QBindTarget(apVM)->BindNativeMethod(                                                                                         \
        new BSScript::NativeLatentFunction##N<CLASS, __VA_ARGS__>(#NAME, #OBJECT, latentMem_##OBJECT##_##NAME, apVM))

#define BIND_LATENT_STATIC(N, OBJECT, NAME, ...)                                                                                           \
    BSScript::QBindTarget(apVM)->BindNativeMethod(                                                                                         \
        new BSScript::NativeLatentFunction##N<BSScript::StaticFunctionTag, __VA_ARGS__>(#NAME, #OBJECT, latentST_##OBJECT##_##NAME, apVM))

#define BIND_INLINE_IMPL(N, KIND, CLASS, SELF, OBJECT, NAME, TYPES, PARAMS, ...)                                                           \
    struct KIND##_##OBJECT##_##NAME {                                                                                                      \
        static BIND_FIRST TYPES OBJECT##_##NAME(BSScript::IVirtualMachine *, unsigned int, SELF BIND_UNWRAP PARAMS) { __VA_ARGS__; }       \
    };                                                                                                                                     \
    BSScript::QBindTarget(apVM)->BindNativeMethod(                                                                                         \
        new BSScript::NativeFunction##N<CLASS, BIND_UNWRAP TYPES>(#NAME, #OBJECT, KIND##_##OBJECT##_##NAME::OBJECT##_##NAME, apVM))

#define BIND_UNWRAP(...) __VA_ARGS__
#define BIND_FIRST(FIRST, ...) FIRST

#define BIND_INLINE_MEM_0(CLASS, OBJECT, NAME, RETURN, ...)                                                                                \
    BIND_INLINE_IMPL(0, mem, CLASS, CLASS *apSelf, OBJECT, NAME, (RETURN), (), __VA_ARGS__)
#define BIND_INLINE_MEM_1(CLASS, OBJECT, NAME, RETURN, P1, ...)                                                                            \
    BIND_INLINE_IMPL(1, mem, CLASS, CLASS *apSelf, OBJECT, NAME, (RETURN, P1), (, P1 arg1), __VA_ARGS__)
#define BIND_INLINE_MEM_2(CLASS, OBJECT, NAME, RETURN, P1, P2, ...)                                                                        \
    BIND_INLINE_IMPL(2, mem, CLASS, CLASS *apSelf, OBJECT, NAME, (RETURN, P1, P2), (, P1 arg1, P2 arg2), __VA_ARGS__)
#define BIND_INLINE_MEM_3(CLASS, OBJECT, NAME, RETURN, P1, P2, P3, ...)                                                                    \
    BIND_INLINE_IMPL(3, mem, CLASS, CLASS *apSelf, OBJECT, NAME, (RETURN, P1, P2, P3), (, P1 arg1, P2 arg2, P3 arg3), __VA_ARGS__)
#define BIND_INLINE_MEM_5(CLASS, OBJECT, NAME, RETURN, P1, P2, P3, P4, P5, ...)                                                            \
    BIND_INLINE_IMPL(5, mem, CLASS, CLASS *apSelf, OBJECT, NAME, (RETURN, P1, P2, P3, P4, P5),                                             \
                     (, P1 arg1, P2 arg2, P3 arg3, P4 arg4, P5 arg5), __VA_ARGS__)

#define BIND_INLINE_STATIC_0(OBJECT, NAME, RETURN, ...)                                                                                    \
    BIND_INLINE_IMPL(0, st, BSScript::StaticFunctionTag, void *, OBJECT, NAME, (RETURN), (), __VA_ARGS__)
#define BIND_INLINE_STATIC_1(OBJECT, NAME, RETURN, P1, ...)                                                                                \
    BIND_INLINE_IMPL(1, st, BSScript::StaticFunctionTag, void *, OBJECT, NAME, (RETURN, P1), (, P1 arg1), __VA_ARGS__)
#define BIND_INLINE_STATIC_2(OBJECT, NAME, RETURN, P1, P2, ...)                                                                            \
    BIND_INLINE_IMPL(2, st, BSScript::StaticFunctionTag, void *, OBJECT, NAME, (RETURN, P1, P2), (, P1 arg1, P2 arg2), __VA_ARGS__)
#define BIND_INLINE_STATIC_3(OBJECT, NAME, RETURN, P1, P2, P3, ...)                                                                        \
    BIND_INLINE_IMPL(3, st, BSScript::StaticFunctionTag, void *, OBJECT, NAME, (RETURN, P1, P2, P3), (, P1 arg1, P2 arg2, P3 arg3),        \
                     __VA_ARGS__)
#define BIND_INLINE_STATIC_5(OBJECT, NAME, RETURN, P1, P2, P3, P4, P5, ...)                                                                \
    BIND_INLINE_IMPL(5, st, BSScript::StaticFunctionTag, void *, OBJECT, NAME, (RETURN, P1, P2, P3, P4, P5),                               \
                     (, P1 arg1, P2 arg2, P3 arg3, P4 arg4, P5 arg5), __VA_ARGS__)
