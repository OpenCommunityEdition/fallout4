#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f58280
// hkArrayUtil::construct<hkSkinnedMeshShape::BoneSection>   hkarrayutil.inl:15
namespace f4m_141f58290 {
struct Item16_141f58290
{
    uint8_t unk00[0x10];
};

void hkSkinnedMeshShape_BoneSection_ctor(Item16_141f58290* item);

void hkArrayUtil_construct(Item16_141f58290* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141f58290* current = items;
    do
    {
        if (current != 0)
            hkSkinnedMeshShape_BoneSection_ctor(current);
        current = (Item16_141f58290*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141f58290

// @f4 0x141f58310
// hkArrayUtil::destruct<hkSkinnedMeshShape::BoneSection>   hkarrayutil.inl:66
namespace f4m_141f58320 {
// hkArrayUtil_destruct: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct<Entry>(Entry* t, int n);
}   // namespace f4m_141f58320

// @f4 0x141f588e0
// hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>::~hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f588f0 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkContainerHeapAllocator {};

struct hkSkinnedMeshShape
{
    struct BoneSection
    {
        hkReferencedObject* m_startBoneIndex;   // 0x00
        int m_numBones;                         // 0x08
        int m_pad;

        ~BoneSection()
        {
            if (m_startBoneIndex)
                m_startBoneIndex->removeReference();
            m_startBoneIndex = 0;
        }
    };
};

template <typename T, typename A>
class hkArray
{
public:
    ~hkArray();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f588f0
template <>
hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::~hkArray()
{
    hkSkinnedMeshShape::BoneSection* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~BoneSection();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkSkinnedMeshShape::BoneSection));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f588f0

// @f4 0x141f589b0
// hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>::~hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f589c0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f589c0

// @f4 0x141f58a10
// hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>::~hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f58a20 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f58a20)

struct hkMemoryAllocator_141f58a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f58a20 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141f58a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f58a20() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f58a20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f58a20<Elem_141f58a20>;
}   // namespace f4m_141f58a20

// @f4 0x141f58c30
// hkSkinnedMeshShape::operator delete   hkskinnedmeshshape.h:26
namespace f4m_141f58c40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkSkinnedMeshShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f58c40

// @f4 0x141f58c80
// hkStorageSkinnedMeshShape::operator delete   hkskinnedmeshshape.h:158
namespace f4m_141f58c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkStorageSkinnedMeshShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f58c90

// @f4 0x141f58f80
// hkSkinnedMeshShape::`scalar deleting destructor'
namespace f4m_141f58f90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkSkinnedMeshShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f58f90(hkObj* self, uint32_t flags) {
    hkSkinnedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f58f90

// @f4 0x141f590a0
// hkArrayBase<hkSkinnedMeshShape::BoneSection>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f590b0 {
// hkArrayBase_clearAndDeallocate_2: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& alloc);
}   // namespace f4m_141f590b0

// @f4 0x141f59170
// hkArrayBase<hkSkinnedMeshShape::BoneSet>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f59180 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f59180)

struct hkMemoryAllocator_141f59180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f59180 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f59180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f59180& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f59180<Elem_141f59180>;
}   // namespace f4m_141f59180

// @f4 0x141f591d0
// hkArrayBase<hkSkinnedMeshShape::Part>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f591e0 {
// src: PC_PDB_2019 0x141f591e0

struct hkMemoryAllocator_141f591e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f591e0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141f591e0(hkArrayBase_141f591e0* self, hkMemoryAllocator_141f591e0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141f591e0

// @f4 0x141f59280
// hkArrayBase<hkSkinnedMeshShape::BoneSet>::_expandOne   hkarray.inl:361
namespace f4m_141f59290 {
struct IntArray_141f59770;

struct IntArray_141f59290
{
    int32_t* data;      
    int32_t size;       
    uint32_t flags;     
};
void hkArrayUtil_reserveMore(void*,IntArray_141f59770*,uint32_t);

int32_t* hkArrayBase_expandOne(IntArray_141f59290* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_141f59770*)array, 4);

    return array->data + array->size++;
}
}   // namespace f4m_141f59290

// @f4 0x141f59420
// hkArrayBase<hkSkinnedMeshShape::Part>::begin   hkarray.inl:468
namespace f4m_141f59430 {
struct Obj_141f59430
{
    void* f;
    void* hkArrayBase_begin();
};

void* Obj_141f59430::hkArrayBase_begin()
{
    return f;
}
}   // namespace f4m_141f59430

// @f4 0x141f59440
// hkArrayBase<hkSkinnedMeshShape::BoneSection>::clear   hkarray.inl:90
namespace f4m_141f59450 {
// src: PC_PDB_2019 0x141f59450
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkSkinnedMeshShape
{
	struct BoneSection
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~BoneSection()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141f59450
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkSkinnedMeshShape::BoneSection>;
}   // namespace f4m_141f59450

// @f4 0x141f59570
// hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f59580 {
// src: PC_PDB_2019 0x141f59580
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141f59580
{
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem_141f59580()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141f59580
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141f59580, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141f59580

// @f4 0x141f59640
// hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f59650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59650)

struct hkMemoryAllocator_141f59650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f59650 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f59650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f59650*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f59650<Elem_141f59650>;
}   // namespace f4m_141f59650

// @f4 0x141f596a0
// hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f596b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f596b0)

struct hkMemoryAllocator_141f596b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f596b0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141f596b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f596b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f596b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f596b0<Elem_141f596b0>;
}   // namespace f4m_141f596b0

// @f4 0x141f59760
// hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f59770 {
struct IntArray_141f59770
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_141f59770* array, uint32_t allocatorTag);

