#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <limits.h>
#include <math.h>
#include "Setting.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x14049a410
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1098
namespace f4m_14049a420 {
// The object the lookup runs on.  src: reasoned name
struct LookupOwner {
    uint8_t m_pad00[0x20];
    void* m_field20;  // +0x20
};

// Computes a value from a key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(uint32_t* value, int32_t key, int32_t flag);
// Attempts the lookup with the computed value.  src: reasoned name
extern "C" int32_t BSTScatterTableKernel_SetAtIfNotPresent(void* self, void* field20, uint32_t value,
                                 int32_t* key, void* a3, void* a4);
// Advances the owner's state between attempts.  src: reasoned name
extern "C" void BSTScatterTableBase_Rehash(void* self);

// Retries the lookup until it succeeds and reports whether it matched exactly.
// src: reasoned name
bool LookupWithRetry(LookupOwner* self, int32_t* key, void* a3, void* a4)
{
    uint32_t computed;
    BSCRC32_GenerateCRC(&computed, *key, 0);
    uint32_t value = computed;

    int32_t result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->m_field20, value, key, a3, a4);
    while (result == 0) {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent(self, self->m_field20, value, key, a3, a4);
    }

    return result == 1;
}
}   // namespace f4m_14049a420

// @f4 0x14049c750
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:209
namespace f4m_14049c760 {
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
}   // namespace f4m_14049c760

// @f4 0x14049cc70
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::GetAt   nitmapbase.inl:148
namespace f4m_14049cc80 {
struct HashNode
{
    HashNode* next;
    void* key;
    void* value;
};

class HashMap
{
public:
    virtual ~HashMap();
    virtual uint32_t Hash(void* key);
    virtual bool KeysEqual(void* key, void* nodeKey);

    uint64_t unk08;
    HashNode** buckets;

    bool NiTMapBase_GetAt(void* key, void** outValue);
};

bool HashMap::NiTMapBase_GetAt(void* key, void** outValue)
{
    uint32_t index = Hash(key);
    for (HashNode* node = buckets[index]; node; node = node->next) {
        if (KeysEqual(key, node->key)) {
            *outValue = node->value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14049cc80

// @f4 0x14049d0c0
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::GetNext   nitmapbase.inl:214
namespace f4m_14049d0d0 {
// A hash map with chained buckets.  src: modding community (NiTMapBase shape; key and value are 8 bytes here)
class NiTMapBase {
public:
    // One key and value in a bucket's chain.
    struct Item {
        Item* next;
        void* key;
        void* value;
    };

    virtual void Unknown0();
    virtual uint32_t KeyToHashIndex(void* key) const;

    void NiTMapBase_GetNext(Item*& position, void*& key, void*& value) const;

    uint32_t hashSize;
    Item** hashTable;
};

// Returns the key and value at the position and moves the position on to the next item: the next in the same
// bucket, else the first of the next bucket that has any, else null.
void NiTMapBase::NiTMapBase_GetNext(Item*& position, void*& key, void*& value) const
{
    Item* item = position;
    key = item->key;
    value = item->value;
    if (item->next) {
        position = item->next;
        return;
    }

    uint32_t index = KeyToHashIndex(item->key);
    for (++index; index < hashSize; ++index) {
        item = hashTable[index];
        if (item) {
            position = item;
            return;
        }
    }
    position = 0;
}
}   // namespace f4m_14049d0d0

// @f4 0x14049e410
// NiTMapBase<DFALL<NiTMapItem<TESFile *,TESWorldSpace::OFFSET_DATA *> >,TESFile *,TESWorldSpace::OFFSET_DATA *>::SetAt   nitmapbase.inl:53
namespace f4m_14049e420 {
struct Entry{Entry* next;void* key;void* value;};
struct Map{virtual void slot0();virtual unsigned Hash(void*);virtual bool Equal(void*,void*);virtual void Set(Entry*,void*,void*);virtual void slot4();virtual Entry* Allocate();unsigned capacity;Entry** buckets;unsigned count;void NiTMapBase_SetAt(void*,void*);};
void Map::NiTMapBase_SetAt(void* key,void* value){unsigned index=Hash(key);Entry* item=buckets[index];while(item){if(Equal(key,item->key)){item->value=value;return;}item=item->next;}item=Allocate();Set(item,key,value);item->next=buckets[index];buckets[index]=item;++count;}
}   // namespace f4m_14049e420
