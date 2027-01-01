#include "f4_common.h"
#include "MemoryManager.h"
#include <stdexcept>
#include <stdlib.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <stdio.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <DirectXMath.h>

// @f4 0x1402745d0
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirectionH   hkmxvectorfutil.inl:1154
namespace f4m_1402745e0 {
// src: reasoned (Shared/NVFlex/utility.cpp): out = A * B for a 3-column matrix A (three SSE columns) and four SSE
// columns of B, each output column the combination of A's columns by B's x, y and z.

void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH(const __m128* a, const __m128* b, __m128* out)
{
    const __m128 a0 = a[0], a1 = a[1], a2 = a[2];
    const __m128 b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3];
    out[0] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xaa), a2));
    out[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xaa), a2));
    out[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xaa), a2));
    out[3] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b3, b3, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b3, b3, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b3, b3, 0xaa), a2));
}
}   // namespace f4m_1402745e0

// @f4 0x1402746d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402746e0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402746e0

// @f4 0x140274720
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140274730 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140274730

// @f4 0x140274770
// NVFlex::errorCallback   utility.cpp:170
namespace f4m_140274780 {
extern "C" __declspec(dllimport) int __cdecl printf(const char*, ...);
extern const char DAT_142c68198[];

void NVFlex_errorCallback()
{
    printf(DAT_142c68198);
}
}   // namespace f4m_140274780

// @f4 0x140274790
// NVFlex::expandPredictedAabb   utility.cpp:176
namespace f4m_1402747a0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &r) : x(r.x), y(r.y), z(r.z) {}
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

namespace NVFlex {
void expandPredictedAabb(NiPoint3 &lower, NiPoint3 &upper, float pad, const NiPoint3 &pos, const NiPoint3 &vel,
                         float dt);

// src: PC_PDB_2019 0x1402747a0
void expandPredictedAabb(NiPoint3 &lower, NiPoint3 &upper, float pad, const NiPoint3 &pos, const NiPoint3 &vel,
                         float dt) {
  NiPoint3 hi = pos;
  NiPoint3 lo = pos;
  hi.x += vel.x > 0.0f ? vel.x * dt + pad : pad;
  hi.y += vel.y > 0.0f ? vel.y * dt + pad : pad;
  hi.z += vel.z > 0.0f ? vel.z * dt + pad : pad;
  lo.x += !(vel.x >= 0.0f) ? vel.x * dt - pad : -pad;
  lo.y += !(vel.y >= 0.0f) ? vel.y * dt - pad : -pad;
  lo.z += !(vel.z >= 0.0f) ? vel.z * dt - pad : -pad;
  float lx = Min(lower.x, lo.x);
  float ly = Min(lower.y, lo.y);
  float lz = Min(lower.z, lo.z);
  lower.x = lx;
  lower.y = ly;
  lower.z = lz;
  float ux = Max(upper.x, hi.x);
  float uy = Max(upper.y, hi.y);
  float uz = Max(upper.z, hi.z);
  upper.x = ux;
  upper.y = uy;
  upper.z = uz;
}
} // namespace NVFlex
}   // namespace f4m_1402747a0

// @f4 0x140274b00
// NVFlex::getHavokWorld   utility.cpp:202
namespace f4m_140274b10 {
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void* pPlayer;

extern "C" void* NVFlex_getHavokWorld()
{
    void* global = pPlayer;
    if (global == nullptr) {
        return nullptr;
    }
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0xB8);
    if (cell == nullptr) {
        return nullptr;
    }
    void* world = TESObjectCELL_GetbhkWorld(cell);
    if (world == nullptr) {
        return nullptr;
    }
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(world) + 0x60);
}
}   // namespace f4m_140274b10

// @f4 0x140279ab0
// NVFlex::convertSphereShape   utility.cpp:534
namespace f4m_140279ac0 {
extern const float fHk2BSScaleSC;

// src: RTTI
class hknpSphereShape
{
public:
	char pad00[0x14];
	float m_convexRadius;
};

// src: PC_PDB_2019 FlexCollisionGeometry
union FlexCollisionGeometry
{
	struct
	{
		float mRadius;
	} mSphere;
	struct
	{
		void* mMesh;
		float mScale;
	} mTriMesh;
};

// src: PC_PDB_2019 BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t Grow()
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		return AddUninitialized(functor, this->uiAllocSize, sizeof(T));
	}

	T& operator[](uint32_t auiIndex)
	{
		return static_cast<T*>(this->pBuffer)[auiIndex];
	}
};

namespace NVFlex
{
	// src: PC_PDB_2019 NVFlex::PinnedArrayAllocator
	class PinnedArrayAllocator
	{
	public:
		void* pBuffer;
		unsigned int uiAllocSize;
	};

	// src: PC_PDB_2019 NVFlex::CollisionObjectInfo
	struct CollisionObjectInfo
	{
		uint32_t ng;
		uint32_t ns;
		uint32_t g0;
		uint32_t s0;
		uint32_t idx;
		uint32_t bodyId;
		bool keepInCache;
		bool isStatic;
	};

	void convertSphereShape(const hknpSphereShape& shape, float scale, bool bodyIsInCache, CollisionObjectInfo& objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries, BSTArray<int, PinnedArrayAllocator>& flags);
}

// src: PC_PDB_2019 0x140279ac0
void NVFlex::convertSphereShape(const hknpSphereShape& shape, float scale, bool bodyIsInCache, CollisionObjectInfo& objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries, BSTArray<int, PinnedArrayAllocator>& flags)
{
	const uint32_t shapeIndex = objectInfo.s0 + objectInfo.ns++;
	const uint32_t geometryIndex = objectInfo.g0 + objectInfo.ng;

	if (!bodyIsInCache)
	{
		geometries.Grow();
		flags.Grow();
		++objectInfo.ng;

		FlexCollisionGeometry g;
		g.mSphere.mRadius =scale * shape.m_convexRadius * fHk2BSScaleSC;
		geometries[geometryIndex] = g;
		flags[shapeIndex] = 0;
	}
}
}   // namespace f4m_140279ac0

// @f4 0x14027a090
// NVFlex::isEmpty   utility.cpp:1421
namespace f4m_14027a0a0 {
struct QuantizedBounds
{
    uint16_t minimum[4];
    uint16_t maximum[4];
};

bool NVFlex_isEmpty(const QuantizedBounds& bounds)
{
    return bounds.maximum[0] < bounds.minimum[0] ||
           bounds.maximum[1] < bounds.minimum[1] ||
           bounds.maximum[2] < bounds.minimum[2];
}
}   // namespace f4m_14027a0a0

// @f4 0x14027a0c0
// NVFlex::isEmpty   utility.cpp:1425
namespace f4m_14027a0d0 {
struct Object
{
    __m128 unknown000;
    __m128 unknown010;
};

bool NVFlex_isEmpty_2(const Object* object)
{
    __m128 second = object->unknown010;
    __m128 first = object->unknown000;
    return _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0), _mm_shuffle_ps(first, first, 0))
        || _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0x55), _mm_shuffle_ps(first, first, 0x55))
        || _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0xaa), _mm_shuffle_ps(first, first, 0xaa));
}
}   // namespace f4m_14027a0d0

// @f4 0x14027a320
// NVFlex::printInt   utility.cpp:1446
namespace f4m_14027a330 {
struct BoundsBox_14027a330 {
    uint16_t minX;  
    uint16_t minY;  
    uint16_t minZ;  
    uint16_t unk06; 
    uint16_t maxX;  
    uint16_t maxY;  
    uint16_t maxZ;  
};

int NVFlex_printInt(const BoundsBox_14027a330* box)
{
    return printf("[(%i, %i, %i), (%i, %i, %i)]",
                  box->minX, box->minY, box->minZ,
                  box->maxX, box->maxY, box->maxZ);
}
}   // namespace f4m_14027a330

// @f4 0x14027a370
// NVFlex::printHknpShapeInfo   utility.cpp:1487
#pragma push_macro("g_vectorfConstants")
namespace f4m_14027a380 {
#define g_vectorfConstants g_vectorfConstants_f


class hkRefCountedProperties;
class hkcdVertex;
class hknpShapeSignals;

// src: PC_PDB_2019, shape type and dispatch names from the shape declarations.
struct hknpShapeType
{
    enum Enum { CONVEX };
};

struct hknpCollisionDispatchType
{
    enum Enum : unsigned char;
};

// src: PC_PDB_2019 0x14027a380
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;