int32_t* hkArray_expandOne(IntArray_141f59770* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_141f59770

// @f4 0x141f59800
// hkArrayBase<hkSkinnedMeshShape::BoneSection>::getSize   hkarray.inl:41
namespace f4m_141f59810 {
struct Obj_141f59810
{
    char pad[8];
    int f;
    int hkArrayBase_getSize();
};

int Obj_141f59810::hkArrayBase_getSize()
{
    return f;
}
}   // namespace f4m_141f59810

// @f4 0x141f59810
// hkArrayBase<hkSkinnedMeshShape::BoneSet>::getSize   hkarray.inl:41
namespace f4m_141f59820 {
struct Obj_141f59820
{
    char pad[8];
    int f;
    int hkArrayBase_getSize_2();
};

int Obj_141f59820::hkArrayBase_getSize_2()
{
    return f;
}
}   // namespace f4m_141f59820

// @f4 0x141f59820
// hkArrayBase<hkSkinnedMeshShape::Part>::getSize   hkarray.inl:41
namespace f4m_141f59830 {
struct Obj_141f59830
{
    char pad[8];
    int f;
    int hkArrayBase_getSize_3();
};

int Obj_141f59830::hkArrayBase_getSize_3()
{
    return f;
}
}   // namespace f4m_141f59830

// @f4 0x141f59830
// hkHandle<unsigned short,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>::invalid   hkhandle.h:78
namespace f4m_141f59840 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkHandle_invalid(Object* apArg1)
{
    apArg1->m0 = 0xffff;
    return apArg1;
}
}   // namespace f4m_141f59840

// @f4 0x141f59850
// hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141f59860 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkSkinnedMeshShape
{
public:
    __declspec(align(16)) struct Part
    {
        uint8_t m_data[0x30];
    };
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f59860
template <>
void hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::pushBack(const hkSkinnedMeshShape::Part& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkSkinnedMeshShape::Part));
    }
    new (m_data + m_size) hkSkinnedMeshShape::Part(e);
    ++m_size;
}
}   // namespace f4m_141f59860

// @f4 0x141f598c0
// hkSkinnedMeshShape::setName   hkskinnedmeshshape.h:124
namespace f4m_141f598d0 {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_setName() {
}
}   // namespace f4m_141f598d0

// @f4 0x141f59930
// hkSkinnedMeshShape::sortParts   hkskinnedmeshshape.h:146
namespace f4m_141f59940 {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_sortParts() {
}
}   // namespace f4m_141f59940

// @f4 0x141f59950
// hkHandle<unsigned short,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>::value   hkhandle.h:67
namespace f4m_141f59960 {
struct Obj_141f59960
{
    unsigned short f;
    unsigned short hkHandle_value();
};

unsigned short Obj_141f59960::hkHandle_value()
{
    return f;
}
}   // namespace f4m_141f59960
