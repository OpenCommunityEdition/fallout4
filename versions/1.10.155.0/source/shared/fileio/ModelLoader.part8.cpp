#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <new>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSFaceGenAnimationData.h"
#include "MemoryManager.h"
#include <atomic>
#include "BSSimpleList.h"
#include <utility>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1400e5a30
// QueuedTree::QueuedTree   modelloader.cpp:1033
namespace f4m_1400e5a30 {
extern "C" {
void QueuedReference_ctor(void* self, uint32_t* value);
extern uint8_t DAT_142c54ec8;
extern uint8_t DAT_142c54fb0;
}

// src: QueuedTree vtable identifies the object initialized here.
void* InitializeQueuedTree(void* self, const uint32_t* value)
{
    uint32_t copy = *value;
    QueuedReference_ctor(self, &copy);
    static_cast<const void**>(self)[0] = &DAT_142c54ec8;
    static_cast<const void**>(self)[0x60 / sizeof(void*)] = &DAT_142c54fb0;
    return self;
}
}   // namespace f4m_1400e5a30

// @f4 0x1400e5d30
// QueuedActor::QueuedActor   modelloader.cpp:1140
namespace f4m_1400e5d30 {
uint64_t QueuedReference_ctor(uint64_t, uint64_t);

extern unsigned char DAT_142c54fd8[];
extern unsigned char DAT_142c550c0[];

uint64_t QueuedActor_ctor(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    QueuedReference_ctor(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c54fd8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = reinterpret_cast<uintptr_t>(DAT_142c550c0);
    return arg1;
}
}   // namespace f4m_1400e5d30

// @f4 0x1400e9a80
// AttachDistant3DTask::AttachDistant3DTask   modelloader.cpp:266
namespace f4m_1400e9a80 {
uint64_t IOTask_ctor(uint64_t, uint32_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c54e18[];

uint64_t AttachDistant3DTask_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    IOTask_ctor(arg1, 0, 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c54e18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg3;
    if (arg3 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
    return arg1;
}
}   // namespace f4m_1400e9a80

// @f4 0x1400eac20
// QueuedActor::~QueuedActor
namespace f4m_1400eac20 {
extern "C" void QueuedReference_dtor(void* self);
// src: PC_PDB_2019 0x1400eac20
void QueuedActor_dtor(void* self) { QueuedReference_dtor(self); }
}   // namespace f4m_1400eac20

// @f4 0x1400ec8a0
// QueuedActor::`scalar deleting destructor'
namespace f4m_1400ec8a0 {
class QueuedActor {
public:
    void* QueuedActor_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void QueuedReference_dtor(void* object);

void* QueuedActor::QueuedActor_scalar_deleting_destructor(unsigned int flags)
{
    QueuedReference_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ec8a0

// @f4 0x1400ecbe0
// QueuedTree::`scalar deleting destructor'
namespace f4m_1400ecbe0 {
class QueuedTree {
public:
    void* QueuedTree_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void QueuedReference_dtor(void* object);

void* QueuedTree::QueuedTree_scalar_deleting_destructor(unsigned int flags)
{
    QueuedReference_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ecbe0

// @f4 0x1400f0350
// AttachDistant3DTask::PostProcess   modelloader.cpp:274
namespace f4m_1400f0350 {
class DispatchInterface1400f0350_83 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TESObjectREFR_Get3D(uint64_t);
uint64_t TESObjectREFR_Set3DSimple(uint64_t, uint64_t, uint8_t);
uint64_t TES_AttachModel(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t, uint64_t);
uint64_t TESObjectREFR_SetHasTemp3D(uint64_t, uint8_t);

extern uint64_t tes_f;

void AttachDistant3DTask_PostProcess(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = TESObjectREFR_Get3D(value1);
        if (!(callResult1 != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            TESObjectREFR_Set3DSimple(value4, value3, 1);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            const uint64_t value7 = tes_f;
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6 + 0xb8);
            TES_AttachModel(value7, value6, value8, 0, 0, 0);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            TESObjectREFR_SetHasTemp3D(value10, 1);
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        if (!(value3 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
            const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue5 != 0)) {
                const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value3);
                reinterpret_cast<DispatchInterface1400f0350_83*>(value3)->Invoke();
                return;
            }
            return;
        }
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value2 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
        const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue4 != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2);
            reinterpret_cast<DispatchInterface1400f0350_83*>(value2)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_1400f0350
