#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "BSSimpleList.h"
#include <stdint.h>
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "NiPoint3.h"
#include <type_traits>
#include "BSPointerHandle.h"
#include <stdarg.h>
#include <stdio.h>
#include "TESObjectREFR.h"
#include <atomic>

// @f4 0x140c95dc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:438
namespace f4m_140c95dd0 {
struct RefCounted_140c95dd0 {
    volatile long refCount;
};

struct SmartPtr_140c95dd0 {
    RefCounted_140c95dd0* ptr;

    SmartPtr_140c95dd0(const SmartPtr_140c95dd0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_140c95dd0 value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_140c95dd0& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(SmartPtr_140c95dd0* dst, const SmartPtr_140c95dd0* src);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95dd0* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95dd0* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95dd0
