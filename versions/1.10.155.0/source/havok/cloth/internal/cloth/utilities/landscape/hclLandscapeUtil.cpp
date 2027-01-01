#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include <type_traits>
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141fb8160
// hclLandscapeUtil::computeContactPlanesBegin   hcllandscapeutil.cpp:545
namespace f4m_141fb8170 {
// src: PC_PDB_2019 0x141fb8170
struct hkAabb16
{
	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;
};

template <typename T>
class hkFixedArray
{
public:
	T* m_data;
	int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
};

class hclSimClothData
{
public:
	struct ParticleData;

	struct OverridableSimulationInfo
	{
		hkVector4f m_gravity;
		float m_globalDampingPerSecond;
		float m_collisionTolerance;
	};

	hkUint8 m_pad00[0x38];
	hkArray<ParticleData> m_particleDatas;
	hkUint8 m_pad48[0xf8 - 0x48];
	hkArray<unsigned int> m_landscapeCollisionParticleIndices;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;

	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
	hkUint8 m_pad38[0x90 - 0x38];
	hkAabb m_landscapeCollisionParticlesAabb;
};

int sortParticleAabbs(const hkAabb& particlesAabb, const hkAabb& collidablesAabb, const hkVector4f* __restrict positions, const hkVector4f* __restrict previousPositions,
	const hclSimClothData::ParticleData* particleDatas, const unsigned int* __restrict particleIndices, int numParticles, const hkSimdFloat32& tolerance, hkAabb16* __restrict aabbsOut);

class hclLandscapeUtil
{
public:
	static void computeContactPlanesBegin(const hclSimClothInstance* __restrict simClothInstance, const hkAabb& collidablesAabb, hkVector4f* __restrict contactPlanes, hkLocalBuffer<hkAabb16>& particleAabbs, int& numActiveParticles);
};

// Clears the contact planes and builds the sorted particle aabbs that overlap the landscape.
void hclLandscapeUtil::computeContactPlanesBegin(const hclSimClothInstance* __restrict simClothInstance, const hkAabb& collidablesAabb, hkVector4f* __restrict contactPlanes, hkLocalBuffer<hkAabb16>& particleAabbs, int& numActiveParticles)
{
	const int numParticles = simClothInstance->m_particlePositions.getSize();
	for (int i = 0; i < numParticles; i++)
	{
		contactPlanes[i].setZero();
	}

	if (collidablesAabb.isEmpty())
	{
		numActiveParticles = 0;
		return;
	}

	const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(simClothInstance->getSimulationInfo().m_collisionTolerance);
	const hclSimClothData* simClothData = simClothInstance->m_simClothData;
	const unsigned int* indices = simClothData->m_landscapeCollisionParticleIndices.begin();
	const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
	hkAabb16* aabbs = particleAabbs.m_data;
	const hkSimdFloat32 sortTolerance = hkSimdFloat32::convert(tolerance.m_real);
	hkAabb expandedAabb = collidablesAabb;
	expandedAabb.expandBy(tolerance);

	numActiveParticles = sortParticleAabbs(simClothInstance->m_landscapeCollisionParticlesAabb, expandedAabb,
		simClothInstance->m_particlePositions.begin(), simClothInstance->m_particlePositionsPrevious.begin(),
		particleDatas, indices, numParticles, sortTolerance, aabbs);
}
}   // namespace f4m_141fb8170

// @f4 0x141fb8280
// hclLandscapeUtil::computeContactPlanesAddTriangles   hcllandscapeutil.cpp:573
namespace f4m_141fb8290 {
// src: PC_PDB_2019, fixed buffer base and element storage
template <typename T>
class hkFixedArray
{
public:
    T* begin() { return m_data; }

protected:
    hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}
    T* m_data;
    int m_size;
};

// src: PC_PDB_2019, fixed buffer allocated from the thread stack
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    // Q14: The constructor and destructor use the exception specifications needed for this cleanup.
    explicit hkLocalBuffer(int size, const char* description = nullptr) throw()
        : hkFixedArray<T>(hkAllocateStack<T>(size, description), size)
    {}
    ~hkLocalBuffer() throw()
    {
        hkDeallocateStack(this->m_data, this->m_size);
    }
};

// src: PC_PDB_2019, simulation data and the collision tolerance used here.
// Opaque members preserve the layout of fields whose types remain unresolved.
class hclSimClothData
{
public:
    struct ParticleData;

    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
    };

    std::aligned_storage<0x38, 8>::type m_particleDataPrefix;
    hkArray<ParticleData> m_particleDatas;
    std::aligned_storage<0xb0, 8>::type m_particleDataSuffix;
    hkArray<unsigned int> m_landscapeCollisionParticleIndices;
    std::aligned_storage<0x18, 8>::type m_simulationInfoPrefix;
    OverridableSimulationInfo m_simulationInfo;
};

