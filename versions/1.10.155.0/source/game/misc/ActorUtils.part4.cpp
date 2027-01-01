#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <stdlib.h>

// @f4 0x140ca7c90
// <lambda_a2a3701dddf765035b85d4cc8f7f87d3>::operator()   actorutils.h:61
namespace f4m_140ca7ca0 {
extern "C" {
    extern float DAT_142c48d60;
    extern float DAT_142c4b1f0;
}

struct FUN_140ca7ca0_Inner {
    uint8_t unk00[0x58];
};

struct FUN_140ca7ca0_Outer {
    FUN_140ca7ca0_Inner* inner;
    uint8_t* flag;
};

struct FUN_140ca7ca0_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*FUN_140ca7ca0_VFunc)(void*, int, FUN_140ca7ca0_Target*, float);

extern "C" int32_t lambda_a2a3701d_op_call(FUN_140ca7ca0_Outer* self, FUN_140ca7ca0_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = DAT_142c48d60;
        } else {
            scale = DAT_142c4b1f0;
        }
        FUN_140ca7ca0_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        FUN_140ca7ca0_VFunc func = reinterpret_cast<FUN_140ca7ca0_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace f4m_140ca7ca0

// @f4 0x140ca7d20
// <lambda_acc8e3ff7aa412f429726af32845299c>::operator()   actorutils.h:61
namespace f4m_140ca7d30 {
extern "C" {
    extern float DAT_142c48d60;
    extern float DAT_142c4b1f0;
}

struct FUN_140ca7ca0_Inner {
    uint8_t unk00[0x58];
};

struct FUN_140ca7ca0_Outer {
    FUN_140ca7ca0_Inner* inner;
    uint8_t* flag;
};

struct FUN_140ca7ca0_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*FUN_140ca7ca0_VFunc)(void*, int, FUN_140ca7ca0_Target*, float);

extern "C" int32_t lambda_acc8e3ff_op_call(FUN_140ca7ca0_Outer* self, FUN_140ca7ca0_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = DAT_142c48d60;
        } else {
            scale = DAT_142c4b1f0;
        }
        FUN_140ca7ca0_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        FUN_140ca7ca0_VFunc func = reinterpret_cast<FUN_140ca7ca0_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace f4m_140ca7d30

// @f4 0x140ca90c0
// ActorUtils::ModifyActorValueProperties<TESObjectARMO::InstanceData>   actorutils.h:57
namespace f4m_140ca90d0 {
// Runs the visitor over the object's sub-record.  src: reasoned name
extern "C" void BGSTypedFormValuePair_ForEachPair(void* aContext, void* aObject);

// Runs the visitor with the argument as its context.
// src: reasoned name
void ActorUtils_ModifyActorValueProperties(void* a1, void* a2, unsigned char a3)
{
    if (a2 == NULL)
        return;

    void* context[2];
    context[0] = a1;
    context[1] = (void*)&a3;
    BGSTypedFormValuePair_ForEachPair(context, *(void**)((char*)a2 + 0x38));
}
}   // namespace f4m_140ca90d0

// @f4 0x140ca9100
// ActorUtils::ModifyActorValueProperties<TESObjectWEAP::InstanceData>   actorutils.h:57
namespace f4m_140ca9110 {
struct A2
{
    uint8_t m_auGap00[0xb8];
    void*   m_pFieldB8;
};

struct Ctx
{
    void*    m_pA1;
    uint8_t* m_pA3;
};

extern "C" void BGSTypedFormValuePair_ForEachPair_2(void* ctx, void* arg);

void ActorUtils_ModifyActorValueProperties_2(void* a1, A2* a2, uint8_t a3)
{
    if (!a2)
        return;
    Ctx ctx;
    ctx.m_pA1 = a1;
    ctx.m_pA3 = &a3;
    BGSTypedFormValuePair_ForEachPair_2(&ctx, a2->m_pFieldB8);
}
}   // namespace f4m_140ca9110

// @f4 0x142a9adb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9adc0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9adc0

// @f4 0x142a9ae70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9ae80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9ae80

// @f4 0x142a9aeb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9aec0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9aec0

// @f4 0x142a9aed0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9aee0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9aee0
