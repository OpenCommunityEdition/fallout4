#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"

// @f4 0x14027ba50
// NVFlex::NiPoint3Min   utility.cpp:1788
namespace f4m_14027ba60 {
// src: PC_PDB_2019 0x14027ba60
namespace NVFlex {

NiPoint3 NiPoint3Min(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 out;
    out.x = a.x < b.x ? a.x : b.x;
    out.y = a.y < b.y ? a.y : b.y;
    out.z = a.z < b.z ? a.z : b.z;
    return out;
}

} // namespace NVFlex
}   // namespace f4m_14027ba60

// @f4 0x14027bc70
// NVFlex::RandomQRotation   utility.cpp:1823
namespace f4m_14027bc80 {
// src: PC_PDB_2019 0x14027bc80

namespace BSRandom {
float Float0To1();
float FloatTwoPi();
}

namespace NVFlex {

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
};

Quaternion RandomQRotation() {
    float a = BSRandom::Float0To1();
    float s0 = sqrtf(a);
    float s1 = sqrtf(1.0f - a);
    float t0 = BSRandom::FloatTwoPi();
    float t1 = BSRandom::FloatTwoPi();
    Quaternion q;
    q.w = cosf(t1) * s0;
    q.x = sinf(t0) * s1;
    q.y = cosf(t0) * s1;
    q.z = sinf(t1) * s0;
    return q;
}

}
}   // namespace f4m_14027bc80

// @f4 0x14027d1d0
// ArrayPartitionRecursive<NiPoint3,NVFlex::ArrayQuickSortFunctorNiPoint3,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_14027d1e0 {
// src: PC_PDB_2019 0x14027d1e0

class NiPoint3 {
public:
	float x;
	float y;
	float z;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

namespace NVFlex {
	struct ArrayQuickSortFunctorNiPoint3 {
		bool operator()(const NiPoint3& arLeft, const NiPoint3& arRight) const
		{
			float fLeft = arLeft.x;
			float fRight;
			if (fLeft == arRight.x) {
				fLeft = arLeft.y;
				fRight = arRight.y;
			} else {
				fRight = arRight.x;
			}
			return fLeft > fRight;
		}
	};
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<NiPoint3, NVFlex::ArrayQuickSortFunctorNiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator>&, const NVFlex::ArrayQuickSortFunctorNiPoint3&, unsigned int, unsigned int);
}   // namespace f4m_14027d1e0

// @f4 0x14027d650
// BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,   bstscattertable.h:342
namespace f4m_14027d660 {
struct Point3
{
    float x;
    float y;
    float z;

    bool Equals(const Point3& other) const
    {
        return other.x == x && y == other.y && z == other.z;
    }
};

struct PointEntry
{
    Point3 point;
    PointEntry* next;
};

struct PointSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    PointEntry* chainEnd;

    bool BSTScatterTableKernel_GetAt(PointEntry* buckets, uint32_t hash, const Point3& point) const;
};

bool PointSet::BSTScatterTableKernel_GetAt(PointEntry* buckets, uint32_t hash, const Point3& point) const
{
    PointEntry* found = 0;
    if (buckets)
    {
        PointEntry* entry = buckets + ((capacity - 1) & hash);
        if (entry && entry->next)
        {
            for (;;)
            {
                if (entry->point.Equals(point))
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry || entry == chainEnd)
                    break;
            }
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14027d660

// @f4 0x14027f3f0
// NiQuaternion::Normalize   niquaternion.inl:231
namespace f4m_14027f400 {
struct Quat_14027f400
{
    float x, y, z, w;
};

void NiQuaternion_Normalize(Quat_14027f400* q)
{
    float len = sqrtf(q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w);
    float inv = 1.0f / len;
    q->x = q->x * inv;
    q->y = q->y * inv;
    q->z = q->z * inv;
    q->w = q->w * inv;
}
}   // namespace f4m_14027f400
