#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x14233a020
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:374
namespace f4m_14233a030 {
// Finds the record for the argument.  src: reasoned name
extern "C" long long Scaleform_HashSetBase_findIndexAlt(void* aSelf, void* a2);

// The array entry.  src: reasoned name
struct Entry
{
    char m_auData[0x38];
};

// The object that owns the array.  src: reasoned name
struct Self
{
    Entry* m_pArray;  // 0x00
};

// Returns the record for the argument, or null when there is none.
// src: reasoned name
Entry* Scaleform_HashSetBase_GetAlt(Self* self, void* a2)
{
    long long index = Scaleform_HashSetBase_findIndexAlt(self, a2);
    if (index >= 0)
        return (Entry*)((char*)self->m_pArray + 0x20 + index * 0x38);
    return NULL;
}
}   // namespace f4m_14233a030

// @f4 0x14233a060
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:263
namespace f4m_14233a070 {
struct Tag_14233a070 {};

struct Key_14233a070
{
    union                            
    {
        uint64_t words[2];          
        uint8_t bytes[16];          
    };
};

struct Extra_14233a070
{
    uint64_t value0;                 
    uint64_t value1;                 
    uint64_t value2;                 
};

struct Source_14233a070
{
    Key_14233a070* key;              
    Extra_14233a070* extra;          
};

struct Entry_14233a070
{
    uint64_t key0;                   
    uint64_t key1;                   
    uint64_t value0;                 
    uint64_t value1;                 
    uint64_t value2;                 
    uint64_t unk28;                  
    uint64_t unk30;                  
};

struct Table_14233a070
{
    uint64_t unk00;                  
    uint64_t mask;                   
    uint64_t unk10;                  
    uint64_t unk18;                  
    Entry_14233a070 entries[1];      
};

struct Map_14233a070
{
    Table_14233a070* table;          
};

struct KeyData_14233a5c0;
int64_t Scaleform_HashSetBase_findIndexCore(void** containerPtr, KeyData_14233a5c0** keyPtr, uint64_t index);
extern void Scaleform_HashSetBase_add(Map_14233a070* map, void* context, Source_14233a070* source, uint64_t hash);

void Scaleform_HashSetBase_Set(Map_14233a070* map, void* context, Source_14233a070* source, Tag_14233a070)
{
    uint64_t index = 16;
    Key_14233a070* key = (&source->key)[0];
    uint64_t hash = 0x1505;
    do {
        hash = hash * 0x1003f + key->bytes[--index];
    } while (0 != index);

    Table_14233a070* table = (&map->table)[0];
    if (table != 0) {
        int64_t slot = Scaleform_HashSetBase_findIndexCore((void**)map, (KeyData_14233a5c0**)source, hash & table->mask);
        if (slot >= 0) {
            table->entries[slot].key0 = key->words[0];
            table->entries[slot].key1 = key->words[1];
            Extra_14233a070* extra = source->extra;
            table->entries[slot].value0 = extra->value0;
            table->entries[slot].value1 = (&extra->value1)[0];
            table->entries[slot].value2 = extra->value2;
            return;
        }
    }
    Scaleform_HashSetBase_add(map, context, source, hash);
}
}   // namespace f4m_14233a070

// @f4 0x14233a130
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:741
namespace f4m_14233a140 {
struct HashValue {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct HashEntry {
    int64_t next;
    uint64_t key;
    HashValue value;

    HashEntry() {}
    HashEntry(int64_t nextIndex, const HashEntry& source)
        : next(nextIndex)
        , key(source.key)
        , value(source.value)
    {
    }
};

struct HashStorage {
    uint64_t count;
    uint64_t mask;
    HashEntry entries[1];
};

struct HashTable {
    HashStorage* storage;
};

void Scaleform_HashSetBase_CheckExpand(HashTable* table);

void Scaleform_HashSetBase_add_2(HashTable* table, void* unused, const HashValue* value, uint64_t index)
{
    Scaleform_HashSetBase_CheckExpand(table);
    index &= table->storage->mask;
    table->storage->count++;
    HashStorage* storage = table->storage;
    int64_t next = storage->entries[index].next;
    HashEntry* entry = &storage->entries[index];
    if (next == -2) {
        entry->next = -1;
        entry->value = *value;
        entry->key = index;
    } else {
        uint64_t mask = storage->mask;
        uint64_t freeIndex = index;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (storage->entries[freeIndex].next != -2);
        HashEntry* freeEntry = &storage->entries[freeIndex];
        if (entry->key == index) {
            new (freeEntry) HashEntry(next, *entry);
            entry->value = *value;
            entry->next = freeIndex;
            entry->key = index;
        } else {
            HashEntry* previous = &storage->entries[entry->key];
            while (previous->next != index) {
                previous = &storage->entries[previous->next];
            }
            new (freeEntry) HashEntry(next, *entry);
            previous->next = freeIndex;
            entry->value = *value;
            entry->next = -1;
            entry->key = index;
        }
    }
}
}   // namespace f4m_14233a140

// @f4 0x14233a2f0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:741
namespace f4m_14233a300 {
// Inserts a key and value into an open-addressed hash table whose slots chain by index:
// grows the table when it is more than 80% full, then places the entry in its home slot,
// moving an entry that does not belong there to a free slot first.

struct KeyPart
{
    uint64_t a;
    uint64_t b;
};

struct ValuePart
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct InsertArgs
{
    const KeyPart*   key;
    const ValuePart* value;
};

struct SlotData
{
    void Set(const InsertArgs* args)
    {
        key = *args->key;
        value = *args->value;
    }