// src: PC_PDB_2019
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
};

// src: PC_PDB_2019
class hclCollisionTriangles
{
public:
    struct Triangle;
};

// src: PC_PDB_2019
// Q14: These calls use the exception specifications of the surrounding cleanup.
void sortTriangleAabbs(const hkAabb& particlesAabb,
                       const hclCollisionTriangles::Triangle* __restrict triangles,
                       int numTriangles, hkAabb16* __restrict aabbsOut) throw();
void collideParticlesAndTriangles(const hkVector4f* __restrict positions,
                                 const hkVector4f* __restrict previousPositions,
                                 int numParticles,
                                 hkAabb16* __restrict particleAabbs,
                                 const hclCollisionTriangles::Triangle* __restrict triangles,
                                 int numTriangles,
                                 const hkAabb16* __restrict triangleAabbs,
                                 const hkSimdFloat32& tolerance,
                                 hkVector4f* __restrict contactPlanes) throw();

class hclLandscapeUtil
{
public:
    static void computeContactPlanesAddTriangles(
        const hclSimClothInstance* __restrict simClothInstance,
        const hclCollisionTriangles::Triangle* __restrict triangles,
        int numTriangles,
        hkLocalBuffer<hkAabb16>& particleAabbs,
        int numActiveParticles,
        hkVector4f* __restrict contactPlanes);
};

// src: PC_PDB_2019 0x141fb8290
void hclLandscapeUtil::computeContactPlanesAddTriangles(
    const hclSimClothInstance* __restrict simClothInstance,
    const hclCollisionTriangles::Triangle* __restrict triangles,
    int numTriangles,
    hkLocalBuffer<hkAabb16>& particleAabbs,
    int numActiveParticles,
    hkVector4f* __restrict contactPlanes)
{
    if (numTriangles == 0)
    {
        return;
    }

    const hkAabb& particlesAabb = simClothInstance->m_landscapeCollisionParticlesAabb;
    // Q14: Bind the position arrays before allocating the triangle buffer.
    const hkArray<hkVector4f>& positions = simClothInstance->m_particlePositions;
    const hkArray<hkVector4f>& previousPositions = simClothInstance->m_particlePositionsPrevious;
    const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(
        simClothInstance->m_simClothData->m_simulationInfo.m_collisionTolerance);
    hkLocalBuffer<hkAabb16> triangleAabbs(numTriangles + 4);
    sortTriangleAabbs(particlesAabb, triangles, numTriangles, triangleAabbs.begin());
    const hkVector4f* __restrict positionData = positions.begin();
    const hkVector4f* __restrict previousPositionData = previousPositions.begin();
    hkAabb16* __restrict particleAabbData = particleAabbs.begin();
    collideParticlesAndTriangles(
        positionData, previousPositionData,
        numActiveParticles, particleAabbData, triangles, numTriangles,
        triangleAabbs.begin(), radius, contactPlanes);
}
}   // namespace f4m_141fb8290

