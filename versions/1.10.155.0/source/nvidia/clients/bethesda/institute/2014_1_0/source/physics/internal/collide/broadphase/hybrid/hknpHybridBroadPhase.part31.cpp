#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14179db90
// hknpBroadPhase::optimize   hknpbroadphase.h:95
namespace f4m_14179dba0 {
class hknpBody;

class hknpBroadPhase
{
public:
    virtual void optimize(hknpBody* bodyBuffer);
};

// src: PC_PDB_2019 0x14179dba0
void hknpBroadPhase::optimize(hknpBody* bodyBuffer)
{
}
}   // namespace f4m_14179dba0

// @f4 0x14179dba0
// hkArrayBase<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *>::popBack   hkarray.inl:266
namespace f4m_14179dbb0 {
// src: PC_PDB_2019 0x14179dbb0  void hkArrayBase<OptimizeStruct>::hkArrayBase_popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void hkArrayBase_popBack(int numToRemove);
};

void hkArrayBase::hkArrayBase_popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_14179dbb0

// @f4 0x14179dc30
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14179dc40 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_14179dc40
