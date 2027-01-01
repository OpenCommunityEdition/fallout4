#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <utility>
#include "BSScrapArray.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include <functional>

// @f4 0x14132c500
// BSScript::ErrorLogger::PostError<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >   bsscripterrorlogger.h:236
namespace f4m_14132c510 {
extern char DAT_142d901d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d901d0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14132c510

// @f4 0x14132c600
// BSTScatterTableKernel<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:438
namespace f4m_14132c610 {
// BSScript::Object: only its reference-count increment is used here.
struct ScriptObject_14132c610 {
    void BSScript_Object_IncRef() throw();   // BSScript::Object::IncRef
};

// The key: BSTSmartPointer<BSScript::Object>.
struct FixedStr_14132c610 {
    ScriptObject_14132c610* pData;
    __forceinline FixedStr_14132c610(const FixedStr_14132c610& o) : pData(o.pData) {
        if (o.pData) { o.pData->BSScript_Object_IncRef(); }
    }
};

// GameScript::Internal::InventoryFilter: an intrusive count, then a set at +0x10 that its destructor tears down.
struct RefObj_14132c610 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
void BSTScatterTableBase_dtor_2(uint64_t* m);   // the filter set's BSTScatterTableBase destructor
}

struct SmartPtr_14132c610 {
    RefObj_14132c610* ptr;

    __forceinline SmartPtr_14132c610& operator=(const SmartPtr_14132c610& other) {
        RefObj_14132c610* old = ptr;
        RefObj_14132c610* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor_2(&old->member10);
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_14132c610(const SmartPtr_14132c610& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_14132c610;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14132c610* dst, ScatterEntry_14132c610* next, const FixedStr_14132c610* key, const SmartPtr_14132c610* value);

struct ScatterEntry_14132c610 {
    FixedStr_14132c610 key;
    SmartPtr_14132c610 value;
    ScatterEntry_14132c610* next;

    __forceinline ScatterEntry_14132c610(ScatterEntry_14132c610* nextEntry, const FixedStr_14132c610& newKey, const SmartPtr_14132c610& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14132c610;
extern ScatterEntry_14132c610* BSTScatterTableKernel_GetNewEntry(ScatterTable_14132c610* table, ScatterEntry_14132c610* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14132c610 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14132c610* sentinel;
    bool SetAt(ScatterEntry_14132c610* entries, uint32_t hash, const FixedStr_14132c610* key, const SmartPtr_14132c610* value);
};

// src: PC_PDB_2019 0x14132c610 (sibling 0x14016e920 is the BSFixedString-keyed table)
bool ScatterTable_14132c610::SetAt(ScatterEntry_14132c610* entries, uint32_t hash, const FixedStr_14132c610* key, const SmartPtr_14132c610* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14132c610* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14132c610(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14132c610* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14132c610* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14132c610* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14132c610), entry, sizeof(ScatterEntry_14132c610));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14132c610

// @f4 0x14132d4c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >   bsscripterrorlogger.h:159
namespace f4m_14132d4d0 {
extern char DAT_142d901d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d901d0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d4d0