    enum FlagsEnum : unsigned short;
    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: reasoned name for the relative array of convex support vertices.
template <class T>
class hkRelArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    unsigned short m_size;
    unsigned short m_offset;
};

// src: PC_PDB_2019, convex shape class named in the shape utilities.
class hknpConvexShape : public hknpShape
{
public:
    __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
};

extern const char DAT_142c684c8[];
extern const char DAT_142c684d8[];
extern const char DAT_142c684e8[];
extern const char DAT_142c684f0[];
extern const char DAT_142c684f8[];
extern const char DAT_142c68508[];
extern const char DAT_142c68518[];
extern const char DAT_142c68528[];
extern const char DAT_142c68538[];

namespace NVFlex
{
// src: PC_PDB_2019 0x14027a380
void printHknpShapeInfo(const hknpShape& s)
{
    printf(DAT_142c684c8, s.getNumberOfFaces());
    printf(DAT_142c684d8, s.m_convexRadius);

    hkAabb aabb;
    s.calcAabb(hkTransformf::getIdentity(), aabb);

    const float minX = aabb.m_min.getComponent<0>().getReal();
    const float minY = aabb.m_min.getComponent<1>().getReal();
    const float maxX = aabb.m_max.getComponent<0>().getReal();
    const float maxY = aabb.m_max.getComponent<1>().getReal();
    const float maxZ = aabb.m_max.getComponent<2>().getReal();
    const float minZ = aabb.m_min.getComponent<2>().getReal();
    const float x = maxX - minX;
    const float y = maxY - minY;
    const float minXY = !(x >= y) ? x : y;
    const float z = maxZ - minZ;
    float minExtent = !(z >= minXY) ? z : (!(x >= y) ? x : y);
    float maxExtent = z > (x > y ? x : y) ? z : (x > y ? x : y);
    const float diameter = 2.0f * s.m_convexRadius;
    minExtent -= diameter;
    maxExtent -= diameter;
    printf(DAT_142c684e8, minExtent);
    printf(DAT_142c684f0, maxExtent);
    printf(DAT_142c684f8, maxExtent / minExtent);

    if (s.getType() == hknpShapeType::CONVEX)
    {
        const hknpConvexShape& convex = static_cast<const hknpConvexShape&>(s);
        const hkTransformf& transform = hkTransformf::getIdentity();
        hkAabb coreAabb;
        coreAabb.setEmpty();
        const int count = convex.m_vertices.getSize();
        const hkVector4f* vertices = convex.m_vertices.begin();

        for (int i = 0; i < count; i += 4, vertices += 4)
        {
            const hkMatrix3f rotation = transform.getRotation();
            const hkVector4f vertex0 = vertices[0];
            const hkVector4f vertex1 = vertices[1];
            const hkVector4f vertex2 = vertices[2];
            const hkVector4f vertex3 = vertices[3];
            hkVector4f point0, point1, point2, point3;
            point0._setRotatedDir(rotation, vertex0);
            point1._setRotatedDir(rotation, vertex1);
            point2._setRotatedDir(rotation, vertex2);
            point3._setRotatedDir(rotation, vertex3);
            coreAabb.includePoint(point0);
            coreAabb.includePoint(point1);
            coreAabb.includePoint(point2);
            coreAabb.includePoint(point3);
        }

        coreAabb.m_min.add(transform.getTranslation());
        coreAabb.m_max.add(transform.getTranslation());

        printf(DAT_142c68508, count);

        hkVector4f extent;
        coreAabb.getExtents(extent);
        const hkSimdFloat32 minVertexExtent =
            extent.getComponent<0>().isLess(extent.getComponent<1>().isLess(extent.getComponent<2>())
                                                ? extent.getComponent<1>()
                                                : extent.getComponent<2>())
                ? extent.getComponent<0>()
                : (extent.getComponent<1>().isLess(extent.getComponent<2>()) ? extent.getComponent<1>()
                                                                          : extent.getComponent<2>());
        const hkSimdFloat32 maxVertexExtent =
            extent.getComponent<0>().isGreater(extent.getComponent<1>().isGreater(extent.getComponent<2>())
                                                   ? extent.getComponent<1>()
                                                   : extent.getComponent<2>())
                ? extent.getComponent<0>()
                : (extent.getComponent<1>().isGreater(extent.getComponent<2>()) ? extent.getComponent<1>()
                                                                             : extent.getComponent<2>());
        printf(DAT_142c68518, minVertexExtent.getReal());
        printf(DAT_142c68528, maxVertexExtent.getReal());
        printf(DAT_142c68538, maxVertexExtent.getReal() / minVertexExtent.getReal());
    }
}
}
}   // namespace f4m_14027a380
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14027b8d0
// NVFlex::shapeString   utility.cpp:1745
namespace f4m_14027b8e0 {
extern const char DAT_142c68ec0[];

const char* NVFlex_shapeString(int32_t index)
{
    switch (index)
    {
    case 0: return "CONVEX";
    case 1: return "CONVEX_POLYTOPE";
    case 2: return "SPHERE";
    case 3: return "CAPSULE";
    case 4: return "TRIANGLE";
    case 5: return "COMPRESSED_MESH";
    case 6: return "EXTERN_MESH";
    case 7: return "STATIC_COMPOUND";
    case 8: return "DYNAMIC_COMPOUND";
    case 9: return "HEIGHT_FIELD";
    case 10: return "COMPRESSED_HEIGHT_FIELD";
    case 11: return "SCALED_CONVEX";
    case 12: return "MASKED";
    case 13: return "MASKED_COMPOUND";
    case 14: return DAT_142c68ec0;
    case 15: return "DUMMY";
    case 16: return "USER_0";
    case 17: return "USER_1";
    case 18: return "USER_2";
    case 19: return "USER_3";
    default: return "INVALID";
    }
}
}   // namespace f4m_14027b8e0

// @f4 0x14027b9f0
// NVFlex::NiPoint3Max   utility.cpp:1779
namespace f4m_14027ba00 {
namespace NVFlex
{
// src: PC_PDB_2019 0x14027ba00
NiPoint3 NiPoint3Max(NiPoint3 const& a, NiPoint3 const& b)
{
    NiPoint3 result;
    result.x = a.x > b.x ? a.x : b.x;
    result.y = a.y > b.y ? a.y : b.y;
    result.z = a.z > b.z ? a.z : b.z;
    return result;
}
}
}   // namespace f4m_14027ba00

// @f4 0x14027bab0
// NVFlex::NiPoint3Neg1To1   utility.cpp:1796
namespace f4m_14027bac0 {
struct Point3 {
    float x;
    float y;
    float z;
};

float BSRandom_FloatNeg1To1();

// Returns the point moved along each axis by a fresh number from the routine times `amount`.
Point3 NVFlex_NiPoint3Neg1To1(const Point3& point, float amount)
{
    Point3 result = point;
    result.x += BSRandom_FloatNeg1To1() * amount;
    result.y += BSRandom_FloatNeg1To1() * amount;
    result.z += BSRandom_FloatNeg1To1() * amount;
    return result;
}
}   // namespace f4m_14027bac0

// @f4 0x14027bb20
// NVFlex::NiPoint3Neg10To10   utility.cpp:1804
namespace f4m_14027bb30 {
extern float DAT_142c52e94;

float BSRandom_FloatNeg1To1();

struct Point3 {
    float x;
    float y;
    float z;
};

struct Mover {
    Point3 position;           // 0x00

    Mover* NVFlex_NiPoint3Neg10To10(const Point3* source);
};

Mover* Mover::NVFlex_NiPoint3Neg10To10(const Point3* source)
{
    this->position.x = source->x;
    this->position.y = source->y;
    this->position.z = source->z;
    this->position.x += BSRandom_FloatNeg1To1() * DAT_142c52e94;
    this->position.y += BSRandom_FloatNeg1To1() * DAT_142c52e94;
    this->position.z += BSRandom_FloatNeg1To1() * DAT_142c52e94;
    return this;
}
}   // namespace f4m_14027bb30

