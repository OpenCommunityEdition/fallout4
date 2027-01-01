#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1414d7340
// hkRefCountedProperties::hkRefCountedProperties   hkrefcountedproperties.cpp:22
namespace f4m_1414d7350 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkRefCountedProperties_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_1414d7350

// @f4 0x1414d7360
// hkRefCountedProperties::hkRefCountedProperties   hkrefcountedproperties.cpp:28
namespace f4m_1414d7370 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_append(Object*, void*, unsigned __int64, unsigned int);

Object* hkRefCountedProperties_ctor_2(Object* apThis, Arg1* apArg1)
{
	apThis->uc = 0x80000000;
	apThis->u0 = 0;
	apThis->u8 = 0;
	hkArrayBase_append(apThis, hkContainerHeapAllocator_s_alloc, apArg1->u0, apArg1->u8);
	return apThis;
}
}   // namespace f4m_1414d7370

// @f4 0x1414d73a0
// hkRefCountedProperties::hkRefCountedProperties   hkrefcountedproperties.cpp:37
namespace f4m_1414d73b0 {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* hkRefCountedProperties_ctor_3(void* value)
{
    return value;
}
}   // namespace f4m_1414d73b0

// @f4 0x1414d73b0
// hkRefCountedProperties::~hkRefCountedProperties   hkrefcountedproperties.cpp:43
namespace f4m_1414d73c0 {
// Container heap allocator singleton (hkContainerHeapAllocator::s_alloc). Its vtable's
// fifth entry frees a block. // src: PDB 1.10.155
struct AllocatorVTable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
    AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// Polymorphic root of the Havok object hierarchy. // src: PDB 1.10.155
struct hkBaseObject {
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}  // dummy that fixes the vtable layout // src: PDB 1.10.155
};

// Reference-counted Havok base object. m_memSizeAndRefCount packs the allocation
// size in its high word and the reference count in its low word; a zero size
// disables reference counting. // src: CommonLibF4, PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
    virtual const void* GetClassType() const { return nullptr; }
    virtual void DeleteThisReferencedObject() const {}
    union {
        volatile long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };
};

// One property slot: a referenced object plus its key and flags. // src: PDB 1.10.155
struct PropertyEntry {
    hkReferencedObject* m_object;  // 0x00 (hkRefPtr<hkReferencedObject>::m_pntr)
    uint16_t m_key;                // 0x08
    uint16_t m_flags;              // 0x0a
};

struct PropertyArray {
    PropertyEntry* m_data;         // 0x00
    int m_size;                    // 0x08
    int m_capacityAndFlags;        // 0x0c
};

struct hkRefCountedProperties {
    PropertyArray m_entries;
};

// Releases every property object in reverse order, then frees the entry array.
// src: PDB 1.10.155 (hkRefCountedProperties::~hkRefCountedProperties)
void hkRefCountedProperties_dtor(hkRefCountedProperties* properties)
{
    PropertyEntry* entries = properties->m_entries.m_data;
    int last = properties->m_entries.m_size - 1;
    __int64 index = last;
    if (last >= 0)
    {
        PropertyEntry* entry = &entries[index];
        do
        {
            hkReferencedObject* object = entry->m_object;
            if (object != nullptr && object->m_memSize != 0)
            {
                long previous;
                long updated;
                do
                {
                    previous = object->m_memSizeAndRefCount;
                    updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                } while (_InterlockedCompareExchange(&object->m_memSizeAndRefCount, updated, previous) != previous);
                if ((uint16_t)updated == 0)
                {
                    object->DeleteThisReferencedObject();
                }
            }
            entry->m_object = nullptr;
            --entry;
            --index;
        } while (index >= 0);
    }

    int capacity = properties->m_entries.m_capacityAndFlags;
    properties->m_entries.m_size = 0;
    if (capacity >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, properties->m_entries.m_data,
                                      16 * (capacity & 0x3fffffff));
    }
    properties->m_entries.m_data = nullptr;
    properties->m_entries.m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_1414d73c0

