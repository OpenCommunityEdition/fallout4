#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include <type_traits>
#include "BSTEventSource.h"
#include <stddef.h>
#include "BSFixedString.h"
#include <new>
#include <cstdint>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140cb31b0
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::Add<BGSCharacterTint::Template::Entry *>   bstarray.inl:629
namespace f4m_140cb31c0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_4(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140cb31c0

// @f4 0x140cb3950
// BSCRC32::CRC<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *>   bscrc32.h:107
namespace f4m_140cb3960 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140cb3960

// @f4 0x140cb3970
// BSCRC32::CRC<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *>   bscrc32.h:96
namespace f4m_140cb3980 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_4(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140cb3980

// @f4 0x140cb3990
// ClearArray<BGSCharacterTint::Template::Entry const ,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140cb39a0 {
// ClearArray_f: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void ClearArray_f(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_f(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140cb39a0

// @f4 0x140cb3a20
// ClearArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140cb3a30 {
void BSTArray_ForEach(char*, uint64_t*);
void BSTArrayHeapAllocator_Deallocate(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ClearArray_2(char* arg0, uint8_t arg1)
{
    uint64_t out1;
    BSTArray_ForEach(arg0, &out1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value2 != 0) {
        if (arg1 != 0) {
            BSTArrayHeapAllocator_Deallocate(arg0);
        }
        *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140cb3a30

// @f4 0x140cb3f10
// Find<BGSCharacterTint::Template::Group const *,ArrayEqualFunctor<BGSCharacterTint::Template::Group const *,BGSCharacterTint::Template::Group const *>,BSTArrayHeapAllocator,BGSCharacterTint::Template::   bstarrayalg.h:197
namespace f4m_140cb3f20 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3f20

// @f4 0x140cb3f60
// Find<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator,BGSCharacterTint::Template::Group const *>   bstarrayalg.h:220
namespace f4m_140cb3f70 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3f70

// @f4 0x140cb3fb0
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Entry const > >   bstarray.h:676
namespace f4m_140cb3fc0 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_2();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_2()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140cb3fc0

// @f4 0x140cb4010
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const *   bstarray.h:676
namespace f4m_140cb4020 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern unsigned int DAT_1438cce00;   // its initialisation state (2 = ready)

class MemoryManager
{
public:
	static MemoryManager& GetSingleton()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
		return DAT_1438cc980;
	}
	void Deallocate(void* apMemory, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};

	template <class T> struct ArrayElementDeleter
	{
		__forceinline ForEachResult operator()(T*& arpElement)
		{
			delete arpElement;
			return Continue;
		}
	};
}

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	struct iterator
	{
		T* p;
		iterator(T* ap) : p(ap) {}
		bool operator!=(const iterator& o) const { return p != o.p; }
		iterator& operator++() { ++p; return *this; }
		T& operator*() const { return *p; }
	};

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}

	iterator begin() { return !this->size ? 0 : (T*)this->data; }
	iterator end() { return !this->size ? 0 : (T*)this->data + this->size; }

	template <class F> BSContainer::ForEachResult ForEach(F& functor)
	{
		for (auto& element : *this)
		{
			if (functor(element) == BSContainer::Stop)
				return BSContainer::Stop;
		}
		return BSContainer::Continue;
	}
};

namespace BGSCharacterTint { class Template { public: class Entry; }; }

// src: PC_PDB_2019 0x140cb4020
template BSContainer::ForEachResult BSTArray<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> > >(BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> >& functor);
}   // namespace f4m_140cb4020

// @f4 0x140cb47a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:342
namespace f4m_140cb47b0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140cb47b0

// @f4 0x140cb4810
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:342
namespace f4m_140cb4820 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140cb4820

// @f4 0x140cb4a30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:962
namespace f4m_140cb4a40 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140cb4a40

// @f4 0x140cb4d30
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:962
namespace f4m_140cb4d40 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_6(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140cb4d40

// @f4 0x140cb6010
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArr   bstarray.inl:43
namespace f4m_140cb6020 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cb6020

// @f4 0x140cb6070
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140cb6080 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cb6080

// @f4 0x140cb6090
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140cb60a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cb60a0

// @f4 0x140cb6b20
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::~BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTAr   bstarray.inl:155
namespace f4m_140cb6b30 {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cb6b30

// @f4 0x140cb6be0
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cb6bf0 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_EntryPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cb6bf0

// @f4 0x140cb6c20
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cb6c30 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_GroupPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cb6c30

// @f4 0x140cb71e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:1024
namespace f4m_140cb71f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cb71f0

// @f4 0x140cb74e0
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:1024
namespace f4m_140cb74f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_7(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_11(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_7(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cb74f0

// @f4 0x140cb7a00
// BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Entry const >::operator()   bstarrayalg.h:114
namespace f4m_140cb7a10 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140cb7a10

// @f4 0x140cb7a30
// BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> >::operator()   bstarrayalg.h:114
namespace f4m_140cb7a40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

// A heap-backed array whose allocator lives at offset 0 and element count at 0x10.
struct GuardedArray {
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

// src: reasoned name - clears the guarded array and registers the change.
int ClearAndNotifyGuardedArray(void*, GuardedArray* obj)
{
    if (!obj)
        return 1;

    if (obj->allocator.data) {
        obj->allocator.Deallocate();
        obj->count = 0;
    }

    BSTArrayBase_dtor(&obj->count);
    BSTArrayHeapAllocator_dtor(obj);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, obj, 0);

    return 1;
}
}   // namespace f4m_140cb7a40

// @f4 0x140cb7b20
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140cb7b30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140cb7b30

// @f4 0x140cb7ca0
// BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cb7cb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cb7cb0

// @f4 0x140cb7de0
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::`scalar deleting dest
namespace f4m_140cb7df0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object140cb7df0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140cb7df0* BSTScatterTableEntry_scalar_deleting_destructor_7(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140cb7df0* Object140cb7df0::BSTScatterTableEntry_scalar_deleting_destructor_7(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140cb7df0

// @f4 0x140cb8000
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cb8010 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cb8010

// @f4 0x140cb80c0
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cb80d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_7(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cb80d0

// @f4 0x140cb8190
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cb81a0 {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*) */);
}
}   // namespace f4m_140cb81a0

// @f4 0x140cb8210
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cb8220 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterTint_Template_Entry;

// A BSTArray of BGSCharacterTint::Template::Entry pointers: the heap block followed by the element count.
struct BGSCharacterTintEntryArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(BGSCharacterTintEntryArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Entry*));
}
}   // namespace f4m_140cb8220

// @f4 0x140cb8250
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cb8260 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterTint_Template_Group;

// A BSTArray of BGSCharacterTint::Template::Group pointers: the heap block followed by the element count.
struct BGSCharacterTintGroupArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(BGSCharacterTintGroupArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Group*));
}
}   // namespace f4m_140cb8260

// @f4 0x140cb8330
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cb8340 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8340

// @f4 0x140cb8470
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVSt   bstscattertable.h:1665
namespace f4m_140cb8480 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8480

// @f4 0x140cb8570
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cb8580 {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cb8580

// @f4 0x140cb8600
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cb8610 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfIdPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_Clear_2(BSTArrayOfIdPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140cb8610

// @f4 0x140cb8630
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cb8640 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfFormPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_Clear_3(BSTArrayOfFormPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140cb8640

// @f4 0x140cb8980
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:209
namespace f4m_140cb8990 {
void BSTScatterTableKernel_ConstructEntry_4(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140cb8990

// @f4 0x140cb8b40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cb8b50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8b50

// @f4 0x140cb8c40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVSt   bstscattertable.h:1666
namespace f4m_140cb8c50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8c50

// @f4 0x140cb8f50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:301
namespace f4m_140cb8f60 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cb8f60

// @f4 0x140cb90c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:301
namespace f4m_140cb90d0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_11(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_11(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cb90d0

// @f4 0x140cb92a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:1133
namespace f4m_140cb92b0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cb92b0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cb92b0* next;
};

struct HashMap_140cb92b0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cb92b0* sentinel;
    uint64_t unk18;
    HashMapEntry_140cb92b0* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(const HashMap_140cb92b0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140cb92b0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cb92b0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140cb92b0

// @f4 0x140cb94b0
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:1133
namespace f4m_140cb94c0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140cb94c0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140cb94c0* next;
};

struct HashMap_140cb94c0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140cb94c0* sentinel;
    uint64_t unk18;
    HashEntry_140cb94c0* entries;
};

bool BSTScatterTableBase_GetAtImpl_6(HashMap_140cb94c0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_140cb94c0* found = nullptr;
    if (map->entries) {
        HashEntry_140cb94c0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140cb94c0

// @f4 0x140cb97b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:236
namespace f4m_140cb97c0 {
// BSTScatterTableEntry<uint, BGSCharacterTint::Template::Group*>: one slot of the hash table.
struct UintBGSCharacterTint_Template_GroupEntry {
    uint32_t key;
    void* value;
    UintBGSCharacterTint_Template_GroupEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCharacterTint::Template::Group*: the counts of a hash table.
struct UintBGSCharacterTint_Template_GroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCharacterTint_Template_GroupEntry* GetNewEntry(UintBGSCharacterTint_Template_GroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCharacterTint_Template_GroupEntry* UintBGSCharacterTint_Template_GroupEntryKernel::GetNewEntry(UintBGSCharacterTint_Template_GroupEntry* entries)
{
    UintBGSCharacterTint_Template_GroupEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb97c0

// @f4 0x140cb9920
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:236
namespace f4m_140cb9930 {
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BGSCharacterTint::Template::Group*>: one slot of the hash table.
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry {
    void* key;
    void* value;
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* next;
};

// BSTScatterTableKernel for keys BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>* and values BGSCharacterTint::Template::Group*: the counts of a hash table.
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* GetNewEntry(BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntryKernel::GetNewEntry(BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entries)
{
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb9930

// @f4 0x140cb99e0
// BSTScatterTableDefaultHashPolicy<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *>::Hash   bstscattertable.h:1634
namespace f4m_140cb99f0 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, const char* key, uint32_t seed);

struct BSCStringHashPolicy {
    uint32_t operator()(const char* const& key) const;
};

// src: reasoned name (hashes a string key for a scatter table)
uint32_t BSCStringHashPolicy::operator()(const char* const& key) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}
}   // namespace f4m_140cb99f0

// @f4 0x140cb9da0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:148
namespace f4m_140cb9db0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140cb9db0

// @f4 0x140cb9de0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:148
namespace f4m_140cb9df0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_140cb9df0

// @f4 0x140cb9eb0
// BGSCharacterTint::Template::Group::QChargenIndex   bgscharactertint.h:441
namespace f4m_140cb9ec0 {
// The object this getter reads.
struct UnkObject_140cb9ec0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
};

int32_t Template_Group_QChargenIndex(UnkObject_140cb9ec0 *object)
{
    return object->unk0c;
}
}   // namespace f4m_140cb9ec0

// @f4 0x140cb9ee0
// BGSCharacterTint::Template::Palette::QDefaultIndex   bgscharactertint.h:354
namespace f4m_140cb9ef0 {
// Stand-in for the block this accessor reads a counter from.
struct CounterBlock
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    int unk28;
};

int Template_Palette_QDefaultIndex(CounterBlock *self)
{
    return self->unk28;
}
}   // namespace f4m_140cb9ef0

// @f4 0x140cb9f30
// BGSCharacterTint::Template::Entry::QIsChargenDetail   bgscharactertint.h:247
namespace f4m_140cb9f40 {
// An object with a flag byte at +0x1E (its earlier fields are not known here).
struct FlaggedObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	int unk18;
	short unk1C;
	unsigned char m_flags;  // 1E

	bool Template_Entry_QIsChargenDetail() const;
};

// Tests flag bit 1.
bool FlaggedObject::Template_Entry_QIsChargenDetail() const
{
	return (m_flags & 2) > 0;
}
}   // namespace f4m_140cb9f40

// @f4 0x140cb9f60
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCharacterTint::Template::Group const *>::QKey   bstscattertable.h:1615
namespace f4m_140cb9f70 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_140cb9f70

// @f4 0x140cb9fa0
// BSTScatterTableDefaultKVStorage<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *>::QKey   bstscattertable.h:1615
namespace f4m_140cb9fb0 {
void* BSTScatterTableDefaultKVStorage_QKey_7(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fb0

// @f4 0x140cb9fd0
// BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cb9fe0 {
void* BSTScatterTableEntry_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fe0

// @f4 0x140cba010
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cba020 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableEntry_QKey_6(void* object)
{
    return object;
}
}   // namespace f4m_140cba020

// @f4 0x140cba020
// BGSCharacterTint::Template::Entry::QName   bgscharactertint.h:239
namespace f4m_140cba030 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void Template_Entry_QName(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace f4m_140cba030

// @f4 0x140cba030
// BGSCharacterTint::Template::Group::QName   bgscharactertint.h:436
namespace f4m_140cba040 {
void BGSLocalizedString_QString();

void Template_Group_QName(void)
{
    BGSLocalizedString_QString();
    return;
}
}   // namespace f4m_140cba040

// @f4 0x140cba090
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:163
namespace f4m_140cba0a0 {
extern char DAT_143788d68;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_3() const
{
    return &DAT_143788d68;
}
}   // namespace f4m_140cba0a0

// @f4 0x140cba0d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:163
namespace f4m_140cba0e0 {
extern char DAT_143788d78;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_7() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_7() const
{
    return &DAT_143788d78;
}
}   // namespace f4m_140cba0e0

// @f4 0x140cba100
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCharacterTint::Template::Group const *>::QValue   bstscattertable.h:1616
namespace f4m_140cba110 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba110

// @f4 0x140cba140
// BSTScatterTableDefaultKVStorage<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *>::QValue   bstscattertable.h:1616
namespace f4m_140cba150 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba150

// @f4 0x140cba170
// BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba180

// @f4 0x140cba1b0
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba1c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba1c0

// @f4 0x140cba3f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:916
namespace f4m_140cba400 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_11(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_11(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba400

// @f4 0x140cba830
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:916
namespace f4m_140cba840 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_15(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_8();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_8() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba840

// @f4 0x140cbb130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:370
namespace f4m_140cbb140 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cbb140

// @f4 0x140cbb6b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:370
namespace f4m_140cbb6c0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_15(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_15(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_5(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140cbb6c0

// @f4 0x140cbb920
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:1077
namespace f4m_140cbb930 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cbb930
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140cbb930* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_140cbb930* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_10(HashMap_140cbb930* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_140cbb930

// @f4 0x140cbbb60
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:1077
namespace f4m_140cbbb70 {
struct HashMap_140cbbb70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_140cbbb70* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_8(HashMap_140cbbb70* map);

void BSTScatterTableBase_SetAtImpl_14(HashMap_140cbbb70* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_8(map);
}
}   // namespace f4m_140cbbb70
