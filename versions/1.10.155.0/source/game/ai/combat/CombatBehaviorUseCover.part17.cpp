#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"
#include <type_traits>
#include "BSFixedString.h"
#include <new>
#include <atomic>
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>
#include "BSPathingLocation.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1411c2b00
// <lambda_e689cc455f4042a3d9dd325b2d866fd1>::operator()   aiprocess.h:1380
namespace f4m_1411c2b10 {
void BSTArray_Add(void* target);

int32_t lambda_e689cc45_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_1411c2b10

// @f4 0x1411c2b30
// <lambda_89ff3d097c303e2baec9a7de39cbd0f2>::operator()   aiprocess.h:1395
namespace f4m_1411c2b40 {
void BSTArray_Add_2(void* target);

int32_t lambda_89ff3d09_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_1411c2b40

// @f4 0x1411c4bd0
// <lambda_75ca4eeab6a1591b074dc5ebedb7ac42>::operator()   aiprocess.h:1441
namespace f4m_1411c4be0 {
// src: modding community (TESForm_1411c4be0, formType at 0x1A)
struct TESForm_1411c4be0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_1411c4be0* const& form);

struct FormTypeFilter_1411c4be0
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_75ca4eea_op_call(const FormTypeFilter_1411c4be0* filter, TESForm_1411c4be0* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1411c4be0

// @f4 0x1411c4c10
// <lambda_bdea5f774f9044ce40f33b3ba51dd398>::operator()   aiprocess.h:1453
namespace f4m_1411c4c20 {
void BSTArray_Add_2(void* apArg1);

int lambda_bdea5f77_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1411c4c20

// @f4 0x1411c4d10
// <lambda_e08498161071a9855ea663ad5868ce3d>::operator()   aiprocess.h:1441
namespace f4m_1411c4d20 {
struct Form_1411c4d20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1411c4d20
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1411c4d20** form);

struct Functor_1411c4d20
{
    const uint8_t* formType;
    Collector_1411c4d20** collector;

    uint32_t operator()(Form_1411c4d20** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_e0849816_op_call(Functor_1411c4d20* self, Form_1411c4d20** form)
{
    return (*self)(form);
}
}   // namespace f4m_1411c4d20

// @f4 0x142abfaa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abfab0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abfab0

// @f4 0x142abfae0
// `dynamic initializer for 'CombatEventT<CombatMovementEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142abfaf0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t CombatEventT_uiEventID_3;

extern "C" uint32_t init_uiEventID_2()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID_3 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abfaf0

// @f4 0x142bed450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bed460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bed460