// @f4 0x14027cd80
// NVFlex::printBipedPart   utility.cpp:1450
namespace f4m_14027cd90 {
// src: strings (returns the BIPED_PART enum value names P_OTHER..P_ADDONARM, NUMFILTERPARTS)
enum BIPED_PART {
    P_OTHER = 0,
    P_HEAD = 1,
    P_BODY = 2,
    P_SPINE1 = 3,
    P_SPINE2 = 4,
    P_LUPPERARM = 5,
    P_LFOREARM = 6,
    P_LHAND = 7,
    P_LTHIGH = 8,
    P_LCALF = 9,
    P_LFOOT = 10,
    P_RUPPERARM = 11,
    P_RFOREARM = 12,
    P_RHAND = 13,
    P_RTHIGH = 14,
    P_RCALF = 15,
    P_RFOOT = 16,
    P_TAIL = 17,
    P_SHIELD = 18,
    P_QUIVER = 19,
    P_WEAPON = 20,
    P_PONYTAIL = 21,
    P_WING = 22,
    P_PACK = 23,
    P_CHAIN = 24,
    P_ADDONHEAD = 25,
    P_ADDONCHEST = 26,
    P_ADDONLEG = 27,
    P_ADDONARM = 28,
    NUMFILTERPARTS = 32
};
const char* GetBipedPartName(BIPED_PART part)
{
    switch (part) {
    case P_OTHER:
        return "P_OTHER";
    case P_HEAD:
        return "P_HEAD";
    case P_BODY:
        return "P_BODY";
    case P_SPINE1:
        return "P_SPINE1";
    case P_SPINE2:
        return "P_SPINE2";
    case P_LUPPERARM:
        return "P_LUPPERARM";
    case P_LFOREARM:
        return "P_LFOREARM";
    case P_LHAND:
        return "P_LHAND";
    case P_LTHIGH:
        return "P_LTHIGH";
    case P_LCALF:
        return "P_LCALF";
    case P_LFOOT:
        return "P_LFOOT";
    case P_RUPPERARM:
        return "P_RUPPERARM";
    case P_RFOREARM:
        return "P_RFOREARM";
    case P_RHAND:
        return "P_RHAND";
    case P_RTHIGH:
        return "P_RTHIGH";
    case P_RCALF:
        return "P_RCALF";
    case P_RFOOT:
        return "P_RFOOT";
    case P_TAIL:
        return "P_TAIL";
    case P_SHIELD:
        return "P_SHIELD";
    case P_QUIVER:
        return "P_QUIVER";
    case P_WEAPON:
        return "P_WEAPON";
    case P_PONYTAIL:
        return "P_PONYTAIL";
    case P_WING:
        return "P_WING";
    case P_PACK:
        return "P_PACK";
    case P_CHAIN:
        return "P_CHAIN";
    case P_ADDONHEAD:
        return "P_ADDONHEAD";
    case P_ADDONCHEST:
        return "P_ADDONCHEST";
    case P_ADDONLEG:
        return "P_ADDONLEG";
    case P_ADDONARM:
        return "P_ADDONARM";
    case NUMFILTERPARTS:
        return "NUMFILTERPARTS";
    default:
        return "BIPED_PART";
    }
}
}   // namespace f4m_14027cd90

// @f4 0x14027cf30
// <lambda_1677e4832b4b4e3a745d7626e54c9f7d>::<lambda_1677e4832b4b4e3a745d7626e54c9f7d>   bsqueuedresourcecollection.h:216
namespace f4m_14027cf40 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_1677e483_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14027cf40

// @f4 0x14027cf40
// <lambda_1677e4832b4b4e3a745d7626e54c9f7d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14027cf50 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1677e483_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14027cf50

// @f4 0x14027cfc0
// <lambda_c630650905afbd44c502368095e137bf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14027cfd0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c6306509_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14027cfd0

// @f4 0x14027d050
// <lambda_c4e2bb52cc25634efac069db016cc11a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14027d060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4e2bb52_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14027d060

// @f4 0x14027d0a0
// <lambda_c4e2bb52cc25634efac069db016cc11a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14027d0b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4e2bb52(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14027d0b0

// @f4 0x14027d120
// <lambda_c96a1296b24a4e242f30f1e35b087119>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14027d130 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_c96a1296_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14027d130

// @f4 0x14027d140
// <lambda_c96a1296b24a4e242f30f1e35b087119>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14027d150 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c96a1296(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14027d150

// @f4 0x14027d3c0
// ArrayQuickSortRecursive<NiPoint3,NVFlex::ArrayQuickSortFunctorNiPoint3,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_14027d3d0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_14027d3d0

// @f4 0x14027d450
// BSCRC32::CRC<NiPoint3>   bscrc32.h:107
namespace f4m_14027d460 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-12 handle for the object and value.
uint32_t BSCRC32_CRC(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, object, 12, value);
    return handle.value;
}
}   // namespace f4m_14027d460

// @f4 0x14027d480
// BSCRC32::CRC<NiPoint3,BSIntToType<12> >   bscrc32.h:71
namespace f4m_14027d490 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// class key unknown (no RTTI)
class NiPoint3;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 12 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<NiPoint3, 12>(NiPoint3& data, uint32_t seed, BSIntToType<12>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 12, seed);
    return result;
}
}   // namespace f4m_14027d490

// @f4 0x14027d4e0
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::ConstructItems<NiPoint3 const &>   bstarray.inl:1352
namespace f4m_14027d4f0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other)
        : x(other.x), y(other.y), z(other.z) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x14027d4f0
void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_14027d4f0

// @f4 0x14027d6c0
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14027d6d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 12);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14027d6d0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14027d780
// QuickSort<NiPoint3,NVFlex::ArrayQuickSortFunctorNiPoint3,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_14027d790 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_14027d790

// @f4 0x14027d9b0
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:1058
namespace f4m_14027d9c0 {
struct A {
    uint8_t pad0[0x20];
    uint64_t x;
};

void BSCRC32_GenerateCRC(void* dst, uint64_t src, uint32_t size, uint32_t flag);
uint8_t BSTScatterTableKernel_SetAt(A* a, uint64_t x, uint32_t c, uint64_t d, uint64_t e, uint64_t f);
void BSTScatterTableBase_Rehash(A* a);

void BSTScatterTableBase_SetAtImpl(A* self, uint64_t b, uint64_t c, uint64_t d)
{
    uint32_t v;
    BSCRC32_GenerateCRC(&v, b, 0xc, 0);
    uint32_t n = v;
    while (!BSTScatterTableKernel_SetAt(self, self->x, n, b, c, d))
    {
        BSTScatterTableBase_Rehash(self);
    }
}
}   // namespace f4m_14027d9c0

// @f4 0x14027da40
// hkMemoryAllocator::_bufAlloc<unsigned char>   hkmemoryallocator.h:187
namespace f4m_14027da50 {
struct Allocator {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void* allocate(int&);
 unsigned char* hkMemoryAllocator_bufAlloc(int& count);
};
// Returns byte storage and the actual allocated capacity.
unsigned char* Allocator::hkMemoryAllocator_bufAlloc(int& count) {
 int bytes=count; void* data=allocate(bytes); count=bytes; return static_cast<unsigned char*>(data);
}
}   // namespace f4m_14027da50

// @f4 0x14027da70
// hkMemoryAllocator::_bufAlloc<hkVector4f>   hkmemoryallocator.h:187
namespace f4m_14027da80 {
typedef __m128 Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* hkMemoryAllocator_bufAlloc_2(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::hkMemoryAllocator_bufAlloc_2(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace f4m_14027da80

// @f4 0x14027dc20
// hkMxVectorUtil::rotateDirection<4>   hkmxvectorfutil.inl:1314
namespace f4m_14027dc30 {
struct hkMxVectorf4 { __m128 m_vec[4]; };
namespace hkMxVectorUtil
{
// src: PC_PDB_2019 0x14027dc30
void hkMxVectorUtil_rotateDirection(const hkMxVectorf4& mat, const hkMxVectorf4& vIn, hkMxVectorf4& vOut)
{
    __m128 m0 = mat.m_vec[0];
    __m128 m1 = mat.m_vec[1];
    __m128 m2 = mat.m_vec[2];
    __m128 v0 = vIn.m_vec[0];
    __m128 v1 = vIn.m_vec[1];
    __m128 v2 = vIn.m_vec[2];
    __m128 v3 = vIn.m_vec[3];
    {
        __m128 x = _mm_shuffle_ps(v0, v0, 0x00);
        __m128 y = _mm_shuffle_ps(v0, v0, 0x55);
        __m128 z = _mm_shuffle_ps(v0, v0, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[0] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v1, v1, 0x00);
        __m128 y = _mm_shuffle_ps(v1, v1, 0x55);
        __m128 z = _mm_shuffle_ps(v1, v1, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[1] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v2, v2, 0x00);
        __m128 y = _mm_shuffle_ps(v2, v2, 0x55);
        __m128 z = _mm_shuffle_ps(v2, v2, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[2] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v3, v3, 0x00);
        __m128 y = _mm_shuffle_ps(v3, v3, 0x55);
        __m128 z = _mm_shuffle_ps(v3, v3, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[3] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
}
}
}   // namespace f4m_14027dc30

// @f4 0x14027dd70
// BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>::BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14027dd80 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14027dd80

// @f4 0x14027dd90
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::BSTArray<NiPoint3,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_14027dda0 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);

struct BSTArrayAllocatorFunctorVtbl_14027dda0 {
    void* entry0;
};

extern "C" BSTArrayAllocatorFunctorVtbl_14027dda0 DAT_142c4a948;

struct BSTArray_14027dda0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" BSTArray_14027dda0* BSTArray_ctor_2(BSTArray_14027dda0* self, uint32_t capacity, uint32_t newSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);

    void* vtable = &DAT_142c4a948;

    uint32_t count = (capacity > newSize) ? capacity : newSize;
    self->size = 0;

    struct {
        void* vtable;
        BSTArray_14027dda0* allocator;
    } functor;
    functor.vtable = vtable;
    functor.allocator = self;

    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, count, 0xc);

    if (ok && newSize != 0) {
        self->size = newSize;
    }
    return self;
}
}   // namespace f4m_14027dda0

// @f4 0x14027e220
// hkQuaternionf::hkQuaternionf   hkquaternionf.inl:44
namespace f4m_14027e230 {
void hkQuaternionf_set(void* apThis);

void* hkQuaternionf_ctor(void* apThis)
{
	hkQuaternionf_set(apThis);
	return apThis;
}
}   // namespace f4m_14027e230

// @f4 0x14027e280
// hknpShapeCollectorWithInplaceTriangle::hknpShapeCollectorWithInplaceTriangle   hknpshapecollector.inl:107
namespace f4m_14027e290 {
extern float DAT_142c4b198;

class hknpTriangleShape;

class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);
    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_storage); }
    char m_storage[0xf0];
};

