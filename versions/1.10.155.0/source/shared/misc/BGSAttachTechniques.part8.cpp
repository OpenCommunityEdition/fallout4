#include "f4_common.h"
#include <cstring>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "BSFixedString.h"
#include "NiExtraData.h"

// @f4 0x140172770
// AddUnique<NiPointer<NiAVObject>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_140172780 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class NiAVObject;

// A BSTArray of NiPointer<NiAVObject>: data, capacity, then the array base holding the size.
class NiAVObjectNiPtrArray
{
public:
	struct Allocator
	{
		NiPointer<NiAVObject>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<NiAVObject>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int Add(const NiPointer<NiAVObject>& a_object);
	unsigned int AddUnique_f(const NiPointer<NiAVObject>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int NiAVObjectNiPtrArray::AddUnique_f(const NiPointer<NiAVObject>& a_object)
{
	unsigned int index = Find(a_object);
	if (index == 0xFFFFFFFF) {
		index = Add(a_object);
	}
	return index;
}
}   // namespace f4m_140172780

// @f4 0x1401727e0
// BSCRC32::CRC<NiPointer<NiAVObject> >   bscrc32.h:107
namespace f4m_1401727f0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1401727f0

// @f4 0x140172800
// BSCRC32::CRC<NiPointer<NiAVObject> >   bscrc32.h:96
namespace f4m_140172810 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140172810

// @f4 0x140172820
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:606
namespace f4m_140172830 {
// addr: 0x140172830
// src: public symbol name, PC_PDB_2019 0x140172830

class NiAVObject_140172830 {
public:
    virtual ~NiAVObject_140172830();
    virtual void DeleteThis();

    void DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiPointer_140172830 {
public:
    ~NiPointer_140172830() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiAVObject_140172830* m_pObject;
};

struct BSTArray_140172830;

struct ScatterEntry_140172830 {
    NiPointer_140172830 key;
    BSTArray_140172830* value;
    ScatterEntry_140172830* next;
};

struct AlwaysMatchFunctor_140172830 {
    bool operator()() { return true; }
};

struct ScatterKernel_140172830 {
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry_140172830* pTerminator;

    bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry_140172830* apTable, unsigned int auiHashValue,
                       const NiPointer_140172830& arKey, AlwaysMatchFunctor_140172830& arFunctor);
};

// src: PC_PDB_2019 0x140172830
bool ScatterKernel_140172830::BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry_140172830* apTable,
                                            unsigned int auiHashValue,
                                            const NiPointer_140172830& arKey,
                                            AlwaysMatchFunctor_140172830& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        ScatterEntry_140172830* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->next) {
            ScatterEntry_140172830* pPrev = 0;
            do {
                if (pEntry->key.m_pObject == arKey.m_pObject) {
                    bRemoved = arFunctor();
                    if (bRemoved) {
                        ScatterEntry_140172830* pNext = pEntry->next;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->next = pTerminator;
                            NiAVObject_140172830* pKeyObject = pEntry->key.m_pObject;
                            pEntry->next = 0;
                            if (pKeyObject) {
                                long count = _InterlockedDecrement(&pKeyObject->m_uiRefCount);
                                if (count == 0)
                                    pKeyObject->DeleteThis();
                            }
                        } else {
                            pEntry->next = 0;
                            pEntry->key.~NiPointer_140172830();
                            memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                            pNext->next = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->next;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}
}   // namespace f4m_140172830

// @f4 0x1401729b0
// Find<NiPointer<NiAVObject>,ArrayEqualFunctor<NiPointer<NiAVObject>,NiPointer<NiAVObject> >,BSTArrayHeapAllocator,NiPointer<NiAVObject> >   bstarrayalg.h:197
namespace f4m_1401729c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401729c0

// @f4 0x140172a00
// Find<NiPointer<NiAVObject>,BSTArrayHeapAllocator,NiPointer<NiAVObject> >   bstarrayalg.h:220
namespace f4m_140172a10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140172a10

// @f4 0x140172b10
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:342
namespace f4m_140172b20 {
// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map header: bucket count and the end-of-chain sentinel.
struct MapHeader
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad[8];
    MapEntry* sentinel;  // 0x10
};

// Walks the chain for hash looking for key; returns the entry or null.
inline MapEntry* FindEntry(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key)
{
    MapEntry* result = 0;
    if (entries)
    {
        MapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

// Looks key up and copies its value out when present.
bool BSTScatterTableKernel_GetAt(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key, uint64_t* value)
{
    MapEntry* entry = FindEntry(map, entries, hash, key);
    bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}
}   // namespace f4m_140172b20

// @f4 0x140172c50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:962
namespace f4m_140172c60 {
struct FixedString
{
    const char* data;
};

struct StringEntry
{
    FixedString key;
    void* value;
    StringEntry* next;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSFixedString_dtor(FixedString* string);

typedef void (*ReleaseEntry)(const FixedString& key, void*& value);

struct StringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    StringEntry* chainEnd;
    void* allocator;
    StringEntry* entries;

    void BSTScatterTableBase_KillTable_2(ReleaseEntry releaseEntry, bool releaseStorage);
};

inline void FreeEntries(StringEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void StringTable::BSTScatterTableBase_KillTable_2(ReleaseEntry releaseEntry, bool releaseStorage)
{
    StringEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                releaseEntry(entry->key, entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
        }

        if (releaseStorage)
        {
            FreeEntries(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeCursor = capacity;
}
}   // namespace f4m_140172c60

// @f4 0x140173460
// BSTArray<BSPSysArrayEmitter *,BSTArrayHeapAllocator>::BSTArray<BSPSysArrayEmitter *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140173470 {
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
}   // namespace f4m_140173470

// @f4 0x140173480
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140173490 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140173490

// @f4 0x1401738b0
// BSTArray<BSPSysArrayEmitter *,BSTArrayHeapAllocator>::~BSTArray<BSPSysArrayEmitter *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401738c0 {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPSysArrayEmitterPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1401738c0

// @f4 0x1401738f0
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140173900 {
struct RefBase_140173900 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140173900 { RefBase_140173900* obj; };

struct ScrapArr_140173900 {
    Elem_140173900* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140173900::BSTArray_dtor_2() {
    Elem_140173900* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140173900

// @f4 0x140173a00
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:1024
namespace f4m_140173a10 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class RefCounted_140173a10 {
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;
};

struct Entry_140173a10 {
    RefCounted_140173a10* owner;    // 0x00
    uint64_t data;                  // 0x08
    void* handle;                   // 0x10
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();
void BSTScatterTableKernel_NoOpFunctor(Entry_140173a10*, uint64_t*) throw();

class Table_140173a10 {
public:
    uint32_t pad0;
    uint32_t count;     // 0x04
    uint32_t field8;    // 0x08
    uint32_t field0c;   // 0x0c
    unsigned char pad10[0x10];
    Entry_140173a10* entries;   // 0x20

    void BSTScatterTableBase_dtor();
};

void Table_140173a10::BSTScatterTableBase_dtor()
{
    Entry_140173a10* e = entries;
    if (e) {
        uint32_t n = count;
        while (n) {
            --n;
            if (e->handle) {
                BSTScatterTableKernel_NoOpFunctor(e, &e->data);
                RefCounted_140173a10* owner = e->owner;
                e->handle = 0;
                if (owner && AtomicDecrement(&owner->count) == 0)
                    owner->DeleteThis();
            }
            ++e;
        }
        Entry_140173a10* block = entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
        count = 0;
        field8 = 0;
        entries = 0;
        field0c = 0;
    } else {
        count = 0;
        field8 = 0;
        field0c = 0;
    }
}
}   // namespace f4m_140173a10

// @f4 0x140173ad0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAlloc   bstscattertable.h:1024
namespace f4m_140173ae0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(const char** text);

struct NameEntry;
struct NameValue;
void BSTScatterTableKernel_NoOpFunctor_2(NameEntry* entry, NameValue** value);

struct NameEntry
{
    const char* name;
    NameValue* value;
    NameEntry* next;

    void Clear()
    {
        if (next)
        {
            BSTScatterTableKernel_NoOpFunctor_2(this, &value);
            next = 0;
            BSFixedString_dtor(&name);
        }
    }
};

struct NameTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    NameEntry* sentinel;
    void* allocator;
    NameEntry* entries;

    void BSTScatterTableBase_dtor_2();
};

void NameTable::BSTScatterTableBase_dtor_2()
{
    NameEntry* entry = entries;
    if (entry)
    {
        uint32_t count = capacity;
        while (count)
        {
            --count;
            entry->Clear();
            ++entry;
        }

        NameEntry* allocation = entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
        capacity = freeCount = 0;
        entries = 0;
        freeSearchIndex = 0;
    }
    else
    {
        capacity = freeCount = 0;
        freeSearchIndex = 0;
    }
}
}   // namespace f4m_140173ae0

// @f4 0x1401749a0
// BSTArray<BSPSysArrayEmitter *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401749b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1401749b0

// @f4 0x140174a00
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140174a10 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::Add(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_140174a10

// @f4 0x140174a70
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140174a80 {
// Stores the item into an array element.  src: reasoned name
extern "C" void BSFixedString_ctor_2(void** element, void* item);

// The derived and base vtables of the allocator functor.
// src: RTTI (BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>)
extern "C" char DAT_142c4a948[];
extern "C" char DAT_142c496c8[];

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor {
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// The heap-backed array of object pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Appends the item and returns its index.
// src: reasoned name
uint32_t ElementArray_Append(ElementArray* self, void* item)
{
    uint32_t capacity = self->allocator.capacity;

    StackFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &self->allocator;

    uint32_t index = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(void*));
    functor.vtable = DAT_142c496c8;

    void** element = (void**)((char*)self->allocator.data + (uint64_t)index * sizeof(void*));
    if (element != NULL)
        BSFixedString_ctor_2(element, item);

    return index;
}
}   // namespace f4m_140174a80

// @f4 0x140174af0
// BSTArray<BSPSysArrayEmitter *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140174b00 {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPSysArrayEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPSysArrayEmitter*));
}
}   // namespace f4m_140174b00

// @f4 0x140174b30
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140174b40 {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiPointerNiAVObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace f4m_140174b40

// @f4 0x140174b70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140174b80 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>>
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_140174b80

// @f4 0x140174c30
// BSTArray<BSPSysArrayEmitter *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140174c40 {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPSysArrayEmitterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140174c40

// @f4 0x140174d40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140174d50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140174d50

// @f4 0x140174d80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140174d90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140174d90

// @f4 0x140174e00
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140174e10 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140174e10

// @f4 0x140174e70
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:301
namespace f4m_140174e80 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = nullptr;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != endOfChain);
            }
        }
    }
};

HashEntry* BSTScatterTableKernel_GetAt_2(const HashTable* table, HashEntry* buckets, uint32_t hash, const uint64_t& key)
{
    HashEntry* entry;
    table->Find(entry, buckets, hash, key);
    return entry;
}
}   // namespace f4m_140174e80

// @f4 0x140174ee0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:1133
namespace f4m_140174ef0 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t occupiedCount;
    uint32_t freeIndex;
    HashEntry* end;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, uint32_t hash, const uint64_t& key) const
    {
        HashEntry* buckets = entries;
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, void*& value) const;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

bool HashTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, void*& value) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry* entry;
    Find(entry, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140174ef0

// @f4 0x140174fd0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:236
namespace f4m_140174fe0 {
// BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys NiPointer<NiAVObject> and values BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entries)
{
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_140174fe0

// @f4 0x140175120
// BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >::Hash   bstscattertable.h:1634
namespace f4m_140175130 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140175130

// @f4 0x1401752f0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:148
namespace f4m_140175300 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140175300

// @f4 0x140175300
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSAttachTechniques::BSAttachTechnique *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:148
namespace f4m_140175310 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140175310

// @f4 0x140175c10
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140175c20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140175c20
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140175d40
// BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAl   bsthashmap.h:238
namespace f4m_140175d50 {
struct UnkTable_140175d50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140175d50
{
    uint64_t unk00;
    UnkTable_140175d50 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140175d50* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140175d50* owner, uint64_t* key)
{
    UnkTable_140175d50* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140175d50

// @f4 0x140175d90
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:691
namespace f4m_140175da0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_140175da0

// @f4 0x140175db0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:1159
namespace f4m_140175dc0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_140175dc0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140175dc0

// @f4 0x140175e70
// BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAl   bsthashmap.h:182
namespace f4m_140175e80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_2(void*);

void BSTHashMapBase_SetAt(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_140175e80

// @f4 0x140175e80
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiA   bstscattertable.h:370
namespace f4m_140175e90 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140175e90

// @f4 0x140175fd0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiAVObject>,BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPointer<NiAVO   bstscattertable.h:1077
namespace f4m_140175fe0 {
struct HashMap_140175fe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140175fe0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140175fe0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140175fe0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140175fe0
