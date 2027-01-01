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

// @f4 0x140422bc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:438
namespace f4m_140422bd0 {
struct RefObj_140422bd0 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr_140422bd0 {
    RefObj_140422bd0* ptr;

    __forceinline SmartPtr_140422bd0& operator=(const SmartPtr_140422bd0& other) {
        RefObj_140422bd0* old = ptr;
        RefObj_140422bd0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_140422bd0(const SmartPtr_140422bd0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_140422bd0 {
    uint32_t key;
    SmartPtr_140422bd0 value;
    ScatterEntry_140422bd0* next;

    ScatterEntry_140422bd0(const uint32_t& newKey, const SmartPtr_140422bd0& newValue, ScatterEntry_140422bd0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140422bd0;
extern ScatterEntry_140422bd0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140422bd0* table, ScatterEntry_140422bd0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140422bd0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140422bd0* sentinel;

    bool BSTScatterTableKernel_SetAt_2(ScatterEntry_140422bd0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140422bd0* value);
};

// src: PC_PDB_2019 0x140422bd0
bool ScatterTable_140422bd0::BSTScatterTableKernel_SetAt_2(ScatterEntry_140422bd0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140422bd0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140422bd0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140422bd0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140422bd0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140422bd0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140422bd0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140422bd0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140422bd0), entry, sizeof(ScatterEntry_140422bd0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140422bd0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140422bd0