class hknpShapeKeyPath
{
public:
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    uint32_t m_key;
    int32_t m_size;
};

template <class T, int N> class FixedArray_14027e290
{
public:
    FixedArray_14027e290() : m_size(0) {}
    T m_storage[N];
    int32_t m_size;
};
class hknpShapeCollector
{
public:
    hknpShapeCollector(hknpTriangleShape* triangleShapePrototype)
    {
        m_triangleShapePrototype = triangleShapePrototype;
    }
    char pad00[0x68];
    hknpTriangleShape* m_triangleShapePrototype;   // 0x68
    char pad70[8];
    hknpShapeKeyPath m_shapeKeyPath;               // 0x78
    FixedArray_14027e290<uint32_t, 64> m_x80;  // 0x80, size at 0x180
    char pad184[0xc50 - 0x184];
};

class hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector
{
public:
    hknpShapeCollectorWithInplaceTriangle();
    hknpInplaceTriangleShape m_inplaceTriangleShape;   // 0xc50
};

// src: PC_PDB_2019 0x14027e290
hknpShapeCollectorWithInplaceTriangle::hknpShapeCollectorWithInplaceTriangle()
    : hknpShapeCollector(m_inplaceTriangleShape.getTriangleShape()), m_inplaceTriangleShape(0.01f)
{
}
}   // namespace f4m_14027e290

// @f4 0x14027e2c0
// BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>::~BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14027e2d0 {
struct NVFlex_Triangle;  // NVFlex::Triangle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_TriangleArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14027e2d0

// @f4 0x14027e340
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:1024
namespace f4m_14027e350 {
// BSTScatterTableKernel_NoOpFunctor destroys one element's embedded subobject.
void BSTScatterTableKernel_NoOpFunctor(void* element, void* subobject);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* ptr10;
};

struct Owner
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    Element* elements;
};

void BSTScatterTableBase_dtor(Owner* owner)
{
    Element* element = owner->elements;
    if (element)
    {
        uint32_t count = owner->count;
        if (count)
        {
            do
            {
                --count;
                if (element->ptr10)
                {
                    BSTScatterTableKernel_NoOpFunctor(element, &element->unk0c);
                    element->ptr10 = nullptr;
                }
                element = reinterpret_cast<Element*>(reinterpret_cast<char*>(element) + 0x18);
            } while (count);
        }

        Element* base = owner->elements;
        if (DAT_1438cce00.owningThread != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, base, false);

        owner->count = 0;
        owner->unk08 = 0;
        owner->elements = nullptr;
        owner->unk0c = 0;
        return;
    }

    owner->count = 0;
    owner->unk08 = 0;
    owner->unk0c = 0;
}
}   // namespace f4m_14027e350

// @f4 0x14027e440
// hkArray<unsigned char,hkContainerHeapAllocator>::~hkArray<unsigned char,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14027e450 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// Frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
hkArray<uint8_t, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(uint8_t)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14027e450

// @f4 0x14027e4a0
// hkArray<int,hkContainerHeapAllocator>::~hkArray<int,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14027e4b0 {
struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void FreeBuffer(void* buffer, int32_t bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArray_dtor(HavokIndexArray* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
    {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->FreeBuffer(array->entries, capacity * sizeof(*array->entries));
    }
    array->entries = 0;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14027e4b0

// @f4 0x14027e500
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::~hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14027e510 {
// Empties an hkArray of 16-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element16
{
    uint64_t first;
    uint64_t second;
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_dtor_2();

    Element16* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_dtor_2()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element16));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14027e510

// @f4 0x14027e560
// hkArray<hkVector4f,hkContainerHeapAllocator>::~hkArray<hkVector4f,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14027e570 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14027e570

// @f4 0x14027e600
// hkGeometry::~hkGeometry
namespace f4m_14027e610 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142c4a7c0[];struct Object{void* vtable;void* field08;ArrayStorage first;ArrayStorage second;void hkGeometry_dtor();};void Object::hkGeometry_dtor(){second.release(16);first.release(16);vtable=DAT_142c4a7c0;}
}   // namespace f4m_14027e610

// @f4 0x14027e6b0
// hkGeometry::operator delete   hkgeometry.h:30
namespace f4m_14027e6c0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14027e6c0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14027e6c0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkGeometry_op_delete(uint64_t a2);
};

void Cls14027e6c0::hkGeometry_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14027e6c0* tgt = *(DispatchTarget_14027e6c0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14027e6c0

// @f4 0x14027e8b0
// BSTScatterTableEntry<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14027e8c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14027e8c0

// @f4 0x14027e900
// hkGeometry::`scalar deleting destructor'
namespace f4m_14027e910 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
class hkGeometry : public hkReferencedObject {
public:
    virtual ~hkGeometry();
    void* hkGeometry_scalar_deleting_destructor(unsigned flags);   // scalar deleting destructor
    hkArray<float> m_vertices;    // 10 (hkVector4f)
    hkArray<int> m_triangles;     // 20 (Triangle)
};

// unnamed: hkGeometry scalar deleting destructor
void* hkGeometry::hkGeometry_scalar_deleting_destructor(unsigned flags) {
    this->hkGeometry::~hkGeometry();
    if (flags & 1)
        hkGeometry::operator delete(this, sizeof(hkGeometry));
    return this;
}
}   // namespace f4m_14027e910

// @f4 0x14027e960
// BSTArray<int,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14027e970 {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(int&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t IntArray::Add(int&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(int));
    new (&static_cast<int*>(data)[index]) int(static_cast<int&&>(item));
    return index;
}
}   // namespace f4m_14027e970

// @f4 0x14027e9c0
// BSTArray<int,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14027e9d0 {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_Add(UInt32Array* array, const uint32_t* value)
{
    return array->PushBack(*value);
}
}   // namespace f4m_14027e9d0

// @f4 0x14027ea20
// BSTArray<int,NVFlex::PinnedArrayAllocator>::Add   bstarray.inl:616
namespace f4m_14027ea30 {
namespace NVFlex
{
// src: RTTI (the pinned-memory block of a BSTArray)
class PinnedArrayAllocator
{
public:
    void*    data;
    uint32_t capacity;
};
}

// src: modding community (BSTArray of 4-byte elements on pinned memory)
class BSTArray_14027ea30 : public NVFlex::PinnedArrayAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_Add_2();
};

// Adds one uninitialised element; returns its index (0xFFFFFFFF on failure).
uint32_t BSTArray_14027ea30::BSTArray_Add_2()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> functor(this);
    return AddUninitialized(functor, currentCapacity, 4);
}
}   // namespace f4m_14027ea30

// @f4 0x14027ea60
// BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>::Add   bstarray.inl:616
namespace f4m_14027ea70 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ea70

