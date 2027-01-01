#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x140219090
// <lambda_e8f54d4db40cad5ca67853f52498da66>::operator()   workshop.cpp:12951
namespace f4m_1402190a0 {
struct Target;
void Workshop_HandleUnsupportedItem(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e8f54d4d_op_call(Target** slot)
{
    Workshop_HandleUnsupportedItem(*slot);
    return 1;
}
}   // namespace f4m_1402190a0

// @f4 0x1402190c0
// <lambda_d513ff40f8cd659d5575b6ab2a8f21e9>::operator()   workshop.cpp:12969
namespace f4m_1402190d0 {
extern "C" void bhkNPCollisionObject_GetAabb(void* self, void* out);

struct Bounds_1402190d0 {
    __m128 min;
    __m128 max;
};

extern "C" int32_t lambda_d513ff40_op_call(void** self, void* arg)
{
    Bounds_1402190d0 bounds;
    bhkNPCollisionObject_GetAabb(arg, &bounds);
    Bounds_1402190d0* target = reinterpret_cast<Bounds_1402190d0*>(*self);
    target->min = _mm_min_ps(target->min, bounds.min);
    target->max = _mm_max_ps(target->max, bounds.max);
    return 0;
}
}   // namespace f4m_1402190d0

// @f4 0x140219a40
// <lambda_292d6e881edb5e50cbecc72571398c6f>::operator()   workshop.cpp:13210
namespace f4m_140219a50 {
uint64_t ExtraDataList_IsPowerLink(uint64_t, uint32_t);
uint64_t ExtraDataList_AddPowerLink(uint64_t, uint64_t, uint32_t);
class DispatchInterface140219a50_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void lambda_292d6e88_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value161 = *reinterpret_cast<const uint32_t*>(value131 + 0x14);
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        if (!(value191 != value161)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x100);
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value241);
            const uint32_t value381 = *reinterpret_cast<const uint32_t*>(value351 + 0x14);
            const uint64_t callResult411 = ExtraDataList_IsPowerLink(value281, value381);
            if (!(static_cast<uint8_t>(callResult411) != 0)) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value501);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value541 + 0x100);
                ExtraDataList_AddPowerLink(value631, value601, 0);
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value751);
                reinterpret_cast<DispatchInterface140219a50_56*>(value751)->Invoke(0x200);
            }
        }
    }
}
}   // namespace f4m_140219a50

// @f4 0x140219ad0
// <lambda_f78f545954d7024c997ee5ea3b713e98>::operator()   workshop.cpp:13372
namespace f4m_140219ae0 {
struct Holder
{
    void* first;
    float* second;
};

void Workshop_PrepareToMoveStackedItem(void* object, void* source, float value);

int lambda_f78f5459_op_call(Holder* object, void* source)
{
    float* value = object->second;
    Workshop_PrepareToMoveStackedItem(source, object->first, *value);
    return 1;
}
}   // namespace f4m_140219ae0

// @f4 0x140219b00
// <lambda_df4493002c16001eee94b71d5f1a7911>::operator()   workshop.cpp:13393
namespace f4m_140219b10 {
// An axis-aligned box.
struct Box_140219b10
{
    __m128 min;
    __m128 max;
};

extern Box_140219b10 Workshop_EditItemAABB; // the accumulated bounds

void bhkNPCollisionObject_GetAabb(void* object, Box_140219b10* box);

struct Visitor_140219b10
{
    int lambda_df449300_op_call(void* object);
};

// Grows the global bounds by the object's box.
int Visitor_140219b10::lambda_df449300_op_call(void* object)
{
    Box_140219b10 box;
    bhkNPCollisionObject_GetAabb(object, &box);
    Workshop_EditItemAABB.min = _mm_min_ps(Workshop_EditItemAABB.min, box.min);
    Workshop_EditItemAABB.max = _mm_max_ps(Workshop_EditItemAABB.max, box.max);
    return 0;
}
}   // namespace f4m_140219b10