    KeyPart   key;
    ValuePart value;
};

struct Slot
{
    int64_t   next;             // -2 = free, -1 = end of chain
    uint64_t  home;
    SlotData  data;
};

struct SlotTable
{
    uint64_t count;
    uint64_t mask;
    Slot     slots[1];
};

struct ChainTable
{
    SlotTable* table;
};

void Scaleform_HashSetBase_setRawCapacity(ChainTable* map, void* context, uint64_t size);

void Scaleform_HashSetBase_add(ChainTable* map, void* context, const InsertArgs* args, uint64_t hash)
{
    SlotTable* t = map->table;
    if (!t)
        Scaleform_HashSetBase_setRawCapacity(map, context, 8);
    else if (t->count * 5 > t->mask * 4 + 4)
        Scaleform_HashSetBase_setRawCapacity(map, context, t->mask * 2 + 2);

    hash &= map->table->mask;
    map->table->count++;
    t = map->table;
    Slot* s = &t->slots[hash];
    int64_t next = s->next;
    if (next == -2) {
        s->next = -1;
        s->data.Set(args);

    } else {
        uint64_t free = hash;
        do
            free = (free + 1) & t->mask;
        while (t->slots[free].next != -2);
        Slot* target = &t->slots[free];
        if (s->home == hash) {
            if (target) {
                target->next = next;
                target->home = s->home;
                target->data = s->data;

            }
            s->data.Set(args);

            s->next = free;
        } else {
            Slot* prev = &t->slots[s->home];
            while (prev->next != (int64_t)hash)
                prev = &t->slots[prev->next];
            if (target) {
                target->next = next;
                target->home = s->home;
                target->data = s->data;

            }
            prev->next = free;
            s->data.Set(args);

            s->next = -1;
        }
    }
    s->home = hash;
}
}   // namespace f4m_14233a300

// @f4 0x14233a500
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:690
namespace f4m_14233a510 {
struct Key_14233a510
{
    bool operator==(const Key_14233a510& other) const { return other.a == a && other.c == c && other.b == b; }

    uint32_t a;         // 0x00
    uint32_t b;         // 0x04
    uint64_t c;         // 0x08
};

// Scaleform FixedSizeHash<C>: sdbm hash over the key's bytes.
struct FixedSizeHash_14233a510
{
    static uint64_t SDBM_Hash(const void* dataIn, uint64_t size, uint64_t seed = 5381)
    {
        const uint8_t* data = (const uint8_t*)dataIn;
        uint64_t h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (uint64_t)data[size];
        }
        return h;
    }

    uint64_t operator()(const Key_14233a510& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(Key_14233a510);
        return SDBM_Hash(p, size);
    }
};

struct Node_14233a510
{
    bool operator==(const Key_14233a510& key) const { return first == key; }

    Key_14233a510 first;    // 0x00
    char second[0x18];      // 0x10
};

struct Entry_14233a510
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;    // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;     // 0x08
    Node_14233a510 value;   // 0x10
};

struct TableType_14233a510
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_14233a510 entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndex.
struct HashSet_14233a510
{
    const Entry_14233a510& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t findIndexCore(const Key_14233a510& key, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry_14233a510* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
                return index;
            index = e->nextInChain;
            if (index == (uint64_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    int64_t Scaleform_HashSetBase_findIndexAlt(const Key_14233a510& key) const;

    TableType_14233a510* pTable;
};

int64_t HashSet_14233a510::Scaleform_HashSetBase_findIndexAlt(const Key_14233a510& key) const
{
    if (pTable == 0)
        return -1;
    uint64_t hashValue = FixedSizeHash_14233a510()(key) & pTable->sizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace f4m_14233a510

// @f4 0x14233a5b0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:700
namespace f4m_14233a5c0 {
struct KeyData_14233a5c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
};

struct Node_14233a5c0 {
    int64_t next;     
    uint64_t key;     
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

int64_t Scaleform_HashSetBase_findIndexCore(void** containerPtr, KeyData_14233a5c0** keyPtr, uint64_t index)
{
    Node_14233a5c0* nodes = (Node_14233a5c0*)*containerPtr;
    int64_t result = index;

    Node_14233a5c0* node = (Node_14233a5c0*)((uint8_t*)nodes + result * 0x38 + 0x10);
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index)
            {
                KeyData_14233a5c0* key = *keyPtr;
                if (key->unk00 == node->unk10 &&
                    key->unk08 == node->unk18 &&
                    key->unk04 == node->unk14)
                {
                    return result;
                }
            }

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node_14233a5c0*)((uint8_t*)nodes + result * 0x38 + 0x10);
        }
    }

    return -1;
}
}   // namespace f4m_14233a5c0

