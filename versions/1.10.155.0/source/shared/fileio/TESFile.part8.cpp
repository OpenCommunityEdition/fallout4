#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <errno.h>
#include "CHUNK_ID.h"
#include <algorithm>
#include <type_traits>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140135110
// BSSimpleList<FORM_GROUP *>::AddHead   bssimplelist.inl:93
namespace f4m_140135120 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140135120

// @f4 0x140135530
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:209
namespace f4m_140135540 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140135540

// @f4 0x1401357c0
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::GetAt   nitmapbase.inl:148
namespace f4m_1401357d0 {
// src: New Vegas Hash-map lookup by key reference.

struct CombatThreatRecord
{
    void* m_pThreatActor;
    float fRadius;
    void* m_fStartTime;
};

struct NiTMapItem
{
    NiTMapItem* pkNext;
    unsigned int uiHash;
    CombatThreatRecord* pkData;
};

struct NiTMapBase
{
    int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    virtual ~NiTMapBase();
    virtual unsigned int __thiscall GetHash(unsigned int key);
    virtual bool __thiscall Matches(unsigned int key, unsigned int uiHash);
    bool __thiscall Lookup(unsigned int key, CombatThreatRecord*& value);
};


bool __thiscall NiTMapBase::Lookup(unsigned int key, CombatThreatRecord*& value)
{
    NiTMapItem* item;
    unsigned int index = GetHash(key);
    item = m_ppkHashTable[index];
    while (item)
    {
        if (Matches(key, item->uiHash))
        {
            value = item->pkData;
            return true;
        }
        item = item->pkNext;
    }
    return false;
}
}   // namespace f4m_1401357d0

// @f4 0x140135840
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1133
namespace f4m_140135850 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140135850
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140135850* next;
};

struct HashMap_140135850
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140135850* sentinel;
    uint64_t unk18;
    HashMapEntry_140135850* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140135850* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140135850* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140135850* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140135850

// @f4 0x140135b30
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::GetNext   nitmapbase.inl:214
namespace f4m_140135b40 {
// src: New Vegas Hash-map iterator advance and key/value output reference.
struct MapEntry
{
    MapEntry* next;
    unsigned int key;
    void* value;
};
struct PointerMap
{
    virtual void unknownVirtual();
    virtual unsigned int GetBucket(unsigned int key);
    unsigned int bucketCount;
    MapEntry** buckets;
    void __thiscall GetNext(MapEntry** position, unsigned int* outKey, void** outValue);
};
void PointerMap::GetNext(MapEntry** position, unsigned int* outKey, void** outValue)
{
    unsigned int bucket;
    {
        MapEntry* current = *position;
        *outKey = current->key;
        *outValue = current->value;
        if (current->next != 0)
        {
            *position = current->next;
        }
        else
        {
            bucket = GetBucket(current->key);
            ++bucket;
            for (; bucket < bucketCount; ++bucket)
            {
                current = buckets[bucket];
                if (current != 0)
                {
                    *position = current;
                    return;
                }
            }
            *position = 0;
        }
    }
}
}   // namespace f4m_140135b40

// @f4 0x140136de0
// NiTMapBase<DFALL<NiTMapItem<unsigned int,TESFile *> >,unsigned int,TESFile *>::SetAt   nitmapbase.inl:53
namespace f4m_140136df0 {
// src: New Vegas Hash-map insert or update reference.
struct AnimSequenceBase;
struct MapEntry
{
    MapEntry* m_pkNext;
    unsigned int m_uiKey;
    AnimSequenceBase* m_pkValue;
};

struct PointerMap
{
    virtual void Slot0();
    virtual unsigned int Hash(unsigned int key);
    virtual bool Equal(unsigned int key, unsigned int usKey);
    virtual void Slot3(MapEntry* node, unsigned int key, AnimSequenceBase* value);
    virtual void Slot4();
    virtual MapEntry* Slot5();
    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    unsigned int m_uiCount;
    void InsertOrUpdate(unsigned int key, AnimSequenceBase* value);
};


void PointerMap::InsertOrUpdate(unsigned int key, AnimSequenceBase* value)
{
    unsigned int index = Hash(key);
    MapEntry* item = m_ppkHashTable[index];
    unsigned int n = 0;
    while (item != 0)
    {
        n++;
        if (Equal(key, item->m_uiKey))
        {
            item->m_pkValue = value;
            return;
        }
        item = item->m_pkNext;
    }
    item = Slot5();
    Slot3(item, key, value);
    item->m_pkNext = m_ppkHashTable[index];
    m_ppkHashTable[index] = item;
    m_uiCount++;
}
}   // namespace f4m_140136df0

// @f4 0x140136f30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESFile *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1077
namespace f4m_140136f40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140136f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140136f40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140136f40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140136f40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140136f40