// @f4 0x141fb83d0
// hclLandscapeUtil::computeContactPlanesAddConvex   hcllandscapeutil.cpp:592
namespace f4m_141fb83e0 {
// Collision of cloth particles against one convex; the resulting contact
// planes are appended. Real name: hclLandscapeUtil::computeContactPlanesAddConvex // src: PDB 1.10.155

struct LandscapeCollisionData
{
    char pad0[0x134];
    float m_landscapeRadius; // 0x134
};

struct OverridableSimulationInfo
{
    char pad0[0x14];
    float m_collisionTolerance; // 0x14
};

struct SimClothData
{
    LandscapeCollisionData m_landscapeCollisionData;
};

struct ParticlePositions
{
    void* m_data;
};

struct SimClothInstance
{
    char pad0[0x10];
    SimClothData* m_simClothData;                    // 0x10
    ParticlePositions m_particlePositions;            // 0x18
    char pad1[8];
    ParticlePositions m_particlePositionsPrevious;    // 0x28
};

struct ConvexShape
{
    char pad0[0x10];
    int m_type; // 0x10
};

struct Convex
{
    ConvexShape* m_convex; // 0x00
};

struct ParticleAabbs
{
    void* m_data; // 0x00
};

struct SimdFloat
{
    __m128 m_real;
};

extern "C"
{
    const OverridableSimulationInfo* hclSimClothInstance_getSimulationInfo(const SimClothInstance* instance); // getSimulationInfo
    void collideParticlesAndConvex(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_2(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_3(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_4(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_5(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_6(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
    void collideParticlesAndConvex_7(void* data, void* prev, int num, void* aabbs, const Convex* convex, const SimdFloat* radius, const SimdFloat* tolerance, void* planes);
}

void hclLandscapeUtil_computeContactPlanesAddConvex(const SimClothInstance* instance, const Convex* convex, const ParticleAabbs* particleAabbs, int numActiveParticles, void* contactPlanes)
{
    if (convex == nullptr)
        return;

    SimdFloat radius;
    radius.m_real = _mm_set1_ps(instance->m_simClothData->m_landscapeCollisionData.m_landscapeRadius);

    const OverridableSimulationInfo* info = hclSimClothInstance_getSimulationInfo(instance);

    void* positions = instance->m_particlePositions.m_data;
    void* previousPositions = instance->m_particlePositionsPrevious.m_data;

    SimdFloat tolerance;
    tolerance.m_real = _mm_set1_ps(info->m_collisionTolerance);

    const ConvexShape* shape = convex->m_convex;

    switch (shape->m_type)
    {
    case 0: // hclSphereShape
        collideParticlesAndConvex(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 2: // hclCapsuleShape
        collideParticlesAndConvex_2(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 3: // hclTaperedCapsuleShape
        collideParticlesAndConvex_3(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 5: // hclConvexHeightFieldShape
        collideParticlesAndConvex_4(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 9: // hclConvexGeometryShape
        collideParticlesAndConvex_5(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 11: // hclConvexPlanesShape
        collideParticlesAndConvex_6(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    case 1: // hclPlaneShape
        collideParticlesAndConvex_7(positions, previousPositions, numActiveParticles, particleAabbs->m_data, convex, &radius, &tolerance, contactPlanes);
        break;
    default:
        break;
    }
}
}   // namespace f4m_141fb83e0

// @f4 0x141fb8610
// hclLandscapeUtil::computeContactPlanesEnd   hcllandscapeutil.cpp:662
namespace f4m_141fb8620 {
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

static inline void Help_1(__int64& v1012, __int64& v1008, __int64& a1)
{
    v1012 = (__int64)(v1008 - (__int64)(a1));
}

void hclLandscapeUtil_computeContactPlanesEnd(__int64 a0, __int64 a1)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    __m128 t5001;
    __m128 v1010;
    __m128 v1011;
    __int64 v1012;
    __m128 v1013;
    __m128 v1014;
    __m128 v1015;
    __m128 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    __m128 v1025;
    __m128 v1026;
    __m128 v1027;
    __m128 v1028;
    __m128 v1029;
    __m128 v1030;
    __m128 v1031;
    __m128 v1032;
    __m128 v1033;
    __m128 v1034;
    __m128 v1035;
    __m128 v1036;
    __m128 v1037;
    __m128 v1038;
    __m128 v1039;
    __m128 v1040;
    __m128 v1041;
    __m128 v1042;
    __m128 v1043;
    __m128 v1044;
    __m128 v1045;
    __m128 v1046;
    __m128 v1047;
    __m128 v1048;
    __m128 v1049;
    __m128 v1050;
    __m128 v1051;
    __m128 v1052;
    __m128 v1053;
    __m128 v1054;
    __m128 v1055;
    __m128 v1056;
    __m128 v1057;
    __m128 v1058;
    __m128 v1059;
    __m128 v1060;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1007 = (__int64)(*(int*)((char*)((__int64)(a0)) + 32));
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
    v1009 = (float)(*(float*)((char*)(v1006) + 308));
    t5001 = _mm_set1_ps(v1009);
    v1010 = (__m128)(t5001);
    if (v1007 > (__int64)0) {
        v1011 = _mm_setzero_ps();
        {
            __int64& v1012_in1 = v1012;
            __int64& v1008_in1 = v1008;
            __int64& a1_in1 = a1;
            v1012_in1 = (__int64)(v1008_in1 - (__int64)(a1_in1));
        }
        v1013 = hkMath_hkSse_floatHalf;
        v1014 = hkMath_hkSse_floatThree;
        do {
            v1015 = (__m128)(*(__m128*)((char*)((__int64)(a1))));
            v1016 = (__m128)(v1011);
            v1017 = (__m128)(v1015);
            v1018 = _mm_mul_ps(v1015, v1017);
            v1019 = (__m128)(v1018);
            v1020 = (__m128)(v1018);
            v1021 = _mm_shuffle_ps(v1020, v1018, (int)0);
            v1022 = _mm_shuffle_ps(v1019, v1018, (int)85);
            v1023 = _mm_shuffle_ps(v1018, v1018, (int)170);
            v1024 = _mm_add_ps(v1022, v1021);
            v1025 = _mm_add_ps(v1024, v1023);
            v1026 = (__m128)(v1014);
            v1027 = _mm_sub_ps(v1016, v1025);
            v1028 = _mm_rsqrt_ps(v1025);
            v1029 = (__m128)(v1025);
            v1030 = _mm_cmple_ps(v1029, v1011);
            v1031 = _mm_cmplt_ps(v1027, v1011);
            v1032 = (__m128)(v1028);
            v1033 = _mm_mul_ps(v1032, v1025);
            v1034 = _mm_mul_ps(v1033, v1028);
            v1035 = _mm_mul_ps(v1028, v1013);
            v1006 = _mm_movemask_ps(v1031);
            v1036 = _mm_sub_ps(v1026, v1034);
            v1037 = (__m128)(v1031);
            v1038 = _mm_mul_ps(v1036, v1035);
            v1039 = _mm_andnot_ps(v1037, v1015);
            v1040 = _mm_andnot_ps(v1030, v1038);
            v1041 = _mm_mul_ps(v1040, v1015);
            v1042 = _mm_and_ps(v1041, v1031);
            v1043 = _mm_or_ps(v1042, v1039);
            if ((unsigned int)(v1006) != (unsigned int)0) {
                v1044 = (__m128)(*(__m128*)((char*)(v1012) + (__int64)(a1)));
                v1045 = _mm_mul_ps(v1044, v1043);
                v1046 = (__m128)(v1045);
                v1047 = _mm_unpackhi_ps(v1046, v1043);
                v1048 = _mm_shuffle_ps(v1045, v1047, (int)196);
                v1049 = (__m128)(v1048);
                v1050 = _mm_shuffle_ps(v1049, v1048, (int)78);
                v1051 = _mm_add_ps(v1050, v1048);
                v1052 = (__m128)(v1051);
                v1053 = _mm_shuffle_ps(v1052, v1051, (int)177);
                v1054 = _mm_add_ps(v1053, v1051);
                v1055 = (__m128)(v1011);
                v1056 = _mm_add_ps(v1054, v1010);
                v1057 = _mm_sub_ps(v1055, v1056);
                v1058 = (__m128)(v1043);
                v1059 = _mm_unpackhi_ps(v1058, v1057);
                v1060 = _mm_shuffle_ps(v1043, v1059, (int)196);
                *(__m128*)((char*)((__int64)(a1))) = (__m128)(v1060);
            }
            a1 = (__int64)((__int64)(a1) + (__int64)16);
            v1007 = (__int64)(v1007 - (__int64)1);
        } while (v1007 != (__int64)0);
        (__int64)(v1006);
    }
}
}   // namespace f4m_141fb8620

// @f4 0x141fb8750
// hclLandscapeUtil::releaseStuckParticles   hcllandscapeutil.cpp:337
namespace f4m_141fb8760 {
extern "C" const hkVector4f zeroVector_f;

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
};

class hclConstraintSet : public hkReferencedObject
{
public:
	const char* m_name;
	hkUint32 m_constraintId;
};

class hclStandardLinkConstraintSet : public hclConstraintSet
{
public:
	struct Link
	{
		hkUint16 m_particleA;
		hkUint16 m_particleB;
		hkReal m_restLength;
		hkReal m_stiffness;
	};

	hkArray<Link, hkContainerHeapAllocator> m_links;
};

class hclLandscapeUtil
{
public:
	static void releaseStuckParticles(
		const hclSimClothInstance* __restrict simClothInstance,
		const hclStandardLinkConstraintSet* constraintSet,
		const hkSimdFloat32& stretchFactorSquared,
		hkVector4f* __restrict contactPlanes);
};

// src: PC_PDB_2019 0x141fb8760
void hclLandscapeUtil::releaseStuckParticles(
	const hclSimClothInstance* __restrict simClothInstance,
	const hclStandardLinkConstraintSet* constraintSet,
	const hkSimdFloat32& stretchFactorSquared,
	hkVector4f* __restrict contactPlanes)
{
	int numLinks = constraintSet->m_links.getSize();
	const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
	const hclStandardLinkConstraintSet::Link* link = constraintSet->m_links.begin();

	for (int i = 0; i < numLinks; ++i)
	{
		const hkUint16 indexB = link->m_particleB;
		const hkUint16 indexA = link->m_particleA;
		hkVector4f delta;
		delta.setSub(positions[indexB], positions[indexA]);
		const hkReal restLength = link->m_restLength;
		++link;

		const hkSimdFloat32 distSq = delta.lengthSquared<3>();
		const hkSimdFloat32 restSq = hkSimdFloat32::convert(_mm_set1_ps(restLength * restLength));
		const hkSimdFloat32 limit = restSq * stretchFactorSquared;
		const hkVector4fComparison mask = limit.less(distSq);
		const hkVector4f zeroVector = zeroVector_f;

		contactPlanes[indexA].setSelect(mask, zeroVector, contactPlanes[indexA]);
		contactPlanes[indexB].setSelect(mask, zeroVector, contactPlanes[indexB]);
	}
}
}   // namespace f4m_141fb8760

// @f4 0x141fbd210
// hkLocalBuffer<unsigned short>::hkLocalBuffer<unsigned short>   hklocalbuffer.h:69
namespace f4m_141fbd220 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread scrap heap: the size threshold, the bump pointer and the end of
// the current block.  src: reasoned name (ScrapHeap)
struct ScrapHeap
{
    uint8_t m_auGap00[0x10];  // 0x00
    int32_t m_iThreshold;     // 0x10
    uint8_t m_auGap14[4];     // 0x14
    char* m_pBump;            // 0x18
    char* m_pEnd;             // 0x20
};

// The 16-bit run handed back to the caller.  src: reasoned name
struct ScrapHeapRun
{
    uint16_t* m_pData;    // 0x00
    uint32_t m_uiCount;   // 0x08
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(ScrapHeap* heap, int32_t size);

// Allocates a run of 16-bit values from the thread's scrap heap, rounded up to
// 128-byte units; asks the heap to grow when the run is too large or does not
// fit.  src: reasoned name
ScrapHeapRun* ScrapHeap_AllocateRun(ScrapHeapRun* pRun, uint32_t uiCount)
{
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);

    int32_t iSize = (int32_t)(uiCount * sizeof(uint16_t) + 0x7F) & ~0x7F;

    char* pOld = heap->m_pBump;
    char* pNew = pOld + iSize;
    uint16_t* pData;
    if (iSize > heap->m_iThreshold || pNew > heap->m_pEnd)
        pData = (uint16_t*)hkLifoAllocator_allocateFromNewSlab(heap, iSize);
    else
    {
        heap->m_pBump = pNew;
        pData = (uint16_t*)pOld;
    }

    pRun->m_pData = pData;
    pRun->m_uiCount = uiCount;
    return pRun;
}
}   // namespace f4m_141fbd220

// @f4 0x141fbd290
// IteratorAB::IteratorAB   hcllandscapeutil.cpp:186
namespace f4m_141fbd2a0 {
// src: PC_PDB_2019 0x141fbd2a0
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

// src: PC_PDB_2019 0x141fbd2a0
struct IteratorAB
{
    IteratorAB(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB);

    unsigned int m_aIsBigger;
    const hkAabb16* m_currentPtr;
    const hkAabb16* m_potentialPtr;
    const hkAabb16* m_pa;
    const hkAabb16* m_pb;
    int m_numA;
    int m_numB;
};

// src: PC_PDB_2019 0x141fbd2a0
IteratorAB::IteratorAB(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB)
{
    m_pa = pa;
    m_pb = pb;
    m_numA = numA;
    m_numB = numB;

    m_aIsBigger = pa->m_min[0] > pb->m_min[0];
    const hkAabb16* current = pa;
    if (m_aIsBigger)
    {
        current = pb;
    }
    m_currentPtr = current;
    const hkAabb16* potential = m_aIsBigger ? pa : pb;
    m_potentialPtr = potential;
    unsigned int aIsBigger = m_aIsBigger;

    do
    {
        const int maxX = current->m_max[0];
        if (potential->m_min[0] < maxX)
        {
            unsigned int currentMinYZ;
            unsigned int currentMaxYZ;
            memcpy(&currentMinYZ, &current->m_min[1], sizeof(currentMinYZ));
            memcpy(&currentMaxYZ, &current->m_max[1], sizeof(currentMaxYZ));
            do
            {
                unsigned int potentialMinYZ;
                unsigned int potentialMaxYZ;
                memcpy(&potentialMinYZ, &potential->m_min[1], sizeof(potentialMinYZ));
                memcpy(&potentialMaxYZ, &potential->m_max[1], sizeof(potentialMaxYZ));
                if (((currentMaxYZ - potentialMinYZ) | (potentialMaxYZ - currentMinYZ)) & 0x80008000u)
                {
                    ++potential;
                }
                else
                {
                    m_potentialPtr = potential;
                    m_currentPtr = current;
                    m_aIsBigger = aIsBigger;
                    return;
                }
            } while (potential->m_min[0] < maxX);
        }

        ++(aIsBigger ? m_pb : m_pa);
        --(aIsBigger ? m_numB : m_numA);
        aIsBigger = m_pa->m_min[0] > m_pb->m_min[0];
        current = aIsBigger ? m_pb : m_pa;
        potential = aIsBigger ? m_pa : m_pb;
    } while (m_numA > 0 && m_numB > 0);
}
}   // namespace f4m_141fbd2a0

// @f4 0x141fbd490
// hkLocalBuffer<unsigned short>::~hkLocalBuffer<unsigned short>   hklocalbuffer.h:76
namespace f4m_141fbd4a0 {
// Kernel32 thread-local slot lookup (the SDK headers are not part of this build).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok stack (LIFO) allocator, the first member of the per-thread memory router.
struct hkLifoAllocator
{
    void* vtable;
    uint64_t unk08;
    int m_slabSize;            // 0x10
    char* m_cur;               // 0x18
    char* m_end;               // 0x20
    void* m_firstNonLifoEnd;   // 0x28

    // Frees a block: pops it when it is the top of the current slab, otherwise takes the slow path.
    void blockFree(void* p, int numBytesIn);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* p, int numBytes);

inline void hkLifoAllocator::blockFree(void* p, int numBytesIn)
{
    int numBytes = (numBytesIn + 15) & ~15;
    if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
        m_cur = static_cast<char*>(p);
    else
        hkLifoAllocator_slowBlockFree(this, p, numBytes);
}

// Local array of 16-bit values whose buffer came from the thread's stack allocator.
struct LocalUInt16Array
{
    uint16_t* m_data;
    int m_size;  // 0x08

    void hkLocalBuffer_dtor();
};

// Returns the buffer (rounded up to 128 bytes) to the thread's stack allocator.
void LocalUInt16Array::hkLocalBuffer_dtor()
{
    int numBytes = (m_size * (int)sizeof(uint16_t) + 127) & ~127;
    uint16_t* data = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(data, numBytes);
}
}   // namespace f4m_141fbd4a0

// @f4 0x141fbd6b0
// IteratorAB::next   hcllandscapeutil.cpp:223
namespace f4m_141fbd6c0 {
__int64 IteratorAB_next(__int64 a0)
{
    unsigned int v1004;
    __int64 v1003;
    
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned int v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned int v1014;
    unsigned int v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    unsigned int v1021;
    unsigned int t2;
    *(__int64*)((char*)((__int64)(a0)) + 16) += (__int64)16;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1004 = (unsigned int)(*(int*)((char*)((__int64)(a0))));
    __int64 v1005;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1006 = (__int64)((__int64)(a0));
    do {
        v1007 = (unsigned int)(*(unsigned short*)((char*)(v1003) + 8));
        v1008 = (unsigned int)(*(unsigned short*)((char*)(v1005)));
        if ((int)(v1008) < (int)(v1007)) {
            v1009 = (unsigned int)(*(int*)((char*)(v1003) + 2));
            v1010 = (unsigned int)(*(int*)((char*)(v1003) + 10));
            do {
                v1011 = (unsigned int)(*(int*)((char*)(v1005) + 10));
                v1012 = (unsigned int)(v1010);
                v1013 = (unsigned int)(v1012 - (unsigned int)*(int*)((char*)(v1005) + 2));
                v1014 = (unsigned int)(v1011 - v1009);
                v1015 = (unsigned int)(v1013 | v1014);
                t2 = (unsigned int)(v1015 & (unsigned int)(-2147450880));
                if (t2 == (unsigned int)0) goto L141fbd783;
                v1005 = (__int64)(v1005 + (__int64)16);
                v1016 = (unsigned int)(*(unsigned short*)((char*)(v1005) + 0));
            } while ((int)(v1016) < (int)(v1007));
        }
        v1017 = (__int64)(v1006 + (__int64)32);
        if (v1004 == (unsigned int)0) {
            v1017 = (__int64)(v1006 + (__int64)24);
        }
        *(__int64*)((char*)(v1017)) += (__int64)16;
        v1018 = (__int64)(v1006 + (__int64)44);
        if (v1004 == (unsigned int)0) {
            v1018 = (__int64)(v1006 + (__int64)40);
        }
        *(int*)((char*)(v1018)) -= (int)1;
        v1019 = (__int64)(*(__int64*)((char*)(v1006) + 32));
        v1005 = (__int64)(*(__int64*)((char*)(v1006) + 24));
        v1020 = (unsigned int)(*(unsigned short*)((char*)(v1019)));
        v1021 = (unsigned int)((unsigned int)0);
        v1004 = (unsigned char)((unsigned short)*(unsigned short*)((char*)(v1005)) > (unsigned short)(v1020));
        if (v1004 != (unsigned int)0) {
            v1003 = (__int64)(v1019);
        } else {
            v1003 = (__int64)(v1005);
            v1005 = (__int64)(v1019);
        }
        if ((int)*(int*)((char*)(v1006) + 40) <= (int)0) goto L141fbd78e;
    } while ((int)*(int*)((char*)(v1006) + 44) > (int)0);
    return (__int64)(v1005);
    L141fbd783:;
    *(__int64*)((char*)(v1006) + 16) = (__int64)(v1005);
    *(__int64*)((char*)(v1006) + 8) = (__int64)(v1003);
    *(int*)((char*)(v1006)) = (int)(v1004);
    L141fbd78e:;
    return (__int64)(v1005);
}
}   // namespace f4m_141fbd6c0

// @f4 0x141fbde20
// hclAabb16Sorter::setAabb16   hcllandscapeutil.cpp:96
namespace f4m_141fbde30 {
struct hkAabb16 {
	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;
};

class hclAabb16Sorter {
public:
	void setAabb16(const hkAabb& aabb_item, unsigned short key, hkAabb16& aabb16);

	hkAabb m_clothAabb;
	int m_majorAxis;
	int m_pad24;
	int m_pad28;
	int m_pad2c;
	hkVector4f m_factor;
};

// src: PC_PDB_2019 0x141fbde30
void hclAabb16Sorter::setAabb16(const hkAabb& aabb_item, unsigned short key, hkAabb16& aabb16)
{
	const int axis0 = m_majorAxis;
	const int axis1 = (m_majorAxis + 1) % 3;
	const int axis2 = (m_majorAxis + 2) % 3;
	{
		hkVector4f v;
		v.setMax(aabb_item.m_min, m_clothAabb.m_min);
		v.setMin(v, m_clothAabb.m_max);
		v.setSub(v, m_clothAabb.m_min);
		v.setMul(v, m_factor);
		aabb16.m_min[axis0] = hkUint16(hkUint32(v.getComponent<0>().getReal()));
		aabb16.m_min[axis1] = hkUint16(hkUint32(v.getComponent<1>().getReal()));
		aabb16.m_min[axis2] = hkUint16(hkUint32(v.getComponent<2>().getReal()));
	}
	{
		hkVector4f v;
		v.setMax(aabb_item.m_max, m_clothAabb.m_min);
		v.setMin(v, m_clothAabb.m_max);
		v.setSub(v, m_clothAabb.m_min);
		v.setMul(v, m_factor);
		aabb16.m_max[axis0] = hkUint16(hkUint32(v.getComponent<0>().getReal()) + 1);
		aabb16.m_max[axis1] = hkUint16(hkUint32(v.getComponent<1>().getReal()) + 1);
		aabb16.m_max[axis2] = hkUint16(hkUint32(v.getComponent<2>().getReal()) + 1);
	}
	aabb16.m_key = key;
}
}   // namespace f4m_141fbde30

// @f4 0x141fbdfd0
// setupCacheInternal   hcllandscapeutil.cpp:417
namespace f4m_141fbdfe0 {
extern const __m128 hkMath_hkSse_floatThree;   // 3.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane

struct Triangle_141fbdfe0
{
    __m128 vertices[3];
};

// Edge directions, normal, their lengths and the in-plane edge perpendiculars of a triangle.
struct TriangleFrame_141fbdfe0
{
    __m128 edges[3];        // 0x00: b-a, c-a, c-b (normalized at the end)
    __m128 normal;          // 0x30
    __m128 lengths;         // 0x40: |b-a|, |c-a|, |c-b|, |normal|
    __m128 perpendiculars[3];   // 0x50
};

static inline __m128 Cross_141fbdfe0(__m128 a, __m128 b)
{
    const __m128 cross0 = _mm_mul_ps(a, _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1)));
    const __m128 cross1 = _mm_mul_ps(b, _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)));
    const __m128 difference = _mm_sub_ps(cross0, cross1);
    return _mm_shuffle_ps(difference, difference, _MM_SHUFFLE(3, 0, 2, 1));
}

static inline __m128 Dot3x4_141fbdfe0(__m128 a, __m128 b, __m128 c, __m128 d)
{
    __m128 m0 = _mm_mul_ps(a, a);
    __m128 m1 = _mm_mul_ps(b, b);
    __m128 m2 = _mm_mul_ps(c, c);
    __m128 m3 = _mm_mul_ps(d, d);
    _MM_TRANSPOSE4_PS(m0, m1, m2, m3);
    return _mm_add_ps(_mm_add_ps(m0, m1), m2);
}

static inline __m128 InvSqrt_141fbdfe0(__m128 r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree));
}

void setupCacheInternal_f(const Triangle_141fbdfe0* triangle, TriangleFrame_141fbdfe0* frame)
{
    const __m128 e0 = _mm_sub_ps(triangle->vertices[1], triangle->vertices[0]);
    const __m128 e2 = _mm_sub_ps(triangle->vertices[2], triangle->vertices[1]);
    const __m128 e1 = _mm_sub_ps(triangle->vertices[2], triangle->vertices[0]);
    frame->edges[0] = e0;
    frame->edges[1] = e1;
    frame->edges[2] = e2;
    const __m128 normal = Cross_141fbdfe0(e0, e2);
    frame->normal = normal;

    const __m128 lengthsSquared = Dot3x4_141fbdfe0(e0, e1, e2, normal);
    const __m128 inverse = InvSqrt_141fbdfe0(lengthsSquared);
    frame->lengths = _mm_mul_ps(inverse, lengthsSquared);

    const __m128 n0 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(0, 0, 0, 0)), e0);
    const __m128 n1 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(1, 1, 1, 1)), e1);
    const __m128 n2 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(2, 2, 2, 2)), e2);
    const __m128 nn = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(3, 3, 3, 3)), normal);
    frame->edges[0] = n0;
    frame->edges[1] = n1;
    frame->edges[2] = n2;
    frame->normal = nn;

    frame->perpendiculars[0] = Cross_141fbdfe0(n0, nn);
    frame->perpendiculars[1] = Cross_141fbdfe0(nn, n1);
    frame->perpendiculars[2] = Cross_141fbdfe0(n2, nn);
}
}   // namespace f4m_141fbdfe0