// @f4 0x140219b50
// <lambda_df4493002c16001eee94b71d5f1a7911>::<helper_func_cdecl>   workshop.cpp:13398
namespace f4m_140219b60 {
// The global lower and upper bounds.  src: reasoned name
extern "C" __m128 Workshop_EditItemAABB;
extern "C" __m128 DAT_1458dfe10;

// The callee that fills the bounds record.  src: traced callee
extern "C" bool bhkNPCollisionObject_GetAabb(void* self, void* pOut);

// Expands the global bounds with the object's bounds.  src: reasoned name
uint32_t lambda_df449300(void* self)
{
    __m128 local[2];
    bhkNPCollisionObject_GetAabb(self, local);

    __m128 lo = Workshop_EditItemAABB;
    __m128 hi = DAT_1458dfe10;
    lo = _mm_min_ps(lo, local[0]);
    hi = _mm_max_ps(hi, local[1]);
    Workshop_EditItemAABB = lo;
    DAT_1458dfe10 = hi;
    return 0;
}
}   // namespace f4m_140219b60

// @f4 0x140219bb0
// <lambda_fa8d5452a4610e31ce9cf9a5234045b2>::operator()   workshop.cpp:13472
namespace f4m_140219bc0 {
struct EventSource;
struct EventTarget
{
    const void* dispatch;
    EventSource* source;
    uint32_t flags;

    bool NeedsReset() const { return (flags >> 11) & 1; }
};

void TESObjectREFR_Enable(EventTarget* target, bool enabled);

uint32_t lambda_fa8d5452_op_call(void*, EventTarget* target)
{
    if (target->NeedsReset())
        TESObjectREFR_Enable(target, false);
    return 1;
}
}   // namespace f4m_140219bc0

// @f4 0x140219be0
// <lambda_fa8d5452a4610e31ce9cf9a5234045b2>::<helper_func_cdecl>   workshop.cpp:13476
namespace f4m_140219bf0 {
uint64_t TESObjectREFR_Enable(uint64_t, uint32_t);

uint32_t lambda_fa8d5452(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    TESObjectREFR_Enable(arg1, 0);
    return 1;
}
}   // namespace f4m_140219bf0

// @f4 0x140219c30
// <lambda_81d1e7e17f27d0fda4c836506bbc9a14>::operator()   workshop.cpp:13486
namespace f4m_140219c40 {
uint64_t BSTObjectArena_Reserve(uint64_t);

uint32_t lambda_81d1e7e1_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BSTObjectArena_Reserve(value2);
    if (callResult1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint64_t*>(callResult1) = arg2;
    return 1;
}
}   // namespace f4m_140219c40

// @f4 0x140219c70
// <lambda_77b646b0011711871e9e8e29a5b5a301>::operator()   workshop.cpp:13596
namespace f4m_140219c80 {
struct FUN_140219c80_Ref
{
    bool IsFlagged() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 11;
    uint32_t flag   : 1;
    uint32_t unkHigh : 20;
};

void TESObjectREFR_Enable(FUN_140219c80_Ref* ref, void* arg);

// Reasoned: functor; processes flagged references (bit 11 at 0x10); continues.
struct FUN_140219c80_Functor
{
    int32_t lambda_77b646b0_op_call(FUN_140219c80_Ref* ref);
};

int32_t FUN_140219c80_Functor::lambda_77b646b0_op_call(FUN_140219c80_Ref* ref)
{
    if (ref->IsFlagged())
        TESObjectREFR_Enable(ref, NULL);
    return 1;
}
}   // namespace f4m_140219c80

// @f4 0x140219ca0
// <lambda_77b646b0011711871e9e8e29a5b5a301>::<helper_func_cdecl>   workshop.cpp:13600
namespace f4m_140219cb0 {
uint64_t TESObjectREFR_Enable(uint64_t, uint32_t);

uint32_t lambda_77b646b0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 11)) & 1) == 0) {
        return 1;
    }
    TESObjectREFR_Enable(arg1, 0);
    return 1;
}
}   // namespace f4m_140219cb0

// @f4 0x140219ce0
// Workshop::ExpandActiveEdit   workshop.cpp:13638
namespace f4m_140219cf0 {
extern unsigned char Workshop_ExpandActiveEditRequested;

void Workshop_ExpandActiveEdit()
{
    Workshop_ExpandActiveEditRequested = 1;
}
}   // namespace f4m_140219cf0
