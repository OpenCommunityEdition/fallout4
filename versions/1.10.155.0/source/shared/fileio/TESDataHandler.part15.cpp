#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <stdlib.h>
#include <functional>
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include <windows.h>
#include "NiRefObject.h"
#include <cstdint>

// @f4 0x140122120
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:962
namespace f4m_140122130 {
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_140122130(void* p) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, p, false);
}

struct FixedStr_140122130 {
    uint64_t data;
    __forceinline ~FixedStr_140122130() {
        BSFixedString_dtor(this);
    }
};

struct StreamObj_140122130 {
    virtual ~StreamObj_140122130();
    uint32_t unk08;
    volatile long refFlags;
};

struct StreamPtr_140122130 {
    StreamObj_140122130* ptr;

    __forceinline ~StreamPtr_140122130() {
        StreamObj_140122130* p = ptr;
        if (p) {
            long cur = p->refFlags;
            long prev;
            long nextVal;
            do {
                prev = cur;
                nextVal = cur - 0x1000;
                cur = _InterlockedCompareExchange(&p->refFlags, nextVal, cur);
            } while (cur != prev);
            if ((nextVal & 0xFFFFF000) == 0) {
                delete p;
            }
        }
    }
};

struct ScatterEntry_140122130 {
    FixedStr_140122130 key;
    StreamPtr_140122130 value;
    ScatterEntry_140122130* next;

    __forceinline ~ScatterEntry_140122130() {
        next = 0;
    }
};

typedef void (*Callback_140122130)(const FixedStr_140122130&, const StreamPtr_140122130&);

struct ScatterTableBase_140122130 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140122130* sentinel;
    uint64_t unk18;
    ScatterEntry_140122130* entries;

    void KillTable(Callback_140122130 fn, bool freeMem);
};

// src: PC_PDB_2019 0x140122130
void ScatterTableBase_140122130::KillTable(Callback_140122130 fn, bool freeMem) {
    ScatterEntry_140122130* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_140122130();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_140122130(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_140122130