// @f4 0x1414d7480
// hkRefCountedProperties::removeProperty   hkrefcountedproperties.cpp:87
namespace f4m_1414d7490 {
// hkRefCountedProperties::removeProperty
// src: PC_PDB_2019 0x1414d7490

class hkRefCountedProperties {
public:
    typedef hkUint16 PropertyKey;

    struct Entry {
        hkRefPtr<hkReferencedObject> m_object;  // 00
        hkUint16 m_key;                         // 08
        hkUint16 m_flags;                       // 0A
    };

    void removeProperty(PropertyKey key);

    hkArray<Entry> m_entries;  // 00
};

void hkRefCountedProperties::removeProperty(PropertyKey key)
{
    for (int i = m_entries.getSize() - 1; i >= 0; --i) {
        if (m_entries[i].m_key == key) {
            m_entries.removeAt(i);
            return;
        }
    }
}
}   // namespace f4m_1414d7490

// @f4 0x1414d7590
// hkRefCountedProperties::replaceProperty   hkrefcountedproperties.cpp:102
namespace f4m_1414d75a0 {
typedef uint64_t code_t(...);


void hkError_messageWarning(uint32_t a1,uint64_t a2,uint64_t a3,uint32_t a4);
uint64_t * hkErrStream_ctor(uint64_t *a1,int64_t a2,int a3);
void hkErrStream_dtor(uint64_t *a1);
int64_t hkOstream_op_shift_left(int64_t, uint64_t);
int64_t hkOstream_op_shift_left_2(int64_t a1,uint16_t a2);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};
static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkRefCountedProperties_replaceProperty(int64_t *a1,short a2,int64_t a3)
{

  int64_t l2;
  int64_t *pl3;
  int i4;
  uint64_t u5;
  int64_t l6;
  int64_t l7;


  uint8_t s238 [32];
  uint8_t s218 [512];
  
  i4 = (int)a1[1] + -1;
  l6 = (int64_t)i4;
  if (i4 >= 0) {
    l7 = l6 << 4;
    do {
      l2 = *a1;
      if (*(short *)(l2 + 8 + l7) == a2) {
        if ((a3 != 0)) {
          HkAddReference((void *)a3);
        }
        pl3 = *(int64_t **)(l2 + l7);
        if ((pl3 != (int64_t *)0x0)) {
          HkRemoveReference((void *)pl3);
        }
        *(int64_t *)(l2 + l7) = a3;
      }
      l7 = l7 + -0x10;
      l6 = l6 + -1;
    } while (l6 >= 0);
  }
  hkErrStream_ctor((uint64_t *)(s238),(int64_t)(s218),0x200);
  u5 = hkOstream_op_shift_left((int64_t)(s238),(uint64_t)("Failed to locate key "));
  u5 = hkOstream_op_shift_left_2(u5,a2);
  hkOstream_op_shift_left(u5,(uint64_t)(" among the existing properties!"));
  hkError_messageWarning(0x1d11daed,(uint64_t)(s218),(uint64_t)("Types\\Properties\\hkRefCountedProperties.cpp"),0x70);
                    
  hkErrStream_dtor((uint64_t *)(s238));
}
}   // namespace f4m_1414d75a0

// @f4 0x1414d76f0
// hkRefCountedProperties::accessProperty   hkrefcountedproperties.cpp:121
namespace f4m_1414d7700 {
// Havok 2014.1 hkRefCountedProperties.h
class hkRefCountedProperties
{
public:
	typedef hkUint16 PropertyKey;

	struct Entry
	{
		hkRefPtr<hkReferencedObject> m_object;
		PropertyKey m_key;
		hkUint16 m_flags;
	};

