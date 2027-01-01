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

// @f4 0x14179dbb0
// hkArrayBase<BuildWorkStruct>::popBack   hkarray.inl:266
namespace f4m_14179dbc0 {
// src: PC_PDB_2019 0x14179dbc0  void hkArrayBase<BuildWorkStruct>::hkArrayBase_popBack_2(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void hkArrayBase_popBack_2(int numToRemove);
};

void hkArrayBase::hkArrayBase_popBack_2(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_14179dbc0

// @f4 0x14179dbc0
// hkArrayBase<OptimizeStruct>::popBack   hkarray.inl:266
namespace f4m_14179dbd0 {
// src: PC_PDB_2019 0x14179dbd0  void hkArrayBase<UpdateWorkStruct>::hkArrayBase_popBack_3(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void hkArrayBase_popBack_3(int numToRemove);
};

void hkArrayBase::hkArrayBase_popBack_3(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_14179dbd0

// @f4 0x14179dbd0
// hkArrayBase<UpdateWorkStruct>::popBack   hkarray.inl:266
namespace f4m_14179dbe0 {
// src: PC_PDB_2019 0x14179dbe0  void hkArrayBase<UpdateWorkStruct>::hkArrayBase_popBack_4(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void hkArrayBase_popBack_4(int numToRemove);
};

void hkArrayBase::hkArrayBase_popBack_4(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_14179dbe0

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

// @f4 0x14179dcf0
// hkArray<UpdateWorkStruct,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_14179dd00 {
struct RecordArray_14179c500;

struct Object_14179dd00 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
};

struct EntryArray_14179dd00 {
    Object_14179dd00* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint32_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,RecordArray_14179c500*,uint32_t);

void hkArray_pushBack_3(EntryArray_14179dd00* array, const Object_14179dd00* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, (RecordArray_14179c500*)array, 0x18);

    Object_14179dd00* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk04 = entry->unk04;
        slot->unk08 = entry->unk08;
        slot->unk0c = entry->unk0c;
        slot->unk10 = entry->unk10;
        slot->unk14 = entry->unk14;
    }
    ++array->size;
}
}   // namespace f4m_14179dd00
