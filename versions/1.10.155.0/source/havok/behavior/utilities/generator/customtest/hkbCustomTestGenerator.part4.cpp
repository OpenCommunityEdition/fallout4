#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141f4b570
// hkMemoryAllocator::_bufAlloc<hkbBindable *>   hkmemoryallocator.h:187
namespace f4m_141f4b580 {
struct Allocator_141f4b580 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc(Allocator_141f4b580* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141f4b580

// @f4 0x141f4b5b0
// hkMemoryAllocator::_bufAlloc<hkbCustomIdSelector *>   hkmemoryallocator.h:187
namespace f4m_141f4b5c0 {
struct Allocator_141f4b5c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_2(Allocator_141f4b5c0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141f4b5c0

// @f4 0x141f4b670
// hkArrayUtil::constructWithArray<hkbCustomTestGeneratorNestedTypesBase>   hkarrayutil.inl:52
namespace f4m_141f4b680 {
void hkbCustomTestGeneratorNestedTypesBase_ctor_2(unsigned __int64, unsigned __int64);

void hkArrayUtil_constructWithArray(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hkbCustomTestGeneratorNestedTypesBase_ctor_2(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x2c0;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace f4m_141f4b680

// @f4 0x141f4b6c0
// hkArrayUtil::constructWithArray<hkRefPtr<hkbCustomIdSelector> >   hkarrayutil.inl:52
namespace f4m_141f4b6d0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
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

class hkbCustomIdSelector : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr<T>& rp) throw()
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    T* m_pntr;
};

namespace hkTrait { template <int N> struct TraitBool {}; }

struct hkArrayUtil
{
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f4b6d0
template <class T>
void hkArrayUtil::constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; i++)
        new (t + i) T(tcopy[i]);
}

template void hkArrayUtil::constructWithArray<hkRefPtr<hkbCustomIdSelector> >(hkRefPtr<hkbCustomIdSelector>*, int, const hkRefPtr<hkbCustomIdSelector>*, hkTrait::TraitBool<0>);
}   // namespace f4m_141f4b6d0

// @f4 0x141f4b720
// hkArrayUtil::constructWithArray<hkRefPtr<hkbModifier> >   hkarrayutil.inl:52
namespace f4m_141f4b730 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbModifier : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }

private:
    T* m_pntr;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f4b730
template <>
void hkArrayUtil::constructWithArray<hkRefPtr<hkbModifier>>(
    hkRefPtr<hkbModifier>* t, int n,
    const hkRefPtr<hkbModifier>* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkRefPtr<hkbModifier>(tcopy[i]);
}
}   // namespace f4m_141f4b730

// @f4 0x141f4b790
// hkArrayUtil::destruct<hkbCustomTestGeneratorNestedTypesBase>   hkarrayutil.inl:66
namespace f4m_141f4b7a0 {
struct Element_141f4b7a0 {
    virtual void unk00(int flags);
    char unk08[0x2c0 - 8];
};

void hkArrayUtil_destruct(Element_141f4b7a0* elements, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        elements[index].unk00(0);
    }
}
}   // namespace f4m_141f4b7a0

// @f4 0x141f4b7f0
// hkArrayUtil::destruct<hkRefPtr<hkbCustomIdSelector> >   hkarrayutil.inl:66
namespace f4m_141f4b800 {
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
}   // namespace f4m_141f4b800

// @f4 0x141f4b870
// hkArrayUtil::destruct<hkRefPtr<hkbModifier> >   hkarrayutil.inl:66
namespace f4m_141f4b880 {
// hkArrayUtil_destruct_3: destroys a run of reference-counted object pointers from the last to the first, releasing each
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
    static void hkArrayUtil_destruct_3(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_3<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141f4b880

// @f4 0x141f4c020
// hkArray<hkbCustomIdSelector *,hkContainerHeapAllocator>::~hkArray<hkbCustomIdSelector *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f4c030 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f4c030)

struct hkMemoryAllocator_141f4c030 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f4c030 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f4c030 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f4c030*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f4c030<Elem_141f4c030>;
}   // namespace f4m_141f4c030

// @f4 0x141f4c080
// hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>::~hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f4c090 {
// src: PC_PDB_2019 0x141f4c090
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

struct Elem_141f4c090
{
	virtual ~Elem_141f4c090();

