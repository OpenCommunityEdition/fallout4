#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>


// 1.10.163: 0x141445940
namespace f4m_141445940 {
struct ExtraDataList;

// src: RTTI (std::_Func_impl of a lambda taking ExtraDataList&); the lambda's captures
struct LambdaImpl_141445940 {
    void* vtable;     // 00
    void* capture0;   // 08
    bool capture1;    // 10
};

void FUN_140086740(ExtraDataList* list, void* value, bool flag);

// src: RTTI (slot 2, _Do_call, of a std::_Func_impl<lambda, ..., void, ExtraDataList&>); calls the lambda body.
void FUN_141445940(LambdaImpl_141445940* impl, ExtraDataList* list)
{
    FUN_140086740(list, impl->capture0, impl->capture1);
}
}   // namespace f4m_141445940

// 1.10.163: 0x141445960
namespace f4m_141445960 {
void FUN_140089b00(void* target, void* value);
void FUN_1403f71a0(void* object);

// src: reasoned; the lambda captures (a value and a pointer to a held object)
struct Lambda_141445960 {
    void* vtable;     // 00
    void* value;      // 08
    void** held;      // 10
};

// src: reasoned; applies the captured value to the argument, then FUN_1403f71a0 on the held object when set. Name unknown.
void FUN_141445960(const Lambda_141445960* lambda, void* target)
{
    FUN_140089b00(target, lambda->value);
    void* held = *lambda->held;
    if (held) {
        FUN_1403f71a0(held);
    }
}
}   // namespace f4m_141445960

// 1.10.163: 0x1414459a0
namespace f4m_1414459a0 {
struct ExtraDataList;

// src: RTTI (std::_Func_impl of a lambda taking ExtraDataList&); the lambda's captures
struct LambdaImpl_1414459a0 {
    void* vtable;     // 00
    void* capture0;   // 08
    bool capture1;    // 10
};

void FUN_140086740(ExtraDataList* list, void* value, bool flag);

// src: RTTI (slot 2, _Do_call, of a second std::_Func_impl<lambda, ..., void, ExtraDataList&>); calls the lambda body.
void FUN_1414459a0(LambdaImpl_1414459a0* impl, ExtraDataList* list)
{
    FUN_140086740(list, impl->capture0, impl->capture1);
}
}   // namespace f4m_1414459a0

// 1.10.163: 0x141445a70
namespace f4m_141445a70 {
void FUN_1400899e0(void* target, void* value, bool flag);
void FUN_1403f71a0(void* object);

// src: reasoned; the lambda captures (a value and a pointer to a held object)
struct Lambda_141445a70 {
    void* vtable;     // 00
    void* value;      // 08
    void** held;      // 10
};

// src: reasoned; applies the captured value to the argument (flag false), then FUN_1403f71a0 on the held object when set. Name unknown.
void FUN_141445a70(const Lambda_141445a70* lambda, void* target)
{
    FUN_1400899e0(target, lambda->value, false);
    void* held = *lambda->held;
    if (held) {
        FUN_1403f71a0(held);
    }
}
}   // namespace f4m_141445a70

// 1.10.163: 0x141445ab0
namespace f4m_141445ab0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141403110(void*);

void FUN_141445ab0(Object* apArg1)
{
    FUN_141403110(&apArg1->m8);
}
}   // namespace f4m_141445ab0

// 1.10.163: 0x141445b90
namespace f4m_141445b90 {
void* FUN_141445b90(void* value)
{
    return value;
}
}   // namespace f4m_141445b90

// 1.10.163: 0x141445ba0
namespace f4m_141445ba0 {
void* FUN_141445ba0(void* value)
{
    return value;
}
}   // namespace f4m_141445ba0

// 1.10.163: 0x141445bb0
namespace f4m_141445bb0 {
void* FUN_141445bb0(void* value)
{
    return value;
}
}   // namespace f4m_141445bb0
