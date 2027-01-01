#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <pshpack1.h>
#include <poppack.h>
#include <float.h>
#include <stddef.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <math.h>
#include "NiObject.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <utility>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140418050
// <lambda_15f9e00c4028d9157d840fec7e58663e>::operator()   tesobjectrefr.cpp:20387
namespace f4m_140418060 {
// src: PC_PDB_2019 0x140418060 (declaration types; members are read and written at byte offsets)

struct TESForm140418060
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject140418060 : TESForm140418060
{
};

struct TESObjectMISC140418060 : TESBoundObject140418060
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct BGSInventoryItem140418060
{
    TESBoundObject140418060* object;  // 00
    void* stackData;                  // 08

    // BGSInventoryItem::SumStackCounts
    uint32_t BGSInventoryItem_SumStackCounts() const;
};

// BGSTypedFormValuePair::GetFormValue
uint32_t BGSTypedFormValuePair_GetFormValue(void* array, const TESForm140418060* form);

// Lambda: add up how many of the captured component the inventory's misc items hold.
struct CountComponent140418060
{
    TESForm140418060*& component;
    bool& countAll;
    uint32_t& total;

    uint32_t lambda_15f9e00c_op_call(const BGSInventoryItem140418060& item);
};

uint32_t CountComponent140418060::lambda_15f9e00c_op_call(const BGSInventoryItem140418060& item)
{
    TESForm140418060* form = item.object;
    TESObjectMISC140418060* misc = (form && form->formType == TESObjectMISC140418060::kFormType)
        ? form->As<TESObjectMISC140418060>() : 0;
    if (misc) {
        uint32_t value = BGSTypedFormValuePair_GetFormValue(misc->componentData, component);
        uint32_t count = countAll ? value : (value < 1 ? value : 1);
        total += item.BGSInventoryItem_SumStackCounts() * count;
    }
    return 1;  // continue
}
}   // namespace f4m_140418060