// @f4 0x14233a620
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:700
namespace f4m_14233a630 {
int64_t Scaleform_HashSetBase_findIndexCore_2(int64_t *argument1,int *argument2,int64_t argument3)
{
  int64_t *value1;
  int64_t value2 = argument3;

  value1 = (int64_t *)(argument3 * 0x38 + 0x10 + *argument1);
  if ((*value1 != -2) && (value1[1] == argument3)) {
    while( true ) {
      if ((value1[1] == argument3) &&
         (((*argument2 == (int)value1[2] && (*(int64_t *)(argument2 + 2) == value1[3])) &&
          (argument2[1] == *(int *)((int64_t)value1 + 0x14))))) {
        return value2;
      }
      value2 = *value1;
      if (value2 == -1) break;
      value1 = (int64_t *)(value2 * 0x38 + 0x10 + *argument1);
    }
  }
  return -1;
}
}   // namespace f4m_14233a630

// @f4 0x14233a690
// Scaleform::Hash<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>,Scaleform::AllocatorLH<Scaleform::Render::SourceFormat   sf_hash.h:1279
namespace f4m_14233a6a0 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_Hash_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14233a6a0

// @f4 0x14233a6a0
// Scaleform::HashLH<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>,2,Scaleform::HashNode<Scaleform::Render::SourceForma   sf_hash.h:1411
namespace f4m_14233a6b0 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashLH_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14233a6b0

// @f4 0x14233a6e0
// Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >::HashNode<Scaleform::Render::SourceFormatHash,Sc   sf_hash.h:1148
namespace f4m_14233a6f0 {
uint64_t Scaleform_HashNode_ctor_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(arg1) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value6 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value9;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value6 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value11;
    return arg1;
}
}   // namespace f4m_14233a6f0

// @f4 0x14233a710
// Scaleform::HashSet<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scaleform   sf_hash.h:914
namespace f4m_14233a720 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14233a720

// @f4 0x14233a720
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:196
namespace f4m_14233a730 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14233a730

// @f4 0x14233a730
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::Has   sf_hash.h:1234
namespace f4m_14233a740 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};



Object* Scaleform_HashsetCachedNodeEntry_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	apThis->u10 = apArg1->u0;
	apThis->u18 = apArg1->u8;
	apThis->u20 = apArg1->u10;
	apThis->u28 = apArg1->u18;
	apThis->u30 = apArg1->u20;
	return apThis;
}
}   // namespace f4m_14233a740

// @f4 0x14233a760
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::Has   sf_hash.h:1236
namespace f4m_14233a770 {
struct Src_14233a770 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Inner_14233a770 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Arg_14233a770 {
    Inner_14233a770* first;
    Inner_14233a770* second;
};

extern "C" Src_14233a770* Scaleform_HashsetCachedNodeEntry_ctor_2(Src_14233a770* self, Arg_14233a770* arg, uint64_t value)
{
    self->unk00 = value;
    Inner_14233a770* first = arg->first;
    self->unk10 = first->unk00;
    self->unk18 = first->unk08;
    Inner_14233a770* second = arg->second;
    self->unk20 = second->unk00;
    self->unk28 = second->unk08;
    self->unk30 = second->unk10;
    return self;
}
}   // namespace f4m_14233a770

// @f4 0x14233a7a0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::Has   sf_hash.h:1232
namespace f4m_14233a7b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};



Object* Scaleform_HashsetCachedNodeEntry_ctor_3(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	return apThis;
}
}   // namespace f4m_14233a7b0

// @f4 0x14233a7e0
// Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement,Scaleform::Render::VertexFormat,32,8>::MultiKeyCollection<Scaleform::Render::VertexElement,Scaleform::Render::VertexFormat,32,8>   render_containers.h:1529
namespace f4m_14233a7f0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* Render_MultiKeyCollection_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_14233a7f0

// @f4 0x14233a800
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::MultiKeyCollection<Scaleform::Render::VertexElement,Scaleform::Render::VertexFormat,32,8>::ValueItem,8>::PagedItemBuffer<Scaleform::Render::MultiK   render_containers.h:661
namespace f4m_14233a810 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Render_PagedItemBuffer_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14233a810

