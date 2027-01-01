#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141710370
// BSStateMachineCallbackSingleton::BSStateMachineCallbackSingleton   bsstatemachinecallbacksingleton.cpp:16
namespace f4m_141710380 {
extern void* DAT_142dc1db8[]; // ??_7IStateMachineCallbackSingleton@@6B@
extern void* DAT_142dc1dd8[]; // ??_7BSStateMachineCallbackSingleton@@6B@

struct Callback_141710380;
extern Callback_141710380* DAT_145a58610; // the singleton

// The interface part (vtable).
struct Interface_141710380
{
    void** vtable;
};

// The singleton registration part, at 8.
struct SingletonBase_141710380
{
    uint8_t unk00[8];
};

// src: RTTI (BSStateMachineCallbackSingleton : IStateMachineCallbackSingleton, BSTSingletonExplicit)
struct Callback_141710380 : Interface_141710380, SingletonBase_141710380
{
    Callback_141710380* BSStateMachineCallbackSingleton_ctor(); // constructor
};

Callback_141710380* Callback_141710380::BSStateMachineCallbackSingleton_ctor()
{
    vtable = DAT_142dc1db8;
    SingletonBase_141710380* base = this;
    DAT_145a58610 = static_cast<Callback_141710380*>(base);
    vtable = DAT_142dc1dd8;
    return this;
}
}   // namespace f4m_141710380

// @f4 0x1417103e0
// BSStateMachineCallbackSingleton::KillSDM   bsstatemachinecallbacksingleton.cpp:24
namespace f4m_1417103f0 {
extern "C" void* DAT_145a58610;
extern "C" uint64_t IStateMachineCallbackSingleton_pInstance;

extern "C" void BSStateMachineCallbackSingleton_KillSDM()
{
    void* obj = DAT_145a58610;
    IStateMachineCallbackSingleton_pInstance = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145a58610 = nullptr;
    }
}
}   // namespace f4m_1417103f0

// @f4 0x1417106d0
// BSStateMachineCallbackSingleton::`scalar deleting destructor'
namespace f4m_1417106e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dc1db8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a58610;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSStateMachineCallbackSingleton_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    DAT_145a58610 = 0;
    apArg1->m0 = DAT_142dc1db8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1417106e0
