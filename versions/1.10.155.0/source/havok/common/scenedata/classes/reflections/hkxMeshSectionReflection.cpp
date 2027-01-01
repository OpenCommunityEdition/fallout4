#include "f4_common.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141a863d0
// finishLoadedObjecthkxMeshSection   hkxmeshsectionreflection.cpp:80
namespace f4m_141a863e0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e01cc0;

void finishLoadedObjecthkxMeshSection_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e01cc0;
    }
}
}   // namespace f4m_141a863e0

// @f4 0x141a863f0
// cleanupLoadedObjecthkxMeshSection   hkxmeshsectionreflection.cpp:86
namespace f4m_141a86400 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxMeshSection_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a86400

// @f4 0x141a86400
// getVtablehkxMeshSection   hkxmeshsectionreflection.cpp:90
namespace f4m_141a86410 {
extern unsigned char DAT_142e01cc0[];

void* getVtablehkxMeshSection_f()
{
    return DAT_142e01cc0;
}
}   // namespace f4m_141a86410

// @f4 0x141a86410
// hkArrayUtil::destruct<hkMeshBoneIndexMapping>   hkarrayutil.inl:66
namespace f4m_141a86420 {
// src: PC_PDB_2019 0x141a86420
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator : public hkContainerHeapAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct hkMeshBoneIndexMapping
{
	hkArray<short, hkContainerHeapAllocator> m_map;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141a86420
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkMeshBoneIndexMapping>(hkMeshBoneIndexMapping* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141a86420

// @f4 0x141a86490
// hkArrayUtil::destruct<hkRefPtr<hkxIndexBuffer> >   hkarrayutil.inl:66
namespace f4m_141a864a0 {
// hkArrayUtil_destruct: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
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

template void hkArrayUtil::hkArrayUtil_destruct<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141a864a0

// @f4 0x141a86510
// hkArrayUtil::destruct<hkRefPtr<hkxVertexAnimation> >   hkarrayutil.inl:66
namespace f4m_141a86520 {
// hkArrayUtil_destruct_2: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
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
    static void hkArrayUtil_destruct_2(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_2<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141a86520

// @f4 0x141a86620
// hkArray<hkMeshBoneIndexMapping,hkContainerHeapAllocator>::~hkArray<hkMeshBoneIndexMapping,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a86630 {
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

namespace hkaMeshBinding
{
	struct hkMeshBoneIndexMapping
	{
		hkArray<short, hkContainerHeapAllocator> m_map;
	};
}


// src: PC_PDB_2019 0x141a86630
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

// src: PC_PDB_2019 0x141a86630
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template hkArray<hkaMeshBinding::hkMeshBoneIndexMapping, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a86630

// @f4 0x141a866e0
// hkArray<hkRefPtr<hkxIndexBuffer>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkxIndexBuffer>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a866f0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxIndexBuffer : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a866f0
template <>
hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141a866f0

// @f4 0x141a867b0
// hkArray<hkRefPtr<hkxVertexAnimation>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkxVertexAnimation>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a867c0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxVertexAnimation : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a867c0
template <>
hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141a867c0

// @f4 0x141a868b0
// hkRefPtr<hkxIndexBuffer>::~hkRefPtr<hkxIndexBuffer>   hkrefptr.inl:61
namespace f4m_141a868c0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141a868c0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a868c0();
};

hkRefPtr_141a868c0::~hkRefPtr_141a868c0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141a868c0

// @f4 0x141a86910
// hkRefPtr<hkxMaterial>::~hkRefPtr<hkxMaterial>   hkrefptr.inl:61
namespace f4m_141a86920 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141a86920 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a86920();
};

hkRefPtr_141a86920::~hkRefPtr_141a86920() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141a86920

// @f4 0x141a86970
// hkRefPtr<hkxVertexAnimation>::~hkRefPtr<hkxVertexAnimation>   hkrefptr.inl:61
namespace f4m_141a86980 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141a86980 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a86980();
};

hkRefPtr_141a86980::~hkRefPtr_141a86980() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141a86980

// @f4 0x141a869d0
// hkRefPtr<hkxVertexBuffer>::~hkRefPtr<hkxVertexBuffer>   hkrefptr.inl:61
namespace f4m_141a869e0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141a869e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a869e0();
};

hkRefPtr_141a869e0::~hkRefPtr_141a869e0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141a869e0

// @f4 0x141a86a30
// hkMeshBoneIndexMapping::~hkMeshBoneIndexMapping
namespace f4m_141a86a40 {
// src: PC_PDB_2019 0x141a86a40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed_141a86a40;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141a86a40
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141a86a40
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed_141a86a40, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141a86a40

// @f4 0x141a86e20
// hkMeshBoneIndexMapping::operator delete   hkindexedtransformset.h:21
namespace f4m_141a86e30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMeshBoneIndexMapping_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a86e30

// @f4 0x141a86e60
// hkxMeshSection::operator delete   hkxmeshsection.h:28
namespace f4m_141a86e70 {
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

void hkxMeshSection_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a86e70

// @f4 0x141a86eb0
// hkRefPtr<hkxIndexBuffer>::`scalar deleting destructor'
namespace f4m_141a86ec0 {
// src: PC_PDB_2019 0x141a86ec0

struct hkRefObj_141a86ec0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141a86ec0 {
    hkRefObj_141a86ec0* m_pntr;
};

hkRefPtr_141a86ec0* target_141a86ec0(hkRefPtr_141a86ec0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141a86ec0

// @f4 0x141a86f20
// hkRefPtr<hkxVertexAnimation>::`scalar deleting destructor'
namespace f4m_141a86f30 {
// src: PC_PDB_2019 0x141a86f30

struct hkRefObj_141a86f30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141a86f30 {
    hkRefObj_141a86f30* m_pntr;
};

hkRefPtr_141a86f30* target_141a86f30(hkRefPtr_141a86f30* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141a86f30

// @f4 0x141a86f90
// hkMeshBoneIndexMapping::`scalar deleting destructor'
namespace f4m_141a86fa0 {
// src: PC_PDB_2019 0x141a86fa0
// hkMeshBoneIndexMapping's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap heap, freeing the class size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct Element141a86fa0_0
{
    uint8_t unk00[0x2];
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

struct hkMeshBoneIndexMapping
{
    ~hkMeshBoneIndexMapping() {}

    void operator delete(void* p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkMeshBoneIndexMapping));
    }

    void* hkMeshBoneIndexMapping_scalar_deleting_destructor(unsigned int auiFlags);

    hkArray<Element141a86fa0_0, hkContainerHeapAllocator> m_array0;
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkMeshBoneIndexMapping::hkMeshBoneIndexMapping_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkMeshBoneIndexMapping::~hkMeshBoneIndexMapping();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141a86fa0

// @f4 0x142ae8f80
// `dynamic initializer for 'hkxMeshSectionClass''   hkxmeshsectionreflection.cpp:70
namespace f4m_142ae8f90 {
extern unsigned char hkxMeshSectionClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxMeshSectionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxMeshSectionClass()
{
    hkClass_ctor(hkxMeshSectionClass_f, "hkxMeshSection", hkReferencedObjectClass_f, 112, 0, 0, 0, 0, hkxMeshSectionClass_Members, 7, 0, 0, 0, 5);
}
}   // namespace f4m_142ae8f90

// @f4 0x142ae8ff0
// `dynamic initializer for 'hkxMeshSectionTypeInfo''   hkxmeshsectionreflection.cpp:112
namespace f4m_142ae9000 {
extern const char* hkxMeshSectionTypeInfo_f;
extern const char* DAT_145b0b9d8;
extern void* DAT_145b0b9e0;
extern void* DAT_145b0b9e8;
extern void* DAT_145b0b9f0;
extern unsigned __int64 DAT_145b0b9f8;
void* getVtablehkxMeshSection_f();
void finishLoadedObjecthkxMeshSection_f(void* apObject);
void cleanupLoadedObjecthkxMeshSection_f(void* apObject);

void init_hkxMeshSectionTypeInfo()
{
	void* pType = getVtablehkxMeshSection_f();
	hkxMeshSectionTypeInfo_f = "hkxMeshSection";
	DAT_145b0b9d8 = "!hkxMeshSection";
	DAT_145b0b9e0 = finishLoadedObjecthkxMeshSection_f;
	DAT_145b0b9e8 = cleanupLoadedObjecthkxMeshSection_f;
	DAT_145b0b9f0 = pType;
	DAT_145b0b9f8 = 0x70;
}
}   // namespace f4m_142ae9000