// @f4 0x14233a810
// Scaleform::Render::PagedItemBuffer<Scaleform::Render::VertexElement,32>::PagedItemBuffer<Scaleform::Render::VertexElement,32>   render_containers.h:661
namespace f4m_14233a820 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Render_PagedItemBuffer_ctor_2(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14233a820

// @f4 0x14233a820
// Scaleform::Ptr<ID3D11InputLayout>::Ptr<ID3D11InputLayout>   sf_refcount.h:397
namespace f4m_14233a830 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14233a830

// @f4 0x14233a870
// Scaleform::Ptr<ID3D11VertexShader>::Ptr<ID3D11VertexShader>   sf_refcount.h:397
namespace f4m_14233a880 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14233a880

// @f4 0x14233acf0
// Scaleform::Ptr<ID3D11InputLayout>::operator=   sf_refcount.h:455
namespace f4m_14233ad00 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14233ad00

// @f4 0x14233adb0
// Scaleform::Ptr<Scaleform::Render::SystemVertexFormat>::operator=   sf_refcount.h:462
namespace f4m_14233adc0 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_4(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_4(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_14233adc0

// @f4 0x14233ae70
// Scaleform::RefCountBase<Scaleform::Render::SystemVertexFormat,2>::`scalar deleting destructor'
namespace f4m_14233ae80 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233ae80

// @f4 0x14233aeb0
// Scaleform::Render::D3D1x::ShaderManager::`scalar deleting destructor'
namespace f4m_14233aec0 {
void D3D1x_ShaderManager_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* D3D1x_ShaderManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    D3D1x_ShaderManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14233aec0

// @f4 0x14233c660
// Scaleform::Hash<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash>,Scaleform::AllocatorLH<Scaleform::Render::SourceFormat   sf_hash.h:1295
namespace f4m_14233c670 {
// 16-byte key hashed byte by byte.
struct HashKey16
{
    uint64_t low;
    uint64_t high;
};

// 24-byte mapped value.
struct HashValue24
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// Key/value reference pair handed to the set.
struct HashNodeRef
{
    const HashKey16* first;
    const HashValue24* second;
};

// Open-addressing set of key/value nodes.
struct HashNodeSet
{
    void* table;

    void Scaleform_HashSetBase_Set(void* memAddr, const HashNodeRef& node);
};

// Hash map wrapper around the node set.
struct HashMap16
{
    HashNodeSet nodes;

    void Scaleform_Hash_Set(const HashKey16& key, const HashValue24& value);
};

// Adds the pair or replaces the value stored for the key.
void HashMap16::Scaleform_Hash_Set(const HashKey16& key, const HashValue24& value)
{
    HashNodeRef node = {&key, &value};
    nodes.Scaleform_HashSetBase_Set(&nodes, node);
}
}   // namespace f4m_14233c670

// @f4 0x14233ca30
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::Render::SourceFormatHash,Scaleform::Render::ResultFormat,Scaleform::FixedSizeHash<Scaleform::Render::SourceFormatHash> >,Scaleform::HashNode<Scale   sf_hash.h:829
namespace f4m_14233ca40 {
struct AllocInfo_14233ca40 {
    uint32_t StatId;
};

struct MemoryHeap_14233ca40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(uintptr_t size, const AllocInfo_14233ca40* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo_14233ca40* info);
};

extern MemoryHeap_14233ca40* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Alg_UpperBit(uintptr_t v);

struct Val_14233ca40 { uint8_t First[0x10]; uint8_t Second[0x18]; };
__forceinline uintptr_t SdbmHash_14233ca40(const uint8_t* p) {
    uintptr_t h = 5381;
    uintptr_t sz = 16;
    while (sz) {
        sz--;
        h = (h * 65599) + p[sz];
    }
    return h;
}

struct Entry_14233ca40 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Val_14233ca40 Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        
        NextInChain = -2;
    }
};

struct TableType_14233ca40 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_14233ca40 {
    TableType_14233ca40* pTable;

    __forceinline Entry_14233ca40& E(uintptr_t index) {
        return *(((Entry_14233ca40*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void Scaleform_HashSetBase_Clear(HashSetBase_14233ca40* self);
extern void Scaleform_HashSetBase_add_2(HashSetBase_14233ca40* self, void* pmemAddr, const Val_14233ca40& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x14233ca40
void HashSetBase_14233ca40::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);
    }

    HashSetBase_14233ca40 newHash;
    newHash.pTable = 0;
    AllocInfo_14233ca40 info;
    info.StatId = 2u;
    newHash.pTable = (TableType_14233ca40*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pmemAddr, sizeof(TableType_14233ca40) + sizeof(Entry_14233ca40) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry_14233ca40* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = SdbmHash_14233ca40(e->Value.First);
                Scaleform_HashSetBase_add_2(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_14233ca40