// @f4 0x14027eaa0
// BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>::Add   bstarray.inl:616
namespace f4m_14027eab0 {
// src: modding community (Buffout 4 PDB)
namespace NVFlex {
// A BSTArray block in pinned memory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (like the
// heap allocator: the data at +0, the capacity at +8)
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}

// NVFlex::Quaternion  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct NVFlexQuaternion {
    NVFlexQuaternion() : first(0), second(0) {}

    uint64_t first;  // src: reasoned (16 bytes, cleared)
    uint64_t second;
};

// BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>
struct NVFlexQuaternionArray : NVFlex::PinnedArrayAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t NVFlexQuaternionArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlexQuaternion));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlexQuaternion*>(data)[index]) NVFlexQuaternion;
    }
    return index;
}
}   // namespace f4m_14027eab0

// @f4 0x14027eb00
// BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14027eb10 {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct Element_14027eb10 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Array_14027eb10 {
    Element_14027eb10* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" uint32_t BSTArray_Add_3(Array_14027eb10* self, Element_14027eb10* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, functor, self->capacity, 0xc);
    Element_14027eb10* dest = reinterpret_cast<Element_14027eb10*>(
        reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0xc);
    if (dest != nullptr) {
        dest->unk00 = item->unk00;
        dest->unk04 = item->unk04;
        dest->unk08 = item->unk08;
    }
    return index;
}
}   // namespace f4m_14027eb10

// @f4 0x14027eb70
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14027eb80 {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPoint3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiPoint3Array::Add(const NiPoint3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(item);
    }
    return index;
}
}   // namespace f4m_14027eb80

// @f4 0x14027ebf0
// BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>::Add   bstarray.inl:616
namespace f4m_14027ec00 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10_14027ec00(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ec00

// @f4 0x14027ec30
// BSTArray<int,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14027ec40 {
// BSTArray<int, BSTArrayHeapAllocator>
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(int) */);
}
}   // namespace f4m_14027ec40

// @f4 0x14027ec70
// BSTArray<int,NVFlex::PinnedArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14027ec80 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_14027ec80

// @f4 0x14027ecb0
// BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14027ecc0 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10_14027ecc0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ecc0

// @f4 0x14027ecf0
// BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14027ed00 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10_14027ed00(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ed00

// @f4 0x14027ed30
// BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14027ed40 {
struct NVFlex_Triangle;  // NVFlex::Triangle

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_TriangleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NVFlex::Triangle) */);
}
}   // namespace f4m_14027ed40

// @f4 0x14027ed70
// BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14027ed80 {
extern const void* const DAT_142c67f28[];

// src: REASONED grows the array using the pinned allocator and returns the new entry index.
uint32_t AppendPinnedEntryOfSize10_14027ed80(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c67f28, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x10);
}
}   // namespace f4m_14027ed80

// @f4 0x14027edb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14027edc0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries_14027edc0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_14027edc0

// @f4 0x14027ee00
// BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14027ee10 {
struct NVFlex_Triangle;  // NVFlex::Triangle

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_TriangleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14027ee10

// @f4 0x14027ee60
// BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14027ee70 {
namespace NVFlex
{
    struct Triangle
    {
        int vertices[3];     // -1: not set

        Triangle()
        {
            vertices[0] = -1;
            vertices[1] = -1;
            vertices[2] = -1;
        }
    };
}

struct TriangleArrayData
{
    NVFlex::Triangle* items;     // 0x00
};

// Builds new triangles in place; called by the SetSize function of the triangle array when it grows.
void BSTArray_ConstructDefaultItems(TriangleArrayData* triangles, unsigned int first, unsigned int count)
{
    NVFlex::Triangle* triangle = triangles->items + first;
    for (unsigned int i = 0; i < count; ++i, ++triangle)
        new (triangle) NVFlex::Triangle();
}
}   // namespace f4m_14027ee70

// @f4 0x14027eed0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14027eee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14027eee0

// @f4 0x14027ef30
// BSTHashMapBase<BSTHashMapTraits<NiPoint3,unsigned int,BSTDefaultScatterTable<NiPoint3,unsigned int> > >::GetAt   bsthashmap.h:211
namespace f4m_14027ef40 {
void BSCRC32_GenerateCRC(uint32_t& hash, const void* data, uint32_t size, uint32_t seed) throw();   // BSCRC32::GenerateCRC

struct Entry_14027ef40;

struct ScatterTable_14027ef40
{
    bool BSTScatterTableKernel_GetAt(Entry_14027ef40* entries, uint32_t hash, const NiPoint3& key, uint32_t& value) const throw();   // GetAt

    char pad00[0x20];
    Entry_14027ef40* entries;           // 0x20
};

class HashMap_14027ef40
{
public:
    bool BSTHashMapBase_GetAt(const NiPoint3& key, uint32_t& value) const;

    char pad00[8];
    ScatterTable_14027ef40 table;       // 0x08
};

bool HashMap_14027ef40::BSTHashMapBase_GetAt(const NiPoint3& key, uint32_t& value) const
{
    const ScatterTable_14027ef40* scatter = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, &key, sizeof(NiPoint3), 0);
    return scatter->BSTScatterTableKernel_GetAt(scatter->entries, hash, key, value);
}
}   // namespace f4m_14027ef40

// @f4 0x14027f000
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:1133
namespace f4m_14027f010 {
extern "C" void BSCRC32_GenerateCRC(void* out, void* a, uint32_t b, uint32_t c);
extern "C" void BSTScatterTableKernel_GetAt(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_GetAtImpl(void* self, void* a, void* b)
{
    uint32_t local;
    void* saved = a;
    BSCRC32_GenerateCRC(&local, saved, 0xC, 0);
    BSTScatterTableKernel_GetAt(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, saved, b);
}
}   // namespace f4m_14027f010

// @f4 0x14027f070
// BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,   bstscattertable.h:236
namespace f4m_14027f080 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14027f080

// @f4 0x14027f170
// BSTScatterTableDefaultHashPolicy<NiPoint3>::Hash   bstscattertable.h:1634
namespace f4m_14027f180 {
void BSCRC32_GenerateCRC(void* buffer, void* context, uint32_t count, uint32_t flags);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* object, void* context)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, context, 12, 0);
    return result;
}
}   // namespace f4m_14027f180

// @f4 0x14027f1e0
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14027f1f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 12);
}
}   // namespace f4m_14027f1f0

