#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141cf7df0
// BSBezierCurve::GetTangentAtDistance   bsbeziercurve.cpp:251
namespace f4m_141cf7e00 {
struct Object2_141cf7e00
{
    float x;
    float y;
    float z;
    float time;
};

struct Object_141cf7e00
{
    uint8_t unk00[0x18];
    Object2_141cf7e00* points;
    uint8_t unk20[0x8];
    uint32_t count;
};

struct Delta_141cf7e00
{
    float x;
    float y;
    float z;
};

void BSBezierCurve_GetTangentAtDistance(Object_141cf7e00* object, float value, Delta_141cf7e00* out)
{
    uint32_t count = object->count;
    float limit = 0.0f;
    if (count != 0)
        limit = object->points[count - 1].time;

    if (value > limit)
        value = limit;
    else if (!(value >= 0.0f))
        value = 0.0f;

    uint32_t index = 1;
    if (count <= 1)
        return;

    Object2_141cf7e00* point = &object->points[1];
    while (index < count)
    {
        if (value > point->time)
        {
            ++index;
            ++point;
            continue;
        }
        Delta_141cf7e00 delta;
        delta.x = point->x - object->points[index - 1].x;
        delta.y = point->y - object->points[index - 1].y;
        delta.z = point->z - object->points[index - 1].z;
        *out = delta;
        return;
    }
}
}   // namespace f4m_141cf7e00

// @f4 0x141cf82e0
// BSTArray<NiPoint3,BSScrapArrayAllocator>::CopyTo<NiPoint3,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_141cf82f0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x141cf82f0
template <>
template <>
bool BSTArray<NiPoint3, BSScrapArrayAllocator>::CopyTo<NiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            { NiPoint3& rDest = arDestArray[uiIndex++]; rDest.x = rItem.x; rDest.y = rItem.y; rDest.z = rItem.z; }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(NiPoint3)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    { NiPoint3& rDest = arDestArray[uiIndex++]; rDest.x = rItem.x; rDest.y = rItem.y; rDest.z = rItem.z; }
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141cf82f0
