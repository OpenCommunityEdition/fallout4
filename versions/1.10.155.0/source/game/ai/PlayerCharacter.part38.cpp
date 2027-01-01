#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include <new>
#include <stddef.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <float.h>
#include <cstdint>
#include <atomic>
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "hkPlanarPrelude.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include "hkMultiMap.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140ee2c80
// NiTMapBase<DFALL<NiTMapItem<unsigned int,unsigned char> >,unsigned int,unsigned char>::GetAt   nitmapbase.inl:148
namespace f4m_140ee2c90 {
struct Cls_140ee2c90 {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool NiTMapBase_GetAt(Cls_140ee2c90* self, uint32_t key, uint8_t* out)
{
    uint32_t hash = reinterpret_cast<uint32_t(*)(Cls_140ee2c90*)>(self->vtable[1])(self);
    void* node = self->buckets[hash];
    if (node != nullptr) {
        do {
            uint32_t nodeKey = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls_140ee2c90*, uint32_t, uint32_t)>(self->vtable[2])(self, key, nodeKey)) {
                *out = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(node) + 0xc);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_140ee2c90

// @f4 0x140ef4130
// BSSimpleList<Crime *>::RemoveHead   bssimplelist.inl:190
namespace f4m_140ef4140 {
extern "C" void BSSimpleList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void BSSimpleList_RemoveHead(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_140ef4140