// @f4 0x14027f220
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14027f230 {
extern const void* const DAT_142c4a948[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayForCByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {DAT_142c4a948, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0xc) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_14027f230

// @f4 0x14027f2a0
// NiMatrix3::MakeRotation   nimatrix3.inl:568
namespace f4m_14027f2b0 {
#define NDEBUG

class NiPoint4 {
public:
    float x, y, z, w;
};

class NiMatrix3 {
public:
    void MakeRotation(float fAngle, float x, float y, float z);
    NiPoint4 m_pEntry[3];
};


extern const DirectX::XMVECTORI32 DirectX_g_XMInfinity;  // DirectX::g_XMInfinity
extern const DirectX::XMVECTORI32 DirectX_g_XMQNaN;  // DirectX::g_XMQNaN
extern const DirectX::XMVECTORI32 DirectX_g_XMMask3;  // DirectX::g_XMMask3

inline DirectX::XMVECTOR XMVector3Normalize_14027f2b0(DirectX::FXMVECTOR V)
{
    DirectX::XMVECTOR vLengthSq = _mm_mul_ps(V,V);
    DirectX::XMVECTOR vTemp = XM_PERMUTE_PS(vLengthSq,_MM_SHUFFLE(2,1,2,1));
    vLengthSq = _mm_add_ss(vLengthSq,vTemp);
    vTemp = XM_PERMUTE_PS(vTemp,_MM_SHUFFLE(1,1,1,1));
    vLengthSq = _mm_add_ss(vLengthSq,vTemp);
    vLengthSq = XM_PERMUTE_PS(vLengthSq,_MM_SHUFFLE(0,0,0,0));
    DirectX::XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
    DirectX::XMVECTOR vZeroMask = _mm_setzero_ps();
    vZeroMask = _mm_cmpneq_ps(vZeroMask,vResult);
    vLengthSq = _mm_cmpneq_ps(vLengthSq,DirectX_g_XMInfinity);
    vResult = _mm_div_ps(V,vResult);
    vResult = _mm_and_ps(vResult,vZeroMask);
    DirectX::XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq,DirectX_g_XMQNaN);
    DirectX::XMVECTOR vTemp2 = _mm_and_ps(vResult,vLengthSq);
    vResult = _mm_or_ps(vTemp1,vTemp2);
    return vResult;
}

inline DirectX::XMMATRIX XMMatrixRotationNormal_14027f2b0(DirectX::FXMVECTOR NormalAxis, float Angle)
{
    float    fSinAngle;
    float    fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    DirectX::XMVECTOR C2 = _mm_set_ps1(1.0f - fCosAngle);
    DirectX::XMVECTOR C1 = _mm_set_ps1(fCosAngle);
    DirectX::XMVECTOR C0 = _mm_set_ps1(fSinAngle);

    DirectX::XMVECTOR N0 = XM_PERMUTE_PS(NormalAxis,_MM_SHUFFLE(3,0,2,1));
    DirectX::XMVECTOR N1 = XM_PERMUTE_PS(NormalAxis,_MM_SHUFFLE(3,1,0,2));

    DirectX::XMVECTOR V0 = _mm_mul_ps(C2, N0);
    V0 = _mm_mul_ps(V0, N1);

    DirectX::XMVECTOR R0 = _mm_mul_ps(C2, NormalAxis);
    R0 = _mm_mul_ps(R0, NormalAxis);
    R0 = _mm_add_ps(R0, C1);

    DirectX::XMVECTOR R1 = _mm_mul_ps(C0, NormalAxis);
    R1 = _mm_add_ps(R1, V0);
    DirectX::XMVECTOR R2 = _mm_mul_ps(C0, NormalAxis);
    R2 = _mm_sub_ps(V0,R2);

    V0 = _mm_and_ps(R0,DirectX_g_XMMask3);
    DirectX::XMVECTOR V1 = _mm_shuffle_ps(R1,R2,_MM_SHUFFLE(2,1,2,0));
    V1 = XM_PERMUTE_PS(V1,_MM_SHUFFLE(0,3,2,1));
    DirectX::XMVECTOR V2 = _mm_shuffle_ps(R1,R2,_MM_SHUFFLE(0,0,1,1));
    V2 = XM_PERMUTE_PS(V2,_MM_SHUFFLE(2,0,2,0));

    R2 = _mm_shuffle_ps(V0,V1,_MM_SHUFFLE(1,0,3,0));
    R2 = XM_PERMUTE_PS(R2,_MM_SHUFFLE(1,3,2,0));

    DirectX::XMMATRIX M;
    M.r[0] = R2;

    R2 = _mm_shuffle_ps(V0,V1,_MM_SHUFFLE(3,2,3,1));
    R2 = XM_PERMUTE_PS(R2,_MM_SHUFFLE(1,3,0,2));
    M.r[1] = R2;

    V2 = _mm_shuffle_ps(V2,V0,_MM_SHUFFLE(3,2,1,0));
    M.r[2] = V2;
    M.r[3] = DirectX::g_XMIdentityR3.v;
    return M;
}

inline DirectX::XMMATRIX XMMatrixRotationAxis_14027f2b0(DirectX::FXMVECTOR Axis, float Angle)
{
    DirectX::XMVECTOR Normal = XMVector3Normalize_14027f2b0(Axis);
    return XMMatrixRotationNormal_14027f2b0(Normal, Angle);
}

// src: PC_PDB_2019 0x14027f2b0
void NiMatrix3::MakeRotation(float fAngle, float x, float y, float z)
{
    DirectX::XMVECTORF32 va = { x, y, z, 0.0f };
    DirectX::XMMATRIX kRot = XMMatrixRotationAxis_14027f2b0(va, -fAngle);
    DirectX::XMStoreFloat4A((DirectX::XMFLOAT4A*)&m_pEntry[0], kRot.r[0]);
    DirectX::XMStoreFloat4A((DirectX::XMFLOAT4A*)&m_pEntry[1], kRot.r[1]);
    DirectX::XMStoreFloat4A((DirectX::XMFLOAT4A*)&m_pEntry[2], kRot.r[2]);
}
}   // namespace f4m_14027f2b0

// @f4 0x14027f3e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,   bstscattertable.h:148
namespace f4m_14027f3f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14027f3f0

// @f4 0x14027f680
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:916
namespace f4m_14027f690 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_14027f690
{
    unsigned int key[3];
    unsigned int padkey[1];
    Entry_FUN_14027f690* next;
};

struct Table_FUN_14027f690
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14027f690* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_14027f690* table, Entry_FUN_14027f690* entries, unsigned int hash, Entry_FUN_14027f690* source);

void BSTScatterTableBase_Rehash(Table_FUN_14027f690* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14027f690* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14027f690* entries = (Entry_FUN_14027f690*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14027f690), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14027f690* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14027f690

// @f4 0x14027f7c0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,   bstscattertable.h:370
namespace f4m_14027f7d0 {
struct ScatterEntry_14027f7d0 {
    uint8_t payload[0x10];
    ScatterEntry_14027f7d0* next;
};

struct ScatterTable_14027f7d0;
extern ScatterEntry_14027f7d0* BSTScatterTableKernel_GetNewEntry(ScatterTable_14027f7d0* table, ScatterEntry_14027f7d0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_14027f7d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14027f7d0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_14027f7d0* entries, uint32_t hash, const ScatterEntry_14027f7d0* entry);
};

bool ScatterTable_14027f7d0::InsertEntry(ScatterEntry_14027f7d0* entries, uint32_t hash, const ScatterEntry_14027f7d0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_14027f7d0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_14027f7d0), entry, sizeof(ScatterEntry_14027f7d0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_14027f7d0* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0xc, 0);
            ScatterEntry_14027f7d0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_14027f7d0), entry, sizeof(ScatterEntry_14027f7d0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_14027f7d0), bucket, sizeof(ScatterEntry_14027f7d0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_14027f7d0), entry, sizeof(ScatterEntry_14027f7d0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14027f7d0

// @f4 0x14027f920
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:1077
namespace f4m_14027f930 {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash(Owner* owner);
extern bool BSTScatterTableKernel_SetAt(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_2(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash(owner);
        done = BSTScatterTableKernel_SetAt(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_14027f930

// @f4 0x14027f9b0
// BSTArray<NVFlex::Triangle,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14027f9c0 {
struct NVFlex_Triangle;  // NVFlex::Triangle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool NVFlex_TriangleArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(NVFlex::Triangle) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(NVFlex::Triangle) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14027f9c0

// @f4 0x14027fac0
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_14027fad0 {
struct TripleWordEntry {
  uint32_t first;
  uint32_t second;
  uint32_t third;
};
extern void BSTArrayInternal_SwapElements(void *first, void *second, void *temporary,
                         uint32_t itemSize);
// src: reasoned swapping of two twelve-byte entries through scratch storage.
void SwapTripleWordEntries(TripleWordEntry *const *owner, uint32_t first,
                           uint32_t second) {
  TripleWordEntry temporary;
  BSTArrayInternal_SwapElements(*owner + first, *owner + second, &temporary,
                sizeof(TripleWordEntry));
}
}   // namespace f4m_14027fad0

// @f4 0x14027fb00
// BSTArrayInternal::SwapItems<NiPoint3,12>::Swap   bstarray.inl:1231
namespace f4m_14027fb10 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 12);
}
}   // namespace f4m_14027fb10

// @f4 0x14027fb20
// DirectX::XMMatrixRotationAxis   directxmathmatrix.inl:1646
namespace f4m_14027fb30 {
extern "C"
{
    extern const __m128 DirectX_g_XMInfinity;
    extern const __m128 DirectX_g_XMQNaN;
}

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

extern "C" void DirectX_XMMatrixRotationNormal(XMMATRIX* result, __m128 const& Normal, float Angle);

// src: PC_PDB_2019 0x14027fb30
XMMATRIX XMMatrixRotationAxis(__m128 const& Axis, float Angle)
{
    XMMATRIX result;
    __m128 axis = Axis;
    __m128 mask = DirectX_g_XMInfinity;
    __m128 sq = _mm_mul_ps(axis, axis);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    mask = _mm_cmpneq_ps(mask, sq);
    __m128 Normal = _mm_div_ps(axis, len);
    __m128 zero = _mm_setzero_ps();
    __m128 nonzero = _mm_cmpneq_ps(len, zero);
    Normal = _mm_and_ps(Normal, nonzero);
    Normal = _mm_and_ps(Normal, mask);
    mask = _mm_andnot_ps(mask, DirectX_g_XMQNaN);
    Normal = _mm_or_ps(Normal, mask);
    DirectX_XMMatrixRotationNormal(&result, Normal, Angle);
    return result;
}
}
}   // namespace f4m_14027fb30

// @f4 0x14027fb90
// DirectX::XMMatrixRotationNormal   directxmathmatrix.inl:1555
namespace f4m_14027fba0 {
namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

void XMScalarSinCos(float* pSin, float* pCos, float Value);

extern const float DAT_142c48d60;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMIdentityR3;

// src: PC_PDB_2019 0x14027fba0
XMMATRIX XMMatrixRotationNormal(const __m128& NormalAxis, float Angle)
{
    float fSinAngle;
    float fCosAngle;
    XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 C2 = _mm_set_ps1(DAT_142c48d60 - fCosAngle);
    __m128 C1 = _mm_set_ps1(fCosAngle);
    __m128 C0 = _mm_set_ps1(fSinAngle);

    __m128 N0 = _mm_shuffle_ps(NormalAxis, NormalAxis, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 N1 = _mm_shuffle_ps(NormalAxis, NormalAxis, _MM_SHUFFLE(3, 1, 0, 2));

    __m128 V0 = _mm_mul_ps(C2, N0);
    V0 = _mm_mul_ps(V0, N1);

    __m128 R0 = _mm_mul_ps(C2, NormalAxis);
    R0 = _mm_mul_ps(R0, NormalAxis);
    R0 = _mm_add_ps(R0, C1);

    __m128 R1 = _mm_mul_ps(C0, NormalAxis);
    R1 = _mm_add_ps(R1, V0);
    __m128 R2 = _mm_mul_ps(C0, NormalAxis);
    R2 = _mm_sub_ps(V0, R2);

    V0 = _mm_and_ps(R0, DirectX_g_XMMask3);

    __m128 V1 = _mm_shuffle_ps(R1, R2, 0x98);
    V1 = _mm_shuffle_ps(V1, V1, 0x39);
    __m128 V2 = _mm_shuffle_ps(R1, R2, 0x05);
    V2 = _mm_shuffle_ps(V2, V2, 0x88);

    XMMATRIX M;
    M.r[0] = _mm_shuffle_ps(V0, V1, 0x4c);
    M.r[0] = _mm_shuffle_ps(M.r[0], M.r[0], 0x78);
    M.r[1] = _mm_shuffle_ps(V0, V1, 0xed);
    M.r[1] = _mm_shuffle_ps(M.r[1], M.r[1], 0x72);
    M.r[2] = _mm_shuffle_ps(V2, V0, 0xe4);
    M.r[3] = DirectX_g_XMIdentityR3;
    return M;
}
}
}   // namespace f4m_14027fba0

// @f4 0x14027fc80
// hkArrayBase<unsigned char>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14027fc90 {
struct BufferAllocator
{
    virtual void* Allocate(int32_t bytes) = 0;
    virtual void* AllocateBuffer(int32_t& bytes) = 0;
    virtual void Free(void* buffer, int32_t bytes) = 0;
    virtual void* ResizeBuffer(void* buffer, int32_t oldBytes, int32_t& newBytes) = 0;
    virtual void FreeBuffer(void* buffer, int32_t bytes) = 0;
};

struct BufferArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(BufferAllocator* allocator);
};

