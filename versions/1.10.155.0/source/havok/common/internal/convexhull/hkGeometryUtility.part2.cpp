#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14169ecc0
// hkGeometryUtility::createMinBoundingSphere   hkgeometryutility.cpp:1367
namespace f4m_14169ecd0 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkSphere {
  public:
    hkVector4f m_pos;
};

extern const hkSimdFloat32 epsilon_f;

namespace {
class MinBoundingSphereFinder {
  public:
    class SimplexBoundingSphere {
      public:
        hkVector4f sphere, orientation;
        hkSimdFloat32 toleranceRadiusSquared;
        hkInplaceArray<hkVector4f, 4> simplex;
        hkInplaceArray<hkVector4f, 2> pending;

        SimplexBoundingSphere() : toleranceRadiusSquared(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>()) {
            sphere.set(0.0f, 0.0f, 0.0f, -1.0f);
        }
        ~SimplexBoundingSphere();
    };

    hkVector4f *vertices;
    int numVertices;
    int depth;
    SimplexBoundingSphere work[5];

    __forceinline MinBoundingSphereFinder(hkVector4f *points, int count)
        : vertices(points), numVertices(count), depth(0) {}
    hkSphere Find();
};
}

class hkGeometryUtility {
  public:
    static hkSphere createMinBoundingSphere(const hkStridedVertices &stridedVertsIn);
};

// src: PC_PDB_2019 0x14169ecd0
hkSphere hkGeometryUtility::createMinBoundingSphere(const hkStridedVertices &stridedVertsIn) {
    hkVector4f minimum = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f maximum;
    maximum.setNeg<4>(minimum);
    hkVector4f *points =
        hkAlignedAllocate<hkVector4f>(16, stridedVertsIn.m_numVertices, HK_MEMORY_CLASS_GEOMETRY);
    const int stride = stridedVertsIn.m_striding / static_cast<int>(sizeof(float));
    for (int i = 0; i < stridedVertsIn.m_numVertices; ++i) {
        hkVector4f point;
        point.load<3>(&stridedVertsIn.m_vertices[i * stride]);
        minimum.setMin(minimum, point);
        maximum.setMax(maximum, point);
        points[i] = point;
    }

    hkVector4f center, extent;
    center.setAdd(maximum, minimum);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    extent.setSub(maximum, minimum);
    hkSimdFloat32 scale;
    scale.setMax(extent.horizontalMax<3>(), epsilon_f);
    const hkSimdFloat32 invScale = scale.reciprocal();
    for (int i = 0; i < stridedVertsIn.m_numVertices; ++i) {
        points[i].sub(center);
        points[i].mul(invScale);
    }

    MinBoundingSphereFinder finder(points, stridedVertsIn.m_numVertices);
    hkSphere result = finder.Find();
    result.m_pos.mul(scale);
    center.setW(hkVector4f::getConstant<HK_QUADREAL_0>());
    result.m_pos.add(center);
    hkAlignedDeallocate(points);
    return result;
}
}   // namespace f4m_14169ecd0

// @f4 0x1416a2130
// hkLocalArray<hkVector4f>::~hkLocalArray<hkVector4f>   hklocalarray.h:54
namespace f4m_1416a2140 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1416a2140
extern unsigned int hkMemoryRouter_s_memoryRouter;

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

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_1416a2140
{
	char m_pad[16];
};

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

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem_1416a2140>;
}   // namespace f4m_1416a2140