	char m_pad[696];
};

template <typename T, typename A>
class hkArrayOut_141f4c090
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141f4c090();
};

// src: PC_PDB_2019 0x141f4c090
template <typename T, typename A>
hkArrayOut_141f4c090<T, A>::~hkArrayOut_141f4c090()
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
template hkArrayOut_141f4c090<Elem_141f4c090, hkContainerHeapAllocator>::~hkArrayOut_141f4c090();
}   // namespace f4m_141f4c090

// @f4 0x141f4c130
// hkArray<hkRefPtr<hkbCustomIdSelector>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkbCustomIdSelector>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f4c140 {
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

class hkbCustomIdSelector : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4c140
template <>
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141f4c140

// @f4 0x141f4c200
// hkArray<hkRefPtr<hkbModifier>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkbModifier>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f4c210 {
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

class hkbModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4c210
template <>
hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141f4c210

// @f4 0x141f4d080
// hkArray<hkbBindable *,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141f4d090 {
struct hkMemoryAllocator_141f4d090 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141f4d090 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141f4d090& operator=(const hkArray_141f4d090& a);
};

// src: PC_PDB_2019 0x141f4d090
hkArray_141f4d090& hkArray_141f4d090::operator=(const hkArray_141f4d090& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141f4d090*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141f4d090*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141f4d090

// @f4 0x141f4d130
// hkArray<hkbCustomIdSelector *,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141f4d140 {
struct hkMemoryAllocator_141f4d140 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141f4d140 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141f4d140& operator=(const hkArray_141f4d140& a);
};

// src: PC_PDB_2019 0x141f4d140
hkArray_141f4d140& hkArray_141f4d140::operator=(const hkArray_141f4d140& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141f4d140*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141f4d140*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141f4d140

// @f4 0x141f4d880
// hkRefPtr<hkbModifier>::operator=   hkrefptr.inl:73
namespace f4m_141f4d890 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f4d890)