void BufferArray::hkArrayBase_clearAndDeallocate(BufferAllocator* allocator)
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(data, capacity & 0x3fffffff);
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14027fc90

// @f4 0x14027fce0
// hkArrayBase<int>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14027fcf0 {
struct BufferAllocator
{
    virtual void* Allocate(int32_t bytes) = 0;
    virtual void* AllocateBuffer(int32_t& bytes) = 0;
    virtual void Free(void* buffer, int32_t bytes) = 0;
    virtual void* ResizeBuffer(void* buffer, int32_t oldBytes, int32_t& newBytes) = 0;
    virtual void FreeBuffer(void* buffer, int32_t bytes) = 0;
};

struct IndexArray
{
    uint32_t* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_2(BufferAllocator* allocator);
};

void IndexArray::hkArrayBase_clearAndDeallocate_2(BufferAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        const uint32_t bytes = (capacity & 0x3fffffffu) * sizeof(*data);
        allocator->FreeBuffer(data, static_cast<int32_t>(bytes));
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14027fcf0

// @f4 0x14027fd40
// hkArrayBase<hkGeometry::Triangle>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14027fd50 {
// Empties an hkArray of 16-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

struct Element16
{
    uint64_t first;
    uint64_t second;
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator& allocator);

    Element16* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element16));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14027fd50

// @f4 0x14027fda0
// hkArrayBase<hkVector4f>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14027fdb0 {
// Empties a Havok array of 16-byte elements and gives its buffer back to the allocator (unless the buffer is not
// owned), leaving it with no storage.

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* a_data, int32_t a_numBytes);
};

struct hkVector4
{
	float x, y, z, w;
};

struct hkVector4Array
{
	void hkArrayBase_clearAndDeallocate_4(hkMemoryAllocator* a_allocator);

	hkVector4* data;            // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void hkVector4Array::hkArrayBase_clearAndDeallocate_4(hkMemoryAllocator* a_allocator)
{
	size = 0;
	if (capacityAndFlags >= 0)
		a_allocator->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVector4)));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14027fdb0

// @f4 0x14027fe00
// hkArrayBase<int>::_pushBack   hkarray.inl:274
namespace f4m_14027fe10 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef unsigned int Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_14027fe10

// @f4 0x140280000
// hknpConvexShape::calcAabbNoRadius   hknpconvexshape.inl:106
namespace f4m_140280010 {
class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    hkUint16 getSize() const { return m_size; }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    void calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabbOut) const;

private:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

// src: PC_PDB_2019 0x140280010
void hknpConvexShape::calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabbOut) const
{
    hkAabb bounds;
    bounds.setEmpty();
    const hkcdVertex* vertices = m_vertices.begin();
    const int count = m_vertices.getSize();
    for (int i = 0; i < count; i += 4)
    {
        const hkVector4f col0 = transform.getRotation().getColumn<0>();
        const hkVector4f col1 = transform.getRotation().getColumn<1>();
        const hkVector4f col2 = transform.getRotation().getColumn<2>();
        const hkVector4f p0 = vertices[0];
        const hkVector4f p1 = vertices[1];
        const hkVector4f p2 = vertices[2];
        const hkVector4f p3 = vertices[3];
        vertices += 4;

        hkVector4f v0;
        v0.setMul(p0.getComponent<0>(), col0);
        v0.addMul(p0.getComponent<1>(), col1);
        v0.addMul(p0.getComponent<2>(), col2);
        hkVector4f v1;
        v1.setMul(p1.getComponent<0>(), col0);
        v1.addMul(p1.getComponent<1>(), col1);
        v1.addMul(p1.getComponent<2>(), col2);
        hkVector4f v2;
        v2.setMul(p2.getComponent<0>(), col0);
        v2.addMul(p2.getComponent<1>(), col1);
        v2.addMul(p2.getComponent<2>(), col2);
        hkVector4f v3;
        v3.setMul(p3.getComponent<0>(), col0);
        v3.addMul(p3.getComponent<1>(), col1);
        v3.addMul(p3.getComponent<2>(), col2);
        bounds.includePoint(v0);
        bounds.includePoint(v1);
        bounds.includePoint(v2);
        bounds.includePoint(v3);
    }
    const hkVector4f translation = transform.getTranslation();
    aabbOut.m_min.setAdd(bounds.m_min, translation);
    aabbOut.m_max.setAdd(bounds.m_max, translation);
}
}   // namespace f4m_140280010

// @f4 0x140280260
// hkArray<unsigned char,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140280270 {
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls_140280270 {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern "C" void hkArray_clearAndDeallocate(Cls_140280270* self)
{
    uint32_t cap = self->capacity;
    self->size = 0;
    if (static_cast<int32_t>(cap) >= 0) {
        void* data = self->data;
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&hkContainerHeapAllocator_s_alloc, data, cap & 0x3FFFFFFFU);
    }
    self->data = nullptr;
    self->capacity = 0x80000000U;
}
}   // namespace f4m_140280270

// @f4 0x1402802c0
// hkArray<int,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1402802d0 {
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
void hkArray_clearAndDeallocate_2(ValueBuffer* buffer)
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
}   // namespace f4m_1402802d0