// @f4 0x141fbe160
// hclAabb16Sorter::sort   hcllandscapeutil.cpp:124
namespace f4m_141fbe170 {
// src: PC_PDB_2019 0x141fbe170
class hclAabb16Sorter
{
public:
    static void sort(int numEntries, hkAabb16* __restrict aabbs);
};

// src: PC_PDB_2019 0x141fbe170
void hclAabb16Sorter::sort(int numEntries, hkAabb16* __restrict aabbs)
{
    const int bucketShift = 7;
    const int numBuckets = 256;

    hkMath::prefetch128(aabbs);
    hkMath::prefetch128(aabbs + 8);
    hkMath::prefetch128(aabbs + 16);
    hkMath::prefetch128(aabbs + 24);

    hkUint16* bucketOffsets = hkAllocateStack<hkUint16>(numBuckets + 1);
    hkString::memSet(bucketOffsets, 0, (numBuckets + 1) * sizeof(*bucketOffsets));

    // Q14: Keep separate views for the shifted histogram and the bucket offsets.
    hkUint16* bucketCounts = bucketOffsets + 1;

    // Count entries by the upper bits of their minimum coordinate.
    for (int index = 0; index < numEntries; ++index) {
        ++bucketCounts[aabbs[index].m_min[0] >> bucketShift];
    }
    for (int bucket = 1; bucket < numBuckets; ++bucket) {
        bucketOffsets[bucket] += bucketOffsets[bucket - 1];
    }

    hkUint16* sourceIndices = hkAllocateStack<hkUint16>(numEntries);
    for (hkUint16 index = 0; index < numEntries; ++index) {
        const hkLong bucket = static_cast<hkUlong>(aabbs[index].m_min[0]) >> bucketShift;
        const hkUint16 destination = bucketOffsets[bucket];
        aabbs[index].m_key1 = destination;
        ++bucketCounts[bucket - 1];
        sourceIndices[destination] = index;
    }

    // Apply the permutation in place and track each entry's current index.
    hkIntVector* packedEntries = reinterpret_cast<hkIntVector*>(aabbs);
    for (hkUint16 index = 0; index < numEntries;) {
        const hkUint16 entryIndex = index;
        const hkUint16 sourceIndex = sourceIndices[entryIndex];
        hkAabb16& sourceEntry = aabbs[sourceIndex];
        hkAabb16& entry = aabbs[entryIndex];
        hkMath::swapAligned(packedEntries[entryIndex], packedEntries[sourceIndex]);

        sourceIndices[entry.m_key1] = index;
        const hkUint16 sourceDestination = sourceEntry.m_key1;
        ++index;
        sourceIndices[sourceDestination] = sourceIndex;
    }

    hkDeallocateStack(sourceIndices, numEntries);
    hkDeallocateStack(bucketOffsets, numBuckets + 1);
}
}   // namespace f4m_141fbe170

// @f4 0x142b14e60
// `dynamic initializer for 'maxLength''   hcllandscapeutil.cpp:48
namespace f4m_142b14e70 {
extern __m128 DAT_142eab0e0;
extern __m128 maxLength_f;

// src: REASONED; Copies the static scalar value.
void init_maxLength() {
    maxLength_f = DAT_142eab0e0;
}
}   // namespace f4m_142b14e70