struct hkRefObj_141f4d890 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f4d890*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f4d890 {
    const hkRefObj_141f4d890* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_141f4d890& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f4d890(hkRefPtr_141f4d890* a, const hkRefPtr_141f4d890& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_141f4d890

// @f4 0x141f4f270
// hkRefPtr<hkbCustomIdSelector>::`scalar deleting destructor'
namespace f4m_141f4f280 {
// src: PC_PDB_2019 0x141f4f280

struct hkRefObj_141f4f280 {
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

struct hkRefPtr_141f4f280 {
    hkRefObj_141f4f280* m_pntr;
};

hkRefPtr_141f4f280* target_141f4f280(hkRefPtr_141f4f280* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141f4f280

// @f4 0x141f4f2e0
// hkRefPtr<hkbModifier>::`scalar deleting destructor'
namespace f4m_141f4f2f0 {
// src: PC_PDB_2019 0x141f4f2f0
// hkRefPtr<hkbModifier>::`scalar deleting destructor'(unsigned int)
//
// The pointer hkRefPtr holds is a Havok referenced object: its vtable slot at +0x18 deletes it,
// and the dword at +8 packs the 16-bit reference count under the object's memory size and flags.
// Releasing the reference drops the count and, when it reaches zero, asks the object to delete itself.

class hkbModifier
{
public:
    virtual ~hkbModifier();
    virtual const void* getClassType() const;   // +0x08
    virtual int getReferenceCount() const;      // +0x10
    virtual void deleteThis();                  // +0x18

    union
    {
        uint32_t m_referenceCountWord;          // +0x08
        struct
        {
            uint16_t m_referenceCount;          // low half: the count
            uint16_t m_memSizeAndFlags;         // high half: zero for objects that are not counted
        };
    };
};

struct hkRefPtr
{
    hkbModifier* m_pntr;
};

void* hkRefPtr_scalar_deleting_destructor(hkRefPtr* self, unsigned int flags)
{
    hkbModifier* pntr = self->m_pntr;
    if (pntr != 0 && pntr->m_memSizeAndFlags != 0)
    {
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = pntr->m_referenceCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange((long*)&pntr->m_referenceCountWord,
                                           (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            pntr->deleteThis();
    }
    self->m_pntr = 0;
    return self;
}
}   // namespace f4m_141f4f2f0

// @f4 0x141f4f700
// hkArrayBase<hkbCustomIdSelector *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f4f710 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f4f710

// @f4 0x141f4f760
// hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f4f770 {
// src: PC_PDB_2019 0x141f4f770
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_141f4f770
{
	virtual ~Elem_141f4f770();

	char m_pad[696];
};

template <typename T>
class hkArrayBase_141f4f770
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f4f770
template <typename T>
void hkArrayBase_141f4f770<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_141f4f770<Elem_141f4f770>;
}   // namespace f4m_141f4f770

// @f4 0x141f4f810
// hkArrayBase<hkRefPtr<hkbCustomIdSelector> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f4f820 {
struct hkReferencedObject_141f4f820 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f4f820 {
    const hkReferencedObject_141f4f820* m_pntr;
    ~hkRefPtr_141f4f820() {
        const hkReferencedObject_141f4f820* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141f4f820 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141f4f820 {
    hkRefPtr_141f4f820* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f4f820& alloc);
};

// src: PC_PDB_2019 0x141f4f820
void hkArrayBase_141f4f820::_clearAndDeallocate(hkMemoryAllocator_141f4f820& alloc) {
    hkRefPtr_141f4f820* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f4f820();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141f4f820));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f4f820

// @f4 0x141f4f8e0
// hkArrayBase<hkRefPtr<hkbModifier> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f4f8f0 {
struct hkReferencedObject_141f4f8f0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f4f8f0 {
    const hkReferencedObject_141f4f8f0* m_pntr;
    ~hkRefPtr_141f4f8f0() {
        const hkReferencedObject_141f4f8f0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141f4f8f0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141f4f8f0 {
    hkRefPtr_141f4f8f0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f4f8f0& alloc);
};

// src: PC_PDB_2019 0x141f4f8f0
void hkArrayBase_141f4f8f0::_clearAndDeallocate(hkMemoryAllocator_141f4f8f0& alloc) {
    hkRefPtr_141f4f8f0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f4f8f0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141f4f8f0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f4f8f0

// @f4 0x141f4f9b0
// hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::_reserve   hkarray.inl:76
namespace f4m_141f4f9c0 {
struct HashSlot_141f48980;
struct HashTable_141f48980;

struct HashSlot_141f4f9c0
{
    uint32_t value;
};

struct HashTable_141f4f9c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f48980*,void*,HashTable_141f48980*,int,int);

HashSlot_141f4f9c0* hkArrayBase_reserve(HashTable_141f4f9c0* table, HashSlot_141f4f9c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f48980*)slot, key, (HashTable_141f48980*)table, capacity, 0x2C0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f4f9c0

// @f4 0x141f4fa00
// hkArrayBase<hkRefPtr<hkbCustomIdSelector> >::_reserve   hkarray.inl:76
namespace f4m_141f4fa10 {
struct HashSlot_141f48980;
struct HashTable_141f48980;

struct HashSlot_141f4fa10
{
    uint32_t value;
};

struct HashTable_141f4fa10
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f48980*,void*,HashTable_141f48980*,int,int);

HashSlot_141f4fa10* hkArrayBase_reserve_2(HashTable_141f4fa10* table, HashSlot_141f4fa10* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f48980*)slot, key, (HashTable_141f48980*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f4fa10

// @f4 0x141f4fa50
// hkArrayBase<hkRefPtr<hkbModifier> >::_reserve   hkarray.inl:76
namespace f4m_141f4fa60 {
struct HashSlot_141f48980;
struct HashTable_141f48980;

struct HashSlot_141f4fa60
{
    uint32_t value;
};

struct HashTable_141f4fa60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f48980*,void*,HashTable_141f48980*,int,int);

HashSlot_141f4fa60* hkArrayBase_reserve_3(HashTable_141f4fa60* table, HashSlot_141f4fa60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f48980*)slot, key, (HashTable_141f48980*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f4fa60

// @f4 0x141f4fab0
// hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::clear   hkarray.inl:90
namespace f4m_141f4fac0 {
struct hkbCustomTestGeneratorNestedTypesBase
{
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad08[0x2b8];
};

template <class T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f4fac0
template <>
void hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::clear()
{
    hkbCustomTestGeneratorNestedTypesBase* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkbCustomTestGeneratorNestedTypesBase();
    m_size = 0;
}
}   // namespace f4m_141f4fac0

// @f4 0x141f4fb20
// hkArrayBase<hkRefPtr<hkbCustomIdSelector> >::clear   hkarray.inl:90
namespace f4m_141f4fb30 {
struct hkReferencedObject_141f4fb30 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f4fb30 {
    const hkReferencedObject_141f4fb30* m_pntr;
    ~hkRefPtr_141f4fb30() {
        const hkReferencedObject_141f4fb30* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141f4fb30 {
    hkRefPtr_141f4fb30* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f4fb30
void hkArrayBase_141f4fb30::clear() {
    hkRefPtr_141f4fb30* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f4fb30();
    }
    m_size = 0;
}
}   // namespace f4m_141f4fb30

// @f4 0x141f4fbd0
// hkArrayBase<hkRefPtr<hkbModifier> >::clear   hkarray.inl:90
namespace f4m_141f4fbe0 {
struct hkReferencedObject_141f4fbe0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f4fbe0 {
    const hkReferencedObject_141f4fbe0* m_pntr;
    ~hkRefPtr_141f4fbe0() {
        const hkReferencedObject_141f4fbe0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141f4fbe0 {
    hkRefPtr_141f4fbe0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f4fbe0
void hkArrayBase_141f4fbe0::clear() {
    hkRefPtr_141f4fbe0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f4fbe0();
    }
    m_size = 0;
}
}   // namespace f4m_141f4fbe0

// @f4 0x141f4fc80
// hkArray<hkbCustomIdSelector *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f4fc90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f4fc90)

struct hkMemoryAllocator_141f4fc90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f4fc90 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f4fc90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f4fc90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f4fc90<Elem_141f4fc90>;
}   // namespace f4m_141f4fc90

// @f4 0x141f4fce0
// hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f4fcf0 {
// src: PC_PDB_2019 0x141f4fcf0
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

struct Elem_141f4fcf0
{
	virtual ~Elem_141f4fcf0();

	char m_pad[696];
};

template <typename T, typename A>
class hkArrayOut_141f4fcf0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141f4fcf0();
};

// src: PC_PDB_2019 0x141f4fcf0
template <typename T, typename A>
hkArrayOut_141f4fcf0<T, A>::~hkArrayOut_141f4fcf0()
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
template hkArrayOut_141f4fcf0<Elem_141f4fcf0, hkContainerHeapAllocator>::~hkArrayOut_141f4fcf0();
}   // namespace f4m_141f4fcf0

// @f4 0x141f4fd90
// hkArray<hkRefPtr<hkbCustomIdSelector>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f4fda0 {
// src: PDB 1.10.155
struct hkbCustomIdSelector
{
	virtual void destructorSlot();
	virtual void firstVirtualTableFunction();
	virtual const void* getClassType();
	virtual void deleteThisReferencedObject();
	unsigned int m_memSizeAndRefCount;
};

// src: PDB 1.10.155
struct hkRefPtrSelector
{
	hkbCustomIdSelector* m_pntr;
};

// src: PDB 1.10.155
struct hkArraySelector
{
	hkRefPtrSelector* m_data;
	int m_size;
	int m_capacityAndFlags;
};

extern "C" unsigned __int64 hkContainerHeapAllocator_s_alloc;

void hkArray_clearAndDeallocate(hkArraySelector* self)
{
	hkRefPtrSelector* data = self->m_data;
	__int64 index = self->m_size - 1;
	while (index >= 0)
	{
		hkRefPtrSelector* element = &data[index];
		hkbCustomIdSelector* object = element->m_pntr;
		if (object != nullptr && (unsigned short)(object->m_memSizeAndRefCount >> 16) != 0)
		{
			unsigned int oldValue;
			unsigned int newValue;
			for (;;)
			{
				oldValue = object->m_memSizeAndRefCount;
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffffu);
				if (_InterlockedCompareExchange((long*)&object->m_memSizeAndRefCount,
					(long)newValue, (long)oldValue) == (long)oldValue)
					break;
			}
			if ((unsigned short)newValue == 0)
				object->deleteThisReferencedObject();
		}
		element->m_pntr = nullptr;
		--index;
	}
	unsigned int capacity = (unsigned int)self->m_capacityAndFlags;
	self->m_size = 0;
	if ((int)capacity >= 0)
	{
		unsigned int byteCount = (capacity & 0x3fffffffu) * 8;
		unsigned __int64* vtable = (unsigned __int64*)hkContainerHeapAllocator_s_alloc;
		((void(__fastcall*)(void*, void*, unsigned int))vtable[4])(&hkContainerHeapAllocator_s_alloc, self->m_data, byteCount);
	}
	self->m_data = nullptr;
	self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f4fda0

// @f4 0x141f4fe60
// hkArray<hkRefPtr<hkbModifier>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f4fe70 {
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

class hkbModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4fe70
template <>
void hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbModifier>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f4fe70

// @f4 0x141f50010
// hkArrayBase<hkRefPtr<hkbCustomIdSelector> >::copy   hkarray.inl:99
namespace f4m_141f50020 {
// src: PC_PDB_2019 0x141f50020

struct hkRefObj_141f50020 {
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

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkRefObj_141f50020*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141f50020 {
    const hkRefObj_141f50020* m_pntr;
    void operator=(const hkRefPtr_141f50020& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target_141f50020(hkRefPtr_141f50020* dst, const hkRefPtr_141f50020* src, int32_t num) {
    for (int32_t i = 0; i < num; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace f4m_141f50020

// @f4 0x141f500d0
// hkArrayBase<hkRefPtr<hkbModifier> >::copy   hkarray.inl:99
namespace f4m_141f500e0 {
// src: PC_PDB_2019 0x141f500e0

struct hkRefObj_141f500e0 {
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

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkRefObj_141f500e0*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141f500e0 {
    const hkRefObj_141f500e0* m_pntr;
    void operator=(const hkRefPtr_141f500e0& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target_141f500e0(hkRefPtr_141f500e0* dst, const hkRefPtr_141f500e0* src, int32_t num) {
    for (int32_t i = 0; i < num; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace f4m_141f500e0

// @f4 0x141f50290
// hkArrayBase<hkbBindable *>::copyFromArray   hkarray.inl:119
namespace f4m_141f502a0 {
// src: PC_PDB_2019 0x141f502a0

struct hkMemoryAllocator_141f502a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f502a0 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141f502a0* target_141f502a0(hkArrayBase_141f502a0* self, hkMemoryAllocator_141f502a0& alloc, const hkArrayBase_141f502a0& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141f502a0

// @f4 0x141f50350
// hkArrayBase<hkbCustomIdSelector *>::copyFromArray   hkarray.inl:119
namespace f4m_141f50360 {
// src: PC_PDB_2019 0x141f50360

struct hkMemoryAllocator_141f50360 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f50360 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141f50360* target_141f50360(hkArrayBase_141f50360* self, hkMemoryAllocator_141f50360& alloc, const hkArrayBase_141f50360& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141f50360