// @f4 0x140280320
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140280330 {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* reallocateBuffer;
    void (*freeBuffer)(HavokAllocator* allocator, void* buffer, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct Plane
{
    float x;
    float y;
    float z;
    float distance;
};

struct PlaneArray
{
    Plane* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_3();
};

void PlaneArray::hkArray_clearAndDeallocate_3()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->dispatch->freeBuffer(allocator, entries,
            (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Plane)));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_140280330

// @f4 0x140280380
// hkArray<hkVector4f,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140280390 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_140280390

// @f4 0x140280610
// hknpShapeCollector::prepareShape   hknpshapecollector.inl:69
namespace f4m_140280620 {
// Prepares the collector's triangle shape prototype from the indexed quad of vertices: sets the
// prototype's vertices and plane, copies the collector's radius, the triangle flag and the parent
// shape's user data onto it, and publishes it with its shape tag.

// src: PDB 1.10.155 (class, member and method names, the layout: a relative array of the element type); a private stand-in until include/ has the class
template <typename T>
struct hkRelArray
{
    __forceinline T* begin() { return (T*)(hkUlong(this) + m_offset); }
    __forceinline const T* begin() const { return (const T*)(hkUlong(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: PDB 1.10.155 (class, base, the assignment, assign and getId; the layout is the base vector); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
public:
    __forceinline void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    __forceinline int getId() const { return getInt24W(); }
};

// src: PDB 1.10.155 (class, bases, members m_flags..m_properties, the layout; the range after m_properties is a gap named by its offset); a private stand-in until include/ has the class
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 (class, base, member m_vertices, the layout; the reserved range is a gap named by its offset); a private stand-in until include/ has the class
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
};

// src: PDB 1.10.155 (class, base, members m_planes, m_faces and m_indices, the layout); a private stand-in until include/ has the class
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // src: PDB 1.10.155 (nested struct Face and its members); a private stand-in until include/ has the type
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and _setVertices); a private stand-in until include/ has the class
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // __forceinline: measured need; the function differs on both unit flag sets without it
    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        // Restrict-qualified, as in this helper's own stand-alone copy; without it that copy differs.
        // __restrict on both pointers: the game's own stand-alone copy of this helper differs without it (measured)
        hkcdVertex* __restrict verts = m_vertices.begin();
        hkVector4f* __restrict planes = m_planes.begin();
        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
        normal.setXYZ_W(normal, -a.dot<3>(normal));
        normal.mul(invNormalLen);
        verts[0].assign(a);
        verts[1].assign(b);
        verts[2].assign(c);
        verts[3].assign(d);
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(3);
        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

// src: PDB 1.10.155 (struct, members m_key and m_size, the layout); a private stand-in until include/ has the type
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;
};

// src: PC_PDB_2019 0x140280620 (function name and parameter)
// src: PDB 1.10.155 (struct, members and layout; the shape tag path and the padding before the shape buffer are gaps named by their offsets)
struct hknpShapeCollector
{
    void prepareShape(int index);

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    unsigned char unknown080[0x110];
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    unsigned char unknown043c[4];
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

void hknpShapeCollector::prepareShape(int index)
{
    if ((m_flags & 0x10) != 0)
    {
        // The shipped SDK writes restrict on local pointers of this kind; without it the text differs (528 vs 556 bytes).
        hknpTriangleShape* __restrict prototype = m_triangleShapePrototype;
        int vertexIndex = index * 4; // Q14: first vertex of the indexed quad, kept for the bytes (556 B with it, 542 B without, writing the index times four at the call; the PDB lists no such local)
        unsigned short triangleFlags = m_trianglesFlags[index]; // Q14: the indexed triangle's flags, kept for the bytes (556 B with it, 553 B without, reading the flags again at each use; the PDB lists no such local)
        prototype->_setVertices(m_vertices[vertexIndex], m_vertices[vertexIndex + 1], m_vertices[vertexIndex + 2], m_vertices[vertexIndex + 3]);
        prototype->m_flags = triangleFlags;
        prototype->m_convexRadius = m_convexRadius;
        prototype->m_userData = m_parentShape->m_userData;
        if ((triangleFlags & 0x1000) == 0)
        {
            hkcdVertex* verts = prototype->m_vertices.begin();
            verts[3] = verts[0];
        }
        m_shapeOut = prototype;
        m_shapeTagOut = m_shapeTags[index];
    }
    else
    {
        m_shapeTagOut = m_shapeTags[0];
    }
}
}   // namespace f4m_140280620

// @f4 0x140280840
// hkArray<int,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_140280850 {
// src: reasoned name unknown; kept as the placeholder.

class hkMemoryAllocator;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
    template <class T>
    static void constructWithCopy(T* destination, int count, const T& value)
    {
        for (int i = 0; i < count; ++i)
            destination[i] = value;
    }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A Havok array of ints: data, size, capacity with flag bits.
struct IntArray140280850 {
    int* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void hkArray_pushBack(const int& e);
};

// Appends one value, growing the storage when it is full.
void IntArray140280850::hkArray_pushBack(const int& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(int));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, e);
    m_size++;
}
}   // namespace f4m_140280850

// @f4 0x1402808a0
// hknpShapeCollector::reset   hknpshapecollector.inl:24
namespace f4m_1402808b0 {
struct Source_1402808b0 {
    __m128 unk00;                
    __m128 unk10;                
    __m128 unk20;                
    __m128 unk30;                
};

struct Local_1402808b0 {
    __m128 value;                
};

struct Object_1402808b0 {
    __m128 unk00;                
    __m128 unk10;                
    __m128 unk20;                
    __m128 unk30;                
    __m128 unk40;                
    uint32_t flags;              
    uint8_t unk54[4];            
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    int32_t unk78;               
    int32_t unk7C;               
    uint8_t unk80[0x100];        
    int32_t unk180;              
    uint8_t unk184[0x28c];       
    uint16_t entries[1];         
};

extern __m128 DAT_143828480;
extern __m128 DAT_143828470;
extern __m128 DAT_143828680;
extern uint8_t DAT_143828620;

bool hkMatrix3f_isApproximatelyEqualSimd(const Source_1402808b0* source, const uint8_t* param, Local_1402808b0* local);

void hknpShapeCollector_reset(Object_1402808b0* object, const Source_1402808b0* source, int count)
{
    object->unk58 = 0;
    (&object->unk70)[0] = 0;
    object->unk78 = -1;
    object->unk7C = 0;

    Local_1402808b0 local;
    Local_1402808b0* localArg = &local;

    object->unk00 = source->unk00;
    object->unk10 = source->unk10;
    object->unk20 = source->unk20;
    __m128 last = source->unk30;
    const uint8_t* param = &DAT_143828620;
    object->unk30 = last;
    __m128 vec4 = DAT_143828480;
    object->unk180 = 0;
    object->flags = 8;
    object->unk40 = vec4;

    __m128 localValue = DAT_143828680;
    local.value = localValue;

    if (hkMatrix3f_isApproximatelyEqualSimd(source, param, localArg))
    {
        object->flags |= 4;
        __m128 diff = _mm_sub_ps(source->unk30, DAT_143828470);
        __m128 absdiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 mask = _mm_cmple_ps(absdiff, DAT_143828680);
        if ((_mm_movemask_ps(mask) & 7) == 7)
            object->flags |= 1;
    }

    uint16_t fill = 0xffff;
    for (int i = 0; i < count; ++i)
        object->entries[i] = fill;
}
}   // namespace f4m_1402808b0

// @f4 0x1429be620
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429be630 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429be630

// @f4 0x1429be640
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429be650 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429be650

// @f4 0x1429be660
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429be670 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429be670

// @f4 0x1429be670
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429be680 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429be680

// @f4 0x1429be690
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429be6a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429be6a0

// @f4 0x1429be6b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429be6c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429be6c0

// @f4 0x1429be6d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429be6e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429be6e0

// @f4 0x1429be6f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429be700 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e1414;
extern "C" float DAT_1458e1418;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e1414 = v;
    DAT_1458e1418 = v;
}
}   // namespace f4m_1429be700

// @f4 0x1429be720
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429be730 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e1404;
extern "C" float DAT_1458e1408;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e1404 = v;
    DAT_1458e1408 = v;
}
}   // namespace f4m_1429be730

// @f4 0x142b61680
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b61690 {
class BSHandleRefObject142b61690 {
public:
    virtual ~BSHandleRefObject142b61690();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61690 {
    BSHandleRefObject142b61690* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61690 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61690()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61690* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61690* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61690

// @f4 0x142b61740
// `NVFlex::convertCompressedMeshShape'::`2'::`dynamic atexit destructor for 'vertexToIndexMap''
namespace f4m_142b61750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e1428;
void BSTScatterTableBase_dtor(void *object);

void convertCompressedMeshShape_2_destroy_vertexToIndexMap() { BSTScatterTableBase_dtor(&DAT_1458e1428); }
}   // namespace f4m_142b61750