	hkReferencedObject* accessProperty(PropertyKey propertyKey) const;
	__forceinline int getNumKeys() const { return m_entries.getSize(); }
	__forceinline PropertyKey getKey(int idx) const { return m_entries[idx].m_key; }

protected:
	hkArray<Entry> m_entries;
};

// src: PC_PDB_2019 0x1414d7700
hkReferencedObject* hkRefCountedProperties::accessProperty(PropertyKey propertyKey) const
{
	hkReferencedObject* result = 0;
	const Entry* entries = m_entries.begin();
	for (int k = getNumKeys() - 1; k >= 0; k--)
	{
		if (getKey(k) == propertyKey)
		{
			result = entries[k].m_object;
			break;
		}
	}
	return result;
}
}   // namespace f4m_1414d7700

// @f4 0x1414d7740
// hkRefCountedProperties::addPropertyInternal   hkrefcountedproperties.cpp:49
namespace f4m_1414d7750 {
// Havok 2014.1 hkRefCountedProperties.h, only what this function uses.
class hkRefCountedProperties
{
	public:

		typedef hkUint16 PropertyKey;

		struct Entry
		{
			public:

				enum
				{
					INVALID_PROPERTY_KEY	= (PropertyKey)-1,
				};

				Entry()
				:	m_object(0)
				,	m_key(INVALID_PROPERTY_KEY)
				,	m_flags(0)
				{}

				__forceinline PropertyKey getKey() const			{ return m_key; }
				__forceinline void setKey(PropertyKey newKey)		{ m_key = newKey; }

			public:

				hkRefPtr<hkReferencedObject> m_object;
				PropertyKey m_key;
				hkUint16 m_flags;
		};

	protected:

		enum ReferenceCountHandling
		{
			REFERENCE_COUNT_INCREMENT,
			REFERENCE_COUNT_IGNORE,
		};

		void addPropertyInternal(PropertyKey propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling);

	protected:

		hkArray<Entry> m_entries;
};

// Replaces the object under a key, or appends a new entry for it.
// src: PC_PDB_2019 0x1414d7750
void hkRefCountedProperties::addPropertyInternal(PropertyKey propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling)
{
	for (int i = m_entries.getSize() - 1; i >= 0; i--)
	{
		Entry& entry = m_entries[i];
		if ( entry.getKey() == propertyKey )
		{
			if ( referenceHandling == REFERENCE_COUNT_INCREMENT )
			{
				entry.m_object = propertyObject;
			}
			else
			{
				entry.m_object = hkRefNew<hkReferencedObject>(propertyObject);
			}
			return;
		}
	}

	Entry& entry = m_entries.expandOne();
	entry.setKey(propertyKey);
	if ( referenceHandling == REFERENCE_COUNT_INCREMENT )
	{
		entry.m_object = propertyObject;
	}
	else
	{
		entry.m_object.setAndDontIncrementRefCount(propertyObject);
	}
}
}   // namespace f4m_1414d7750

// @f4 0x1414d7fd0
// hkArrayBase<hkRefCountedProperties::Entry>::_expandOne   hkarray.inl:361
namespace f4m_1414d7fe0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x1414d7fe0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject;

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkRefCountedProperties
{
public:
    enum
    {
        INVALID_PROPERTY_KEY = 0xffff
    };

    struct Entry
    {
        Entry() : m_key(INVALID_PROPERTY_KEY), m_flags(0) {}

        hkRefPtr<hkReferencedObject> m_object;
        hkUint16                     m_key;
        hkUint16                     m_flags;
    };
};

template hkRefCountedProperties::Entry& hkArrayBase<hkRefCountedProperties::Entry>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_1414d7fe0

// @f4 0x1414d8230
// hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414d8240 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject;

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkRefCountedProperties
{
public:
    enum
    {
        INVALID_PROPERTY_KEY = 0xffff
    };

    struct Entry
    {
        Entry() : m_key(INVALID_PROPERTY_KEY), m_flags(0) {}

        hkRefPtr<hkReferencedObject> m_object;
        hkUint16                     m_key;
        hkUint16                     m_flags;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414d8240
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkRefCountedProperties::Entry& hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_1414d8240
