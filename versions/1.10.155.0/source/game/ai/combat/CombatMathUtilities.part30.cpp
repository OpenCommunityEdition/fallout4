#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <cstdint>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <windows.h>
#include <float.h>
#include <math.h>
#include <emmintrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiMatrix3.h"
#include <type_traits>

// @f4 0x1408c4470
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408c4480 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408c4480

// @f4 0x1408c44c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408c44d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408c44d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408c44d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408c44d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1408c44d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1408c44d0** item)
{
    EntryManager1408c44d0* manager = DAT_1458cd0a0;
    Entry1408c44d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408c44d0

// @f4 0x1408c4510
// CombatMathUtilities::Box::Box   combatmathutilities.cpp:54
namespace f4m_1408c4520 {
namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern const __m128 DirectX_g_XMIdentityR2;  // DirectX::g_XMIdentityR2 { 0, 0, 1, 0 }
extern const __m128 DirectX_g_XMNegateX;  // DirectX::g_XMNegateX { -1, 1, 1, 1 }

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

// 3x3 rotation stored as three 16-byte rows (x, y, z, pad).
class NiMatrix3 {
public:
    __m128 entry[3];  // row storage; name inferred

    // Inline copy of NiMatrix3::MakeZRotation (0x140187f70): DirectX::XMMatrixRotationZ(-angle), first three rows.
    void MakeZRotation(float angle) {
        float sinAngle;
        float cosAngle;
        DirectX::XMScalarSinCos(&sinAngle, &cosAngle, -angle);

        // x = cos, y = sin, z = 0, w = 0
        const __m128 row0 = _mm_unpacklo_ps(_mm_set_ss(cosAngle), _mm_set_ss(sinAngle));
        // x = sin, y = cos, z = 0, w = 0, then x = -sin
        __m128 row1 = _mm_shuffle_ps(row0, row0, _MM_SHUFFLE(3, 2, 0, 1));
        row1 = _mm_mul_ps(row1, DirectX_g_XMNegateX);
        const __m128 row2 = DirectX_g_XMIdentityR2;

        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), row0);
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), row1);
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), row2);
    }
};

class BSUtilities {
public:
    static void RotateVector(const NiPoint3&, float, NiPoint3&, unsigned int);
};

extern "C" unsigned int CombatMathUtilities_ShapeT_uiShapeType;

namespace CombatMathUtilities {
    template<class T>
    class ShapeT {
    protected:
        unsigned short uiUnknown00; // meaning unknown
        unsigned char uiUnknown02; // meaning unknown
        unsigned char uiUnknown03; // meaning unknown
    public:
        ShapeT() {
            const unsigned int type = CombatMathUtilities_ShapeT_uiShapeType;
            uiUnknown00 = 0;
            uiUnknown02 = static_cast<unsigned char>(type);
            uiUnknown03 = 0;
        }
    };

    class Box : public ShapeT<Box> {
    public:
        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;

        Box(const NiPoint3&, const NiPoint3&, const NiPoint3&, float);
    };
}

// src: PC_PDB_2019 0x1408c4520
CombatMathUtilities::Box::Box(const NiPoint3& arPoint, const NiPoint3& arMinOffset,
                              const NiPoint3& arMaxOffset, float afRotation)
    : HalfExtents((arMaxOffset - arMinOffset) * 0.5f)
{
    const NiPoint3 midpoint = (arMinOffset + arMaxOffset) * 0.5f;
    BSUtilities::RotateVector(midpoint, -afRotation, Center, 2);
    Center.x += arPoint.x;
    Center.y += arPoint.y;
    Center.z += arPoint.z;

    Orientation.MakeZRotation(afRotation);
}
}   // namespace f4m_1408c4520

// @f4 0x1408c4ba0
// CombatMathUtilities::ShapeCollection::RemoveShapes   combatmathutilities.cpp:1972
namespace f4m_1408c4bb0 {
// src: PC_PDB_2019 0x1408c4bb0
// CombatMathUtilities::ShapeCollection::RemoveShapes removes every shape whose ID matches.

// The removal helper's predicate: bool (const GenericShape&, unsigned short).
// src: PC_PDB_2019 0x140987ec0
typedef bool (*ShapePredicate)(const void* shape, unsigned short shapeID);
extern "C" bool CombatMathUtilities_CheckShapeID(const void* shape, unsigned short shapeID);

// src: PC_PDB_2019 0x140987ec0
extern "C" void RemoveAllEqual_f(void* shapes, const unsigned short* value, const ShapePredicate* predicate);

void CombatMathUtilities_ShapeCollection_RemoveShapes(void* self, unsigned short ausShapeID)
{
    ShapePredicate predicate = &CombatMathUtilities_CheckShapeID;
    void* selfcopy = self;
    RemoveAllEqual_f(selfcopy, &ausShapeID, &predicate);
}
}   // namespace f4m_1408c4bb0

// @f4 0x1408c4bd0
// CombatMathUtilities::ShapeCollection::CheckIntersection   combatmathutilities.cpp:1980
namespace f4m_1408c4be0 {
template <class T>
class CombatFlagsT {
public:
    bool IsBitSet(T aBit) const { return (Flags & aBit) != 0; }

    T Flags;
};

namespace CombatMathUtilities {

class Shape {
public:
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// A shape of any type; 0xA0 bytes, of which this function reads only the Shape header.
class GenericShape : public Shape {
public:
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
};

} // namespace CombatMathUtilities

// Inline storage for N elements; the high bit of the capacity word says the elements are local.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    T* GetData() { return (uiCapacityAndFlag & 0x80000000) ? Local : pHeap; }
    const T* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? Local : pHeap; }

    unsigned int uiCapacityAndFlag;
    union {
        T* pHeap;
        T Local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N> {
public:
    unsigned int GetSize() const { return uiSize; }
    const T& operator[](unsigned int i) const { return this->GetData()[i]; }

    unsigned int uiSize;
};

namespace CombatMathUtilities {

typedef bool (*ShapeIntersectionFunc)(const GenericShape& arShapeA, const Shape& arShapeB);

} // namespace CombatMathUtilities

// The intersection test table, indexed by the two shape types; filled in at runtime (.data bss).
extern CombatMathUtilities::ShapeIntersectionFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

namespace CombatMathUtilities {

class ShapeCollection {
public:
    bool CheckIntersection(const Shape& arShape) const;

    BSTSmallArray<GenericShape, 2> ShapeArray;
};

// src: PC_PDB_2019 0x1408c4be0
bool ShapeCollection::CheckIntersection(const Shape& arShape) const {
    bool bResult = true;
    for (unsigned int i = 0; i < ShapeArray.GetSize() && bResult; ++i) {
        const GenericShape& shape = ShapeArray[i];
        const bool bIntersects = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.ucType][arShape.ucType](shape, arShape);
        bResult = bIntersects != ShapeArray[i].Flags.IsBitSet(1);
    }
    return bResult;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1408c4be0

// @f4 0x1408c4c90
// CombatMathUtilities::ShapeCollection::CheckIntersectionAny   combatmathutilities.cpp:1992
namespace f4m_1408c4ca0 {
struct ConditionQuery {
    uint8_t unk00[2];
    uint8_t type;
};

struct ConditionEntry {
    uint8_t unk00[2];
    uint8_t type;
    uint8_t negate : 1;
    uint8_t unkBits : 7;
    uint8_t unk04[0x9c];
};

typedef bool (*ConditionTest)(ConditionEntry* entry, ConditionQuery* query);
extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionList {
    bool CombatMathUtilities_ShapeCollection_CheckIntersectionAny(ConditionQuery* query);

    ConditionEntry* GetData() { return (capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    ConditionEntry* heap;
    uint8_t unk10[0x138];
    uint32_t count;
};

// Whether any condition (respecting its negate bit) passes for the query.
bool ConditionList::CombatMathUtilities_ShapeCollection_CheckIntersectionAny(ConditionQuery* query) {
    bool result = false;
    for (uint32_t i = 0; i < count; ++i) {
        if (result) {
            break;
        }
        ConditionEntry* entry = &((capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap)[i];
        bool passed = CombatMathUtilities_pCheckIntersectionFunctionArray[entry->type][query->type](entry, query);
        result = passed != ((capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap)[i].negate;
    }
    return result;
}
}   // namespace f4m_1408c4ca0

// @f4 0x1408c4f30
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:108
namespace f4m_1408c4f40 {
void CombatMathUtilities_CalculateIntersection(void* self, void* arg, float* a, float* b);
void QueryPair_1408c4f40(void* self, void* arg) { float a = 0.0f; float b = 0.0f; CombatMathUtilities_CalculateIntersection(self, arg, &a, &b); }
}   // namespace f4m_1408c4f40

// @f4 0x1408c4fd0
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:128
namespace f4m_1408c4fe0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere's centre lies within its radius of the segment.
bool CombatMathUtilities_CheckIntersection(const float* segment, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared(segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1408c4fe0

// @f4 0x1408c5190
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:158
namespace f4m_1408c51a0 {
void CombatMathUtilities_CalculateIntersection_2(void* self, void* arg, float* a, float* b);
void QueryPair_1408c51a0(void* self, void* arg) { float a = 0.0f; float b = 0.0f; CombatMathUtilities_CalculateIntersection_2(self, arg, &a, &b); }
}   // namespace f4m_1408c51a0

// @f4 0x1408c5310
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:200
namespace f4m_1408c5320 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersection_2(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1408c5320

// @f4 0x1408c5350
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:211
namespace f4m_1408c5360 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersection_3(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1408c5360

// @f4 0x1408c5390
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:223
namespace f4m_1408c53a0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_2(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_4(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_2(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace f4m_1408c53a0

// @f4 0x1408c55b0
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:291
namespace f4m_1408c55c0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_5(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_7(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_5(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1408c55c0

// @f4 0x1408c5df0
// CombatMathUtilities::CalculateDistanceSquared   combatmathutilities.cpp:551
namespace f4m_1408c5e00 {
// 0x1408c5e00

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 r; r.x = x - rhs.x; r.y = y - rhs.y; r.z = z - rhs.z; return r;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

struct LineSegment {
    NiPoint3 start;
    NiPoint3 delta;
    float lenSq;
};

extern "C" float CombatMathUtilities_CalculateDistanceSquared(const LineSegment& seg, const NiPoint3& pt) {
    NiPoint3 diff = pt - seg.start;
    float dot = seg.delta.Dot(diff);
    if (!(dot > 0.0f)) {
        return (seg.start - pt).SqrLength();
    }
    if (dot >= seg.lenSq) {
        return ((seg.start + seg.delta) - pt).SqrLength();
    }
    float distSq = diff.SqrLength() - (dot * dot) / seg.lenSq;
    if (!(distSq > 0.0f)) return 0.0f;
    return distSq;
}
}   // namespace f4m_1408c5e00

// @f4 0x1408c6de0
// CombatMathUtilities::CalculateDistanceSquared   combatmathutilities.cpp:767
namespace f4m_1408c6df0 {
struct BoundsAABB {
    int type;
    float min[3];
    float max[3];
};

inline float AxisSqrDistance(float value, const float& lo, const float& hi)
{
    if (!(value >= lo))
        return (lo - value) * (lo - value);
    if (value > hi)
        return (value - hi) * (value - hi);
    return 0.0f;
}

// src: reasoned name (squared distance from a point to an axis-aligned box)
float BoundsAABB_SqrDistanceToPoint(const BoundsAABB* box, const float* point)
{
    float sum = AxisSqrDistance(point[0], box->min[0], box->max[0]);
    sum += AxisSqrDistance(point[1], box->min[1], box->max[1]);
    sum += AxisSqrDistance(point[2], box->min[2], box->max[2]);
    return sum;
}
}   // namespace f4m_1408c6df0

// @f4 0x1408c6e90
// CombatMathUtilities::CalculateDistanceSquared   combatmathutilities.cpp:779
namespace f4m_1408c6ea0 {
struct Point_1408c6ea0
{
    float x, y, z;
};

// An axis-aligned box.
struct Box_1408c6ea0
{
    float CombatMathUtilities_CalculateDistanceSquared_7(const Box_1408c6ea0& other) const;

    uint32_t        unk00;
    Point_1408c6ea0 min; // 0x04
    Point_1408c6ea0 max; // 0x10
};

// The squared distance between this box and the other; zero when they touch or overlap.
float Box_1408c6ea0::CombatMathUtilities_CalculateDistanceSquared_7(const Box_1408c6ea0& other) const
{
    float total;
    float gapSquared;
    if (!(max.x >= other.min.x))
    {
        float gap = other.min.x - max.x;
        total = gap * gap;
    }
    else if (min.x > other.max.x)
    {
        float gap = min.x - other.max.x;
        total = gap * gap;
    }
    else
    {
        total = 0.0f;
    }
    if (!(max.y >= other.min.y))
    {
        float gap = other.min.y - max.y;
        gapSquared = gap * gap;
    }
    else if (min.y > other.max.y)
    {
        float gap = min.y - other.max.y;
        gapSquared = gap * gap;
    }
    else
    {
        gapSquared = 0.0f;
    }
    total += gapSquared;
    if (!(max.z >= other.min.z))
    {
        float gap = other.min.z - max.z;
        gapSquared = gap * gap;
    }
    else if (min.z > other.max.z)
    {
        float gap = min.z - other.max.z;
        gapSquared = gap * gap;
    }
    else
    {
        gapSquared = 0.0f;
    }
    return gapSquared + total;
}
}   // namespace f4m_1408c6ea0

// @f4 0x1408c7090
// CombatMathUtilities::CalculateDistanceSquared   combatmathutilities.cpp:802
namespace f4m_1408c70a0 {
struct NiPoint3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	NiPoint3 operator-(const NiPoint3& a_rhs) const
	{
		NiPoint3 result;
		result.x = x - a_rhs.x;
		result.y = y - a_rhs.y;
		result.z = z - a_rhs.z;
		return result;
	}

	float SqrLength() const { return x * x + y * y + z * z; }
};

class PositionSource
{
public:
	void CombatMathUtilities_CalculateClosestPoint(const NiPoint3& a_reference, NiPoint3& a_position);
	float CombatMathUtilities_CalculateDistanceSquared_8(const NiPoint3& a_point);
};

float PositionSource::CombatMathUtilities_CalculateDistanceSquared_8(const NiPoint3& a_point)
{
	NiPoint3 position;
	CombatMathUtilities_CalculateClosestPoint(a_point, position);
	return (position - a_point).SqrLength();
}
}   // namespace f4m_1408c70a0

// @f4 0x1408c7190
// CombatMathUtilities::CalculateXYDistanceSquared   combatmathutilities.cpp:836
namespace f4m_1408c71a0 {
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

static __forceinline float XYDistSq(const NiPoint3& a, const NiPoint3& b) {
    float fX = a.x - b.x;
    float fY = a.y - b.y;
    return fX * fX + fY * fY;
}

// src: PC_PDB_2019 0x1408c71a0
float CalculateXYDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint) {
    float fDX = arPoint.x - arSegment.Start.x;
    float fDY = arPoint.y - arSegment.Start.y;
    float fDot = fDY * arSegment.Vector.y;
    fDot += fDX * arSegment.Vector.x;
    if (!(fDot > 0.0f))
        return XYDistSq(arSegment.Start, arPoint);
    float fLen = arSegment.Vector.x * arSegment.Vector.x + arSegment.Vector.y * arSegment.Vector.y;
    if (fDot >= fLen) {
        NiPoint3 kEnd;
        kEnd.x = arSegment.Start.x + arSegment.Vector.x;
        kEnd.y = arSegment.Start.y + arSegment.Vector.y;
        kEnd.z = arSegment.Start.z + arSegment.Vector.z;
        return XYDistSq(kEnd, arPoint);
    }
    float fResult = (fDX * fDX + fDY * fDY) - (fDot * fDot) / fLen;
    if (fResult > 0.0f)
        return fResult;
    return 0.0f;
}
}
}   // namespace f4m_1408c71a0

// @f4 0x1408c7570
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:901
namespace f4m_1408c7580 {
// CombatMathUtilities_CalculateIntersection_3: ray / plane intersection, writes the ray parameter on a hit.

struct Point3_1408c7580
{
    float x;
    float y;
    float z;

    float Dot(const Point3_1408c7580& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Plane_1408c7580
{
    Point3_1408c7580 normal;
    float d;
};

struct Ray_1408c7580
{
    Point3_1408c7580 origin;
    Point3_1408c7580 dir;

    bool CombatMathUtilities_CalculateIntersection_3(const Plane_1408c7580* plane, float* t) const;
};
bool Ray_1408c7580::CombatMathUtilities_CalculateIntersection_3(const Plane_1408c7580* plane, float* t) const
{
    float denom = plane->normal.Dot(dir);
    if ((denom < 0.0f ? -denom : denom) > 0.0f) {
        *t = -((plane->normal.Dot(origin) - plane->d) / denom);
        return true;
    }
    return false;
}
}   // namespace f4m_1408c7580

// @f4 0x1408c7600
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:923
namespace f4m_1408c7610 {
// CombatMathUtilities_CalculateIntersection_4: ray / plane intersection, accepts hits before the ray end (t < 1).

struct Point3_1408c7610
{
    float x;
    float y;
    float z;

    float Dot(const Point3_1408c7610& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Plane_1408c7610
{
    Point3_1408c7610 normal;
    float d;
};

struct Ray_1408c7610
{
    Point3_1408c7610 origin;
    Point3_1408c7610 dir;

    bool CombatMathUtilities_CalculateIntersection_4(const Plane_1408c7610* plane, float* t) const;
};
bool Ray_1408c7610::CombatMathUtilities_CalculateIntersection_4(const Plane_1408c7610* plane, float* t) const
{
    float denom = plane->normal.Dot(dir);
    if ((denom < 0.0f ? -denom : denom) > 0.0f) {
        float hit = -((plane->normal.Dot(origin) - plane->d) / denom);
        if (!(hit >= 1.0f)) {
            *t = hit;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1408c7610

// @f4 0x1408c89f0
// CombatMathUtilities::CalculateClosestPosition2D   combatmathutilities.cpp:1333
namespace f4m_1408c8a00 {
struct Point2 {
    float x;
    float y;

    float Dot(const Point2& other) const { return x * other.x + y * other.y; }
    float SqrLength() const { return x * x + y * y; }
};

// A 2D segment: start point, then the direction to its end point.
struct Segment2 {
    Point2 start;
    float unk08;
    Point2 direction;
};

// Projects a point onto the segment and returns the clamped parameter in [0, 1].
float CombatMathUtilities_CalculateClosestPosition2D(const Segment2* segment, const Point2* point)
{
    Point2 offset;
    offset.x = point->x - segment->start.x;
    offset.y = point->y - segment->start.y;
    float dot = segment->direction.Dot(offset);
    float lengthSquared = segment->direction.SqrLength();
    if (dot > 0.0f) {
        if (dot >= lengthSquared)
            return 1.0f;
        return dot / lengthSquared;
    }
    return 0.0f;
}
}   // namespace f4m_1408c8a00

// @f4 0x1408c8ec0
// CombatMathUtilities::CreateMovingCapsule   combatmathutilities.cpp:1413
namespace f4m_1408c8ed0 {
// src: PC_PDB_2019 0x1408c8ed0

extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_3;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& rhs) { x = rhs.x; y = rhs.y; z = rhs.z; return *this; }
};
extern const NiPoint3 NiPoint3_ZERO;
class Actor;

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;
    LineSegment() : Point(NiPoint3_ZERO), Direction(NiPoint3_ZERO), fLengthSquared(0.0f) {}
};

class Shape {
public:
    enum { FLAG_MOVED = 2 };
    uint16_t usUnk00;
    uint8_t ucType;
    uint8_t ucFlags;
    Shape() {}
    explicit Shape(uint8_t aType) : usUnk00(0), ucType(aType), ucFlags(0) {}
};

template <class T> struct ShapeTypeID;

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() : Shape(ShapeTypeID<Derived>::Get()) {}
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
    Capsule() : fRadius(0.0f) {}
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
    SweptShape(const T& arShape, const NiPoint3& arTranslation) : mShape(arShape) {
        Translation = arTranslation;
        this->ucFlags |= Shape::FLAG_MOVED;
    }
};

template <> struct ShapeTypeID<Capsule> { static uint8_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct ShapeTypeID<SweptShape<Capsule> > { static uint8_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };

void CreateCapsule(Actor* apActor, Capsule& arCapsule, float afRadius);

void CreateMovingCapsule(Actor* apActor, const NiPoint3& arVector, SweptShape<Capsule>& arMovingCapsule)
{
    Capsule actorCapsule;
    CreateCapsule(apActor, actorCapsule, 0.0f);
    arMovingCapsule = SweptShape<Capsule>(actorCapsule, arVector);
}

}
}   // namespace f4m_1408c8ed0

// @f4 0x1408c9ca0
// CombatMathUtilities::Save   combatmathutilities.cpp:2261
namespace f4m_1408c9cb0 {
// src: PC_PDB_2019 0x1408c9cb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0 and for unsigned short 0x140043f70, SaveSimpleData<unsigned int> 0x140041a70
// and <unsigned short> 0x140041a20)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

namespace CombatMathUtilities
{
    // src: PDB 1.10.155 (members, QValid, QType, QID, QFlags), as the game's own copies of the accessors read them
    // (0x1409b3290, 0x140879df0, 0x1401bb250)
    class Shape
    {
    public:
        bool QValid() const { return ucType < 0xFF; }
        unsigned char QType() const { return ucType; }
        unsigned short QID() const { return usID; }
        const CombatFlagsT<char>& QFlags() const { return Flags; }

    private:
        unsigned short usID;
        unsigned char ucType;
        CombatFlagsT<char> Flags;
    };

    // src: PDB 1.10.155 (members; the size, 0x40)
    struct ShapeData
    {
        unsigned int uiShapeTypeID;
        uint8_t unknown004[0x24];
        void (*pSaveFunction)(BGSSaveGameBuffer*, const Shape&);
        uint8_t unknown030[0x10];
    };

    void Save(BGSSaveGameBuffer* apSaveGameBuffer, const Shape& arShape);
}

// CombatMathUtilities::pShapeDataArray (src: PDB 1.10.155), the table of shape kinds by type, not named in the shared
// map
extern CombatMathUtilities::ShapeData* CombatMathUtilities_pShapeDataArray;

// Saves the shape's kind (an id that stays valid across versions, or all bits set for an invalid shape) and, for a
// valid shape, its id, its flags and then its own data through its kind's save function. The metadata argument is
// unused by these writes and the game's code shows no value for it: written 0.
void CombatMathUtilities::Save(BGSSaveGameBuffer* apSaveGameBuffer, const Shape& arShape)
{
    unsigned int uishapeTypeID = arShape.QValid() ? CombatMathUtilities_pShapeDataArray[arShape.QType()].uiShapeTypeID : 0xFFFFFFFF;
    apSaveGameBuffer->SaveData(&uishapeTypeID, sizeof(uishapeTypeID), 0);
    if (uishapeTypeID != 0xFFFFFFFF)
    {
        unsigned short usshapeID = arShape.QID();
        apSaveGameBuffer->SaveData(&usshapeID, sizeof(usshapeID), 0);
        arShape.QFlags().SaveGame(apSaveGameBuffer);
        CombatMathUtilities_pShapeDataArray[arShape.QType()].pSaveFunction(apSaveGameBuffer, arShape);
    }
}
}   // namespace f4m_1408c9cb0

// @f4 0x1408c9d70
// CombatMathUtilities::Load   combatmathutilities.cpp:2285
namespace f4m_1408c9d80 {
extern "C"
{
    extern unsigned int uiShapeTypeCounter_f;      // uiShapeTypeCounter
    extern unsigned __int64 CombatMathUtilities_pShapeDataArray;  // pShapeDataArray
}

struct BGSLoadGameBuffer;

struct CombatFlagsT  // src: PDB 1.10.155
{
    unsigned char value;
};

struct Shape  // src: PDB 1.10.155
{
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT Flags;
};

typedef void(__fastcall* ShapeLoadFunction)(BGSLoadGameBuffer*, Shape&);

struct ShapeData  // src: PDB 1.10.155
{
    unsigned int uiShapeTypeID;
    unsigned char padding[0x2C];
    ShapeLoadFunction pLoadFunction;
    unsigned char padding2[8];
};

extern "C"
{
    void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize);
    void CombatFlagsT_LoadGame(CombatFlagsT* apFlags, BGSLoadGameBuffer* apBuffer);
}

// CombatMathUtilities::Load  // src: PC_PDB_2019 0x1408c9d80
void CombatMathUtilities_Load(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape)
{
    unsigned int uishapeTypeID = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uishapeTypeID, sizeof(uishapeTypeID), sizeof(uishapeTypeID));

    if (uishapeTypeID != 0xFFFFFFFFu)
    {
        unsigned int typeIndex = 0;
        unsigned int i = 0;
        if (uiShapeTypeCounter_f != 0)
        {
            ShapeData* pShapeData = (ShapeData*)CombatMathUtilities_pShapeDataArray;
            for (; i < uiShapeTypeCounter_f; ++i)
            {
                if (pShapeData->uiShapeTypeID == uishapeTypeID)
                {
                    typeIndex = i;
                    break;
                }
                ++pShapeData;
            }
        }
        arShape.ucType = (unsigned char)typeIndex;

        unsigned short usshapeID = 0;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &usshapeID, sizeof(usshapeID), sizeof(usshapeID));
        arShape.usID = usshapeID;

        CombatFlagsT_LoadGame(&arShape.Flags, apLoadGameBuffer);

        ShapeData* pShapeData = (ShapeData*)CombatMathUtilities_pShapeDataArray;
        pShapeData[arShape.ucType].pLoadFunction(apLoadGameBuffer, arShape);
    }
    else
    {
        arShape.ucType = 0xFF;
        return;
    }
}
}   // namespace f4m_1408c9d80

// @f4 0x1408c9e50
// CombatMathUtilities::Save   combatmathutilities.cpp:2314
namespace f4m_1408c9e60 {
// A growable list of 160-byte entries. Two entries are stored inline at 0x08;
// the high bit of flags marks a heap block instead.  src: reasoned name
struct Entry {
    uint16_t formId;     // 0x00
    uint8_t  typeIndex;  // 0x02
    uint8_t  unk03;      // 0x03
    uint32_t unk04;      // 0x04
    uint32_t unk08;      // 0x08
    uint32_t unk0C;      // 0x0C
    uint32_t unk10;      // 0x10
    uint32_t unk14;      // 0x14
    uint32_t unk18;      // 0x18
    uint32_t unk1C;      // 0x1C
    uint32_t unk20;      // 0x20
    uint32_t unk24;      // 0x24
    uint32_t unk28;      // 0x28
    uint32_t unk2C;      // 0x2C
    uint32_t unk30;      // 0x30
    uint32_t unk34;      // 0x34
    uint32_t unk38;      // 0x38
    uint32_t unk3C;      // 0x3C
    uint32_t unk40;      // 0x40
    uint32_t unk44;      // 0x44
    uint32_t unk48;      // 0x48
    uint32_t unk4C;      // 0x4C
    uint32_t unk50;      // 0x50
    uint32_t unk54;      // 0x54
    uint32_t unk58;      // 0x58
    uint32_t unk5C;      // 0x5C
    uint32_t unk60;      // 0x60
    uint32_t unk64;      // 0x64
    uint32_t unk68;      // 0x68
    uint32_t unk6C;      // 0x6C
    uint32_t unk70;      // 0x70
    uint32_t unk74;      // 0x74
    uint32_t unk78;      // 0x78
    uint32_t unk7C;      // 0x7C
    uint32_t unk80;      // 0x80
    uint32_t unk84;      // 0x84
    uint32_t unk88;      // 0x88
    uint32_t unk8C;      // 0x8C
    uint32_t unk90;      // 0x90
    uint32_t unk94;      // 0x94
    uint32_t unk98;      // 0x98
    uint32_t unk9C;      // 0x9C
};

class EntryList {
public:
    Entry* Get(uint32_t index) {
        Entry* items = inlineItems;
        if (!(flags & 0x80000000u))
            items = heapItems;
        return &items[index];
    }

    uint32_t flags;                 // 0x00
    uint32_t unk04;                 // 0x04
    union {
        Entry* heapItems;           // 0x08
        Entry inlineItems[2];       // 0x08
    };
    uint32_t count;                 // 0x148
};

extern void BGSSaveGameBuffer_SaveVariableSizedValue(void* writer, uint32_t value);
extern void CombatMathUtilities_Save(void* writer, Entry* entry);

void CombatMathUtilities_Save_2(void* writer, EntryList* list) {
    BGSSaveGameBuffer_SaveVariableSizedValue(writer, list->count);
    for (uint32_t index = 0; index < list->count; index++) {
        Entry* entry = list->Get(index);
        CombatMathUtilities_Save(writer, entry);
    }
}
}   // namespace f4m_1408c9e60

// @f4 0x1408c9ed0
// CombatMathUtilities::Load   combatmathutilities.cpp:2325
namespace f4m_1408c9ee0 {
// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadVariableSizedValue)
class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d0ef30[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown1408c9ee0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

namespace CombatMathUtilities {

// The common head of every combat shape.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint16_t usID;
    uint8_t ucType;
    int8_t Flags;
};

// Storage big enough for any shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class __declspec(align(16)) GenericShape {
public:
    GenericShape() { GetShape().ucType = 0xff; }

    Shape& GetShape() { return *reinterpret_cast<Shape*>(pBuffer); }

    uint8_t pBuffer[160];
};

// A BSTSmallArray<GenericShape, 2>.
class Unknown1408c9ee0Array {
public:
    GenericShape* Data()
    {
        if (allocator.capacityAndFlag & 0x80000000) {
            return reinterpret_cast<GenericShape*>(&local);
        }
        return static_cast<GenericShape*>(heap);
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[320];
    };
    BSTArrayBase base;
};

// A set of combat shapes.  src: PC_PDB_2019 CombatMathUtilities::ShapeCollection
class ShapeCollection {
public:
    Unknown1408c9ee0Array ShapeArray;
};

void Load(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape);
void Load(BGSLoadGameBuffer* apLoadGameBuffer, ShapeCollection& arShapeCollection);

// Reads the shapes of a collection from a save game.  src: PC_PDB_2019 0x1408c9ee0
void Load(BGSLoadGameBuffer* apLoadGameBuffer, ShapeCollection& arShapeCollection)
{
    arShapeCollection.ShapeArray.Clear();
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < count; ++i) {
        GenericShape shape;
        Load(apLoadGameBuffer, shape.GetShape());
        Unknown1408c9ee0Array& shapes = arShapeCollection.ShapeArray;
        Unknown1408c9ee0Functor functor;
        functor.vtable = DAT_142d0ef30;
        functor.allocator = &shapes.allocator;
        uint32_t index = shapes.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), shapes.allocator.capacityAndFlag & 0x7fffffff, sizeof(GenericShape));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&shapes.Data()[index]) GenericShape(shape);
        }
    }
}

}
}   // namespace f4m_1408c9ee0

// @f4 0x1408ca340
// CombatMathUtilities::Shutdown   combatmathutilities.cpp:2206
namespace f4m_1408ca350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern uint32_t uiShapeTypeCounter_f;
extern void* CombatMathUtilities_pShapeDataArray;
extern void* CombatMathUtilities_pCheckIntersectionFunctionArray;
extern void* CombatMathUtilities_pCalculateDistanceFunctionArray;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void CombatMathUtilities_Shutdown()
{
    uint32_t i = 0;
    if (i < uiShapeTypeCounter_f)
    {
        do
        {
            void* value = ((void**)CombatMathUtilities_pCheckIntersectionFunctionArray)[i];
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
            void* value2 = ((void**)CombatMathUtilities_pCalculateDistanceFunctionArray)[i];
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
            ++i;
        } while (i < uiShapeTypeCounter_f);
    }
    void* value3 = CombatMathUtilities_pCheckIntersectionFunctionArray;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
    void* value4 = CombatMathUtilities_pCalculateDistanceFunctionArray;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value4, 0);
    void* value5 = CombatMathUtilities_pShapeDataArray;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
}
}   // namespace f4m_1408ca350

// @f4 0x1408cc170
// CombatMathUtilities::UpdateSimplex   combatmathutilities.cpp:1726
namespace f4m_1408cc180 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 Cross(const NiPoint3& other) const {
        return NiPoint3(y * other.z - z * other.y,
                        z * other.x - x * other.z,
                        x * other.y - y * other.x);
    }

    float Dot(const NiPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct SimplexStorage {
    unsigned capacityAndLocal;
    union {
        NiPoint3* heap;
        unsigned char localStorage[4 * sizeof(NiPoint3)];
    };
};

struct Simplex : SimplexStorage, BSTArrayBase {
    NiPoint3& operator[](unsigned i) {
        return (capacityAndLocal >> 31 ? reinterpret_cast<NiPoint3*>(localStorage) : heap)[i];
    }
};

extern void BSTArray_Remove(Simplex* simplex, unsigned first, unsigned count);

bool CombatMathUtilities_UpdateSimplex(Simplex* simplex, NiPoint3& direction)
{
    bool containsOrigin = false;
    const NiPoint3 a = (*simplex)[simplex->size - 1];
    const NiPoint3 ao = -a;

    if (simplex->size == 4) {
        const NiPoint3& b = (*simplex)[2];
        const NiPoint3& c = (*simplex)[1];
        const NiPoint3& d = (*simplex)[0];
        const NiPoint3 ab = b - a;
        const NiPoint3 ac = c - a;
        const NiPoint3 ad = d - a;
        const NiPoint3 abc = ab.Cross(ac);
        const NiPoint3 acd = ac.Cross(ad);
        const NiPoint3 adb = ad.Cross(ab);

        bool outsideABC = abc.Dot(ao) > 0.0f;
        bool outsideACD = acd.Dot(ao) > 0.0f;
        bool outsideADB = adb.Dot(ao) > 0.0f;

        if (!outsideABC && !outsideACD && !outsideADB) {
            containsOrigin = true;
        } else if (outsideABC) {
            BSTArray_Remove(simplex, 0, 1);
            direction = abc;
            containsOrigin = CombatMathUtilities_UpdateSimplex(simplex, direction);
        } else if (outsideACD) {
            BSTArray_Remove(simplex, 2, 1);
            direction = acd;
            containsOrigin = CombatMathUtilities_UpdateSimplex(simplex, direction);
        } else if (outsideADB) {
            BSTArray_Remove(simplex, 1, 1);
            direction = adb;
            containsOrigin = CombatMathUtilities_UpdateSimplex(simplex, direction);
        }
    } else if (simplex->size == 3) {
        const NiPoint3& b = (*simplex)[1];
        const NiPoint3& c = (*simplex)[0];
        const NiPoint3 ab = b - a;
        const NiPoint3 ac = c - a;
        const NiPoint3 abc = ab.Cross(ac);

        if (abc.Cross(ac).Dot(ao) > 0.0f) {
            if (ac.Dot(ao) > 0.0f) {
                BSTArray_Remove(simplex, 1, 1);
                direction = ac.Cross(ao).Cross(ac);
            } else if (ab.Dot(ao) > 0.0f) {
                BSTArray_Remove(simplex, 0, 1);
                direction = ab.Cross(ao).Cross(ab);
            } else {
                BSTArray_Remove(simplex, 0, 2);
                direction = ao;
            }
        } else if (ab.Cross(abc).Dot(ao) > 0.0f) {
            if (ab.Dot(ao) > 0.0f) {
                BSTArray_Remove(simplex, 0, 1);
                direction = ab.Cross(ao).Cross(ab);
            } else {
                BSTArray_Remove(simplex, 0, 2);
                direction = ao;
            }
        } else if (abc.Dot(ao) > 0.0f) {
            direction = abc;
        } else {
            NiPoint3& first = (*simplex)[1];
            NiPoint3& second = (*simplex)[0];
            NiPoint3 temp;
            temp = first;
            first = second;
            second = temp;
            direction = -abc;
        }
    } else {
        const NiPoint3 ab = (*simplex)[0] - a;
        if (ab.Dot(ao) > 0.0f) {
            direction = ab.Cross(ao).Cross(ab);
        } else {
            BSTArray_Remove(simplex, 0, 1);
            direction = ao;
        }
    }
    return containsOrigin;
}
}   // namespace f4m_1408cc180

// @f4 0x1408cd240
// CombatMathUtilities::CheckShapeID   combatmathutilities.cpp:1967
namespace f4m_1408cd250 {
// Same code as 0x14123bb80 (matched). Original name unknown.

struct UnkObject_1408cd250 {
    uint16_t unk00;
};

bool CombatMathUtilities_CheckShapeID_2(UnkObject_1408cd250* obj, uint16_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace f4m_1408cd250

// @f4 0x1408ce2d0
// <lambda_4977c004fb1266e683ef58edddf85743>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408ce2e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_4977c004_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408ce2e0

// @f4 0x1408ce350
// <lambda_847248821f5e5d2240f2dfe7c0fc03c4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408ce360 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_84724882_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408ce360

// @f4 0x1408ce3e0
// <lambda_52645c70561620ccb3bfc756587d2122>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408ce3f0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_52645c70_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408ce3f0

// @f4 0x1408ce400
// <lambda_52645c70561620ccb3bfc756587d2122>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408ce410 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_52645c70(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408ce410

// @f4 0x1408ce450
// <lambda_026cca66957ae890b73344b63cb825e3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408ce460 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408ce460 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408ce460 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408ce460* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1408ce460* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_026cca66_op_call(void* context, Entry1408ce460** item)
{
    EntryManager1408ce460* manager = DAT_1438ccfd0;
    Entry1408ce460* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408ce460

// @f4 0x1408ce4a0
// <lambda_026cca66957ae890b73344b63cb825e3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408ce4b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_026cca66(ManagedObject* const& object)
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
}   // namespace f4m_1408ce4b0

// @f4 0x1408ce500
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.h:321
namespace f4m_1408ce510 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_2C {
    char bytes[0xa0];

    BlockA0_2C* CombatMathUtilities_GenericShape_ctor(const void* source);
};

// Copies 0x2c bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_2C* BlockA0_2C::CombatMathUtilities_GenericShape_ctor(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x2c);
    return this;
}
}   // namespace f4m_1408ce510

// @f4 0x1408ce530
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >   combatmathutilities.h:321
namespace f4m_1408ce540 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_80 {
    char bytes[0xa0];

    BlockA0_80* CombatMathUtilities_GenericShape_ctor_2(const void* source);
};

// Copies 0x80 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_80* BlockA0_80::CombatMathUtilities_GenericShape_ctor_2(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x80);
    return this;
}
}   // namespace f4m_1408ce540

// @f4 0x1408ce560
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >   combatmathutilities.h:321
namespace f4m_1408ce570 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_34 {
    char bytes[0xa0];

    BlockA0_34* CombatMathUtilities_GenericShape_ctor_3(const void* source);
};

// Copies 0x34 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_34* BlockA0_34::CombatMathUtilities_GenericShape_ctor_3(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x34);
    return this;
}
}   // namespace f4m_1408ce570

// @f4 0x1408ce590
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >   combatmathutilities.h:321
namespace f4m_1408ce5a0 {
// src: reasoned name. A 0xa0-byte record whose first 0x38 bytes are copied from a smaller source.
struct BlockA0 {
    char bytes[0xa0];

    BlockA0* CombatMathUtilities_GenericShape_ctor_4(const void* source);
};

// Copies 0x38 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0* BlockA0::CombatMathUtilities_GenericShape_ctor_4(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x38);
    return this;
}
}   // namespace f4m_1408ce5a0

// @f4 0x1408ce5c0
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >   combatmathutilities.h:321
namespace f4m_1408ce5d0 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_30 {
    char bytes[0xa0];

    BlockA0_30* CombatMathUtilities_GenericShape_ctor_5(const void* source);
};

// Copies 0x30 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_30* BlockA0_30::CombatMathUtilities_GenericShape_ctor_5(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x30);
    return this;
}
}   // namespace f4m_1408ce5d0

// @f4 0x1408ce5f0
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >   combatmathutilities.h:321
namespace f4m_1408ce600 {
void* CombatMathUtilities_GenericShape_ctor_6(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x20);
    return destination;
}
}   // namespace f4m_1408ce600

// @f4 0x1408ce620
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >   combatmathutilities.h:321
namespace f4m_1408ce630 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_24 {
    char bytes[0xa0];

    BlockA0_24* CombatMathUtilities_GenericShape_ctor_7(const void* source);
};

// Copies 0x24 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_24* BlockA0_24::CombatMathUtilities_GenericShape_ctor_7(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x24);
    return this;
}
}   // namespace f4m_1408ce630

// @f4 0x1408ce650
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::AABB>   combatmathutilities.h:321
namespace f4m_1408ce660 {
// src: reasoned name. A 0xa0-byte record whose first 0x1c bytes are copied from a smaller source.
struct BlockA0_1C {
    char bytes[0xa0];

    BlockA0_1C* CombatMathUtilities_GenericShape_ctor_8(const void* source);
};

// Copies 0x1c bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_1C* BlockA0_1C::CombatMathUtilities_GenericShape_ctor_8(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x1c);
    return this;
}
}   // namespace f4m_1408ce660

// @f4 0x1408ce680
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::Capsule>   combatmathutilities.h:321
namespace f4m_1408ce690 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_24 {
    char bytes[0xa0];

    BlockA0_24* CombatMathUtilities_GenericShape_ctor_9(const void* source);
};

// Copies 0x24 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_24* BlockA0_24::CombatMathUtilities_GenericShape_ctor_9(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x24);
    return this;
}
}   // namespace f4m_1408ce690

// @f4 0x1408ce6b0
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::HalfSpace>   combatmathutilities.h:321
namespace f4m_1408ce6c0 {
// src: reasoned name. A 0xa0-byte record whose first 0x20 bytes are copied from a smaller source.
struct BlockA0_20 {
    char bytes[0xa0];

    BlockA0_20* CombatMathUtilities_GenericShape_ctor_10(const void* source);
};

// Copies 0x20 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_20* BlockA0_20::CombatMathUtilities_GenericShape_ctor_10(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x20);
    return this;
}
}   // namespace f4m_1408ce6c0

// @f4 0x1408ce6e0
// CombatMathUtilities::GenericShape::GenericShape<CombatMathUtilities::Point>   combatmathutilities.h:321
namespace f4m_1408ce6f0 {
// src: reasoned name. A 0xa0-byte record whose first 0x10 bytes are copied from a smaller source.
struct BlockA0_10 {
    char bytes[0xa0];

    BlockA0_10* CombatMathUtilities_GenericShape_ctor_11(const void* source);
};

// Copies 0x10 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_10* BlockA0_10::CombatMathUtilities_GenericShape_ctor_11(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x10);
    return this;
}
}   // namespace f4m_1408ce6f0

// @f4 0x14091d030
// CombatMathUtilities::CalculateLineIntersection<CombatMathUtilities::AABB>   combatmathutilities.cpp:2026
namespace f4m_14091d040 {
namespace CombatMathUtilities {
class Shape;
class AABB;
class Line;
}

// Clips the range of a line, given as fractions of its direction, to a box; false when nothing is left.
bool CombatMathUtilities_CalculateIntersectionInternal(const CombatMathUtilities::Line& line, const CombatMathUtilities::AABB& box, float& entry, float& exit);

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeT>
bool CalculateIntersection(const Line& line, const Shape& shape, float& entry, float& exit);

// src: reasoned name (the shape table's line entry of AABB; for HalfSpace the table holds CalculateIntersection)
template <>
bool CalculateIntersection<AABB>(const Line& line, const Shape& shape, float& entry, float& exit)
{
    entry = -FLT_MAX;
    exit = FLT_MAX;
    return CombatMathUtilities_CalculateIntersectionInternal(line, static_cast<const AABB&>(shape), entry, exit);
}

}
}   // namespace f4m_14091d040

// @f4 0x14091d2a0
// CombatMathUtilities::CalculateSegmentIntersection<CombatMathUtilities::AABB>   combatmathutilities.cpp:2038
namespace f4m_14091d2b0 {
namespace CombatMathUtilities {
class Shape;
class AABB;

class Line
{
public:
    NiPoint3 origin;
    NiPoint3 direction;
};

class LineSegment : public Line
{
public:
    float lengthSquared;
};
}

// Clips the range of a line, given as fractions of its direction, to a box; false when nothing is left.
bool CombatMathUtilities_CalculateIntersectionInternal(const CombatMathUtilities::Line& line, const CombatMathUtilities::AABB& box, float& entry, float& exit);

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeT>
bool CalculateIntersection(const LineSegment& segment, const Shape& shape, float& entry, float& exit);

// src: reasoned name (the shape table's line segment entry of AABB; for HalfSpace the table holds CalculateIntersection)
template <>
bool CalculateIntersection<AABB>(const LineSegment& segment, const Shape& shape, float& entry, float& exit)
{
    entry = 0.0f;
    exit = 1.0f;
    return CombatMathUtilities_CalculateIntersectionInternal(segment, static_cast<const AABB&>(shape), entry, exit);
}

}
}   // namespace f4m_14091d2b0

// @f4 0x140987eb0
// RemoveAllEqual<CombatMathUtilities::GenericShape,bool (__cdecl*)(CombatMathUtilities::GenericShape const &,unsigned short),BSTSmallArrayHeapAllocator<320>,unsigned short>   bstarrayalg.h:428
namespace f4m_140987ec0 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;     // 0x00
    uint32_t isLocal : 1;       // bit 31: elements stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Element_140987ec0
{
    char data[0xa0];
};

typedef bool (*ElementPredicate_140987ec0)(Element_140987ec0* element, uint16_t key);

struct ElementArray_140987ec0 : public BSTSmallArrayHeapAllocator<0x140>
{
    BSTArrayBase base;          // 0x148

    Element_140987ec0* Data() { return (Element_140987ec0*)(isLocal ? (void*)local : heap); }
    Element_140987ec0* begin() { return base.size == 0 ? 0 : Data(); }

    uint32_t RemoveAllEqual_f(const uint16_t& key, const ElementPredicate_140987ec0& predicate);
};

// Removes every element the predicate accepts; returns how many were removed.
uint32_t ElementArray_140987ec0::RemoveAllEqual_f(const uint16_t& key, const ElementPredicate_140987ec0& predicate)
{
    uint32_t oldSize = base.size;
    Element_140987ec0* it = begin();
    for (;;) {
        if (it == (base.size == 0 ? 0 : (isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap) + base.size))
            break;
        if (predicate(it, key)) {
            uint32_t index = (uint32_t)(it - (isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap));
            if (base.size == 1) {
                if ((isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap))
                    base.size = 0;
            } else {
                uint32_t count = base.size - index - 1;
                base.MoveItems((isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap), index, index + 1, count, sizeof(Element_140987ec0));
                --base.size;
            }
            it = base.size == 0 ? 0 : (isLocal ? (Element_140987ec0*)local : (Element_140987ec0*)heap) + index;
        } else {
            ++it;
        }
    }
    return oldSize - base.size;
}
}   // namespace f4m_140987ec0

// @f4 0x1409891d0
// CombatMathUtilities::SweptShape<CombatMathUtilities::Cylinder>::SweptShape<CombatMathUtilities::Cylinder>   combatmathutilities.h:250
namespace f4m_1409891e0 {
extern "C"
{
    extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;
    extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_11;
}

class NiPoint3
{
public:
    NiPoint3() {}

    NiPoint3(float afX, float afY, float afZ)
        : x(afX)
        , y(afY)
        , z(afZ)
    {
    }

    NiPoint3& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& arRhs) const
    {
        return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z);
    }

    NiPoint3 operator-(const NiPoint3& arRhs) const
    {
        return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z);
    }

    float SqrLength() const
    {
        return x * x + y * y + z * z;
    }

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities
{
    struct ShapeFlags
    {
        ShapeFlags()
            : m_ucValue(0)
        {
        }

        void SetFlag(uint8_t aucMask, bool abSet)
        {
            if (abSet)
            {
                m_ucValue |= aucMask;
            }
            else
            {
                m_ucValue &= static_cast<uint8_t>(~aucMask);
            }
        }

        uint8_t m_ucValue;
    };

    class Shape
    {
    public:
        Shape(uint32_t auiType)
            : m_usUnk00(0)
            , m_ucType(static_cast<uint8_t>(auiType))
            , m_flags()
        {
        }

        uint16_t m_usUnk00;
        uint8_t m_ucType;
        ShapeFlags m_flags;
    };

    class Cone : public Shape
    {
    public:
        Cone(const NiPoint3& arStart, const NiPoint3& arEnd, float afRadiusStart, float afRadiusEnd)
            : Shape(CombatMathUtilities_ShapeT_uiShapeType_10)
        {
            m_start = arStart;
            m_delta = arEnd - arStart;
            m_fLengthSq = m_delta.SqrLength();
            m_fRadiusStart = afRadiusStart;
            m_fRadiusEnd = afRadiusEnd;
        }

        Cone(const Cone& arOther)
            : Shape(arOther)
        {
            m_start = arOther.m_start;
            m_delta = arOther.m_delta;
            m_fLengthSq = arOther.m_fLengthSq;
            m_fRadiusStart = arOther.m_fRadiusStart;
            m_fRadiusEnd = arOther.m_fRadiusEnd;
        }

        const NiPoint3& GetStart() const { return m_start; }
        NiPoint3 GetEnd() const { return m_start + m_delta; }
        float GetRadiusStart() const { return m_fRadiusStart; }

        NiPoint3 m_start;
        NiPoint3 m_delta;
        float m_fLengthSq;
        float m_fRadiusStart;
        float m_fRadiusEnd;
    };

    class Cylinder : public Cone
    {
    public:
        float GetRadius() const { return GetRadiusStart(); }
    };

    template <typename ShapeT>
    class SweptShape;

    template <>
    class SweptShape<Cone> : public Shape
    {
    public:
        SweptShape(const Cone& arCone, const NiPoint3& arTranslation, bool abMoving)
            : Shape(CombatMathUtilities_ShapeT_uiShapeType_11)
            , m_shape(arCone)
            , m_translation(arTranslation)
        {
            m_flags.SetFlag(2, abMoving);
        }

        Cone m_shape;
        NiPoint3 m_translation;
    };

    template <>
    class SweptShape<Cylinder> : public SweptShape<Cone>
    {
    public:
        SweptShape(const Cylinder& arCylinder, const NiPoint3& arTranslation, bool abMoving);
    };
}

// src: PC_PDB_2019 0x1409891e0
CombatMathUtilities::SweptShape<CombatMathUtilities::Cylinder>::SweptShape(
    const Cylinder& arCylinder,
    const NiPoint3& arTranslation,
    bool abMoving)
    : SweptShape<Cone>(
        Cone(arCylinder.GetStart(), arCylinder.GetEnd(), arCylinder.GetRadius(), arCylinder.GetRadius()),
        arTranslation,
        abMoving)
{
}
}   // namespace f4m_1409891e0

// @f4 0x14099f570
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule>,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2078
namespace f4m_14099f580 {
// addr: 0x14099f580
// src: public PC_PDB_2019 0x14099f580 CombatMathUtilities::CheckIntersectionDispatcher2<SweptShape<Capsule>,Sphere>::CheckIntersection

extern const unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;

class NiPoint3_14099f580
{
public:
    float x, y, z;
    NiPoint3_14099f580() {}
    NiPoint3_14099f580(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_14099f580(const NiPoint3_14099f580& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3_14099f580 operator+(const NiPoint3_14099f580& a) const { return NiPoint3_14099f580(x + a.x, y + a.y, z + a.z); }
    NiPoint3_14099f580 operator-(const NiPoint3_14099f580& a) const { return NiPoint3_14099f580(x - a.x, y - a.y, z - a.z); }
    NiPoint3_14099f580 operator-() const { return NiPoint3_14099f580(-x, -y, -z); }
    float Dot(const NiPoint3_14099f580& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape_14099f580
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape_14099f580(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment_14099f580
{
public:
    NiPoint3_14099f580 Start;
    NiPoint3_14099f580 Direction;
    float fLengthSquared;
    LineSegment_14099f580(const NiPoint3_14099f580& aStart, const NiPoint3_14099f580& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class Sphere_14099f580
{
public:
    uint32_t uiHeader;
    NiPoint3_14099f580 Center;
    float fRadius;
};

class Capsule_14099f580 : public Shape_14099f580
{
public:
    LineSegment_14099f580 Segment;
    float fRadius;
    Capsule_14099f580(const NiPoint3_14099f580& aStart, const NiPoint3_14099f580& aTranslation, float aRadius)
        : Shape_14099f580(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

class SweptCapsule_14099f580
{
public:
    uint32_t uiHeader;
    Capsule_14099f580 mShape;
    NiPoint3_14099f580 Translation;
};

// SegmentDistanceSquared(LineSegment const&, LineSegment const&)
extern float CombatMathUtilities_CalculateDistanceSquared_2(const LineSegment_14099f580& arSeg1, const LineSegment_14099f580& arSeg2);

// capsule against capsule: segment distance compared with the summed radii
inline bool CheckIntersection_14099f580(const Capsule_14099f580& arShape1, const Capsule_14099f580& arShape2)
{
    float fRadius = arShape1.fRadius + arShape2.fRadius;
    return CombatMathUtilities_CalculateDistanceSquared_2(arShape1.Segment, arShape2.Segment) <= fRadius * fRadius;
}

class CheckIntersectionDispatcher2_14099f580
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_2(const SweptCapsule_14099f580& arShape1, const Sphere_14099f580& arShape2);
};

bool CheckIntersectionDispatcher2_14099f580::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_2(const SweptCapsule_14099f580& arShape1, const Sphere_14099f580& arShape2)
{
    // the sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return CheckIntersection_14099f580(arShape1.mShape, Capsule_14099f580(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace f4m_14099f580

// @f4 0x14099fbe0
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2078
namespace f4m_14099fbf0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
inline bool CheckIntersection(const Point &arPoint, const Capsule &arCapsule) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}

template <>
// src: PC_PDB_2019 0x14099fbf0
bool CheckIntersectionDispatcher2<SweptShape<Point>, Sphere>::CheckIntersection(
    const SweptShape<Point> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace f4m_14099fbf0

// @f4 0x14099fe00
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2078
namespace f4m_14099fe10 {
// src: PC_PDB_2019 0x14099fe10 (Game/AI/Combat/CombatMathUtilities.cpp)
// CheckIntersectionDispatcher2<SweptShape<Sphere>, Sphere>::CheckIntersection: sweeps the static sphere backwards
// along the moving sphere's translation (a capsule) and tests the moving sphere's centre against it.

// src: modding community (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}

    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float SqrLength() const { return x * x + y * y + z * z; }

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

namespace CombatMathUtilities
{
    // The shape kind of each shape class, set up at start-up.  Reasoned name.
    extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;   // ShapeT<Capsule> kind

    // src: PC_PDB_2019 (CombatMathUtilities::ShapeT<T>: the 4-byte shape header)
    template <class T>
    class ShapeT
    {
    public:
        ShapeT(unsigned char aucKind) : usFlags(0), ucKind(aucKind), ucPad(0) {}

        unsigned short usFlags;   // 00
        unsigned char ucKind;     // 02
        unsigned char ucPad;      // 03
    };

    // src: PC_PDB_2019 (CombatMathUtilities::LineSegment)
    class LineSegment
    {
    public:
        LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd)
            : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength())
        {
        }

        NiPoint3 Start;          // 00
        NiPoint3 Direction;      // 0c
        float fLengthSquared;    // 18
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Capsule)
    class Capsule : public ShapeT<Capsule>
    {
    public:
        template <class T>
        Capsule(const T& arShape, const NiPoint3& arTranslation)
            : ShapeT<Capsule>(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arShape.Center, arShape.Center + arTranslation), fRadius(arShape.fRadius)
        {
        }

        LineSegment Segment;   // 04
        float fRadius;         // 20
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Sphere)
    class Sphere
    {
    public:
        unsigned int uiHeader;   // 00 (ShapeT<Sphere>)
        NiPoint3 Center;         // 04
        float fRadius;           // 10
    };

    // src: PC_PDB_2019 (CombatMathUtilities::SweptShape<T>)
    template <class T>
    class SweptShape
    {
    public:
        unsigned int uiHeader;   // 00 (ShapeT<SweptShape<T> >)
        T mShape;                // 04
        NiPoint3 Translation;    // 18
    };

    float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

    // src: PC_PDB_2019 (CombatMathUtilities::CheckIntersectionDispatcher2<T1, T2>)
    template <class T1, class T2>
    struct CheckIntersectionDispatcher2
    {
        static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
    };

    // src: PC_PDB_2019 0x14099fe10
    template <>
    bool CheckIntersectionDispatcher2<SweptShape<Sphere>, Sphere>::CheckIntersection(const SweptShape<Sphere>& arShape1,
        const Sphere& arShape2)
    {
        Capsule kCapsule(arShape2, -arShape1.Translation);
        float fRadius = kCapsule.fRadius + arShape1.mShape.fRadius;
        return CalculateDistanceSquared(kCapsule.Segment, arShape1.mShape.Center) <= fRadius * fRadius;
    }
}
}   // namespace f4m_14099fe10

// @f4 0x1409a00a0
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::AABB,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2076
namespace f4m_1409a00b0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_5(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_4(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_5(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a00b0

// @f4 0x1409a0240
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Capsule,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2076
namespace f4m_1409a0250 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_2(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_6(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_2(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace f4m_1409a0250

// @f4 0x1409a03a0
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Capsule,CombatMathUtilities::Point>::CheckIntersection   combatmathutilities.cpp:2076
namespace f4m_1409a03b0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_7(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409a03b0

// @f4 0x1409a03d0
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Capsule,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2076
namespace f4m_1409a03e0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_8(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a03e0

// @f4 0x1409a0860
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Point,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2076
namespace f4m_1409a0870 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_10(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409a0870

// @f4 0x1409a1280
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >::CheckIntersection   combatmathutilities.cpp:2077
namespace f4m_1409a1290 {
class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
	NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

extern bool CombatMathUtilities_ShapeT_uiShapeType_2;

namespace CombatMathUtilities
{
	template <class T> class ShapeT
	{
	public:
		ShapeT() : usFlags(0), bDebugDraw(CombatMathUtilities_ShapeT_uiShapeType_2), bDrawn(false) {}

		unsigned short usFlags;
		bool bDebugDraw;
		bool bDrawn;
	};

	class LineSegment
	{
	public:
		LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd) :
			Start(arStart), Direction(arEnd - arStart)
		{
			fLengthSquared = Direction.SqrLength();
		}

		NiPoint3 Start;
		NiPoint3 Direction;
		float fLengthSquared;
	};

	float CalculateDistanceSquared(const LineSegment& arSegment1, const LineSegment& arSegment2);

	class Sphere : public ShapeT<Sphere>
	{
	public:
		NiPoint3 Center;
		float fRadius;
	};

	class Capsule : public ShapeT<Capsule>
	{
	public:
		Capsule(const Sphere& arSphere, const NiPoint3& arTranslation) :
			Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius)
		{
		}

		LineSegment Segment;
		float fRadius;
	};

	template <class T> class SweptShape : public ShapeT<SweptShape<T> >
	{
	public:
		T mShape;
		NiPoint3 Translation;
	};

	template <class T1, class T2> struct CheckIntersectionDispatcher2
	{
		static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
	};

	// src: PC_PDB_2019 0x1409a1290
	template <>
	bool CheckIntersectionDispatcher2<Sphere, SweptShape<Capsule> >::CheckIntersection(const Sphere& arShape1, const SweptShape<Capsule>& arShape2)
	{
		Capsule sweptSphere(arShape1, -arShape2.Translation);
		float fRadius = sweptSphere.fRadius + arShape2.mShape.fRadius;
		return CalculateDistanceSquared(sweptSphere.Segment, arShape2.mShape.Segment) <= fRadius * fRadius;
	}
}
}   // namespace f4m_1409a1290

// @f4 0x1409a1530
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >::CheckIntersection   combatmathutilities.cpp:2077
namespace f4m_1409a1540 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
inline bool CheckIntersection(const Capsule &arCapsule, const Point &arPoint) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}

template <>
// src: PC_PDB_2019 0x1409a1540
bool CheckIntersectionDispatcher2<Sphere, SweptShape<Point> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<Point> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a1540

// @f4 0x1409a1610
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CheckIntersection   combatmathutilities.cpp:2077
namespace f4m_1409a1620 {
// addr: 0x1409a1620
// src: public PC_PDB_2019 0x1409a1620 CombatMathUtilities::CheckIntersectionDispatcher2<Sphere,SweptShape<Sphere> >::CheckIntersection

extern const unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;

class NiPoint3_1409a1620
{
public:
    float x, y, z;
    NiPoint3_1409a1620() {}
    NiPoint3_1409a1620(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_1409a1620(const NiPoint3_1409a1620& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3_1409a1620 operator+(const NiPoint3_1409a1620& a) const { return NiPoint3_1409a1620(x + a.x, y + a.y, z + a.z); }
    NiPoint3_1409a1620 operator-(const NiPoint3_1409a1620& a) const { return NiPoint3_1409a1620(x - a.x, y - a.y, z - a.z); }
    NiPoint3_1409a1620 operator-() const { return NiPoint3_1409a1620(-x, -y, -z); }
    float Dot(const NiPoint3_1409a1620& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape_1409a1620
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape_1409a1620(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment_1409a1620
{
public:
    NiPoint3_1409a1620 Start;
    NiPoint3_1409a1620 Direction;
    float fLengthSquared;
    LineSegment_1409a1620(const NiPoint3_1409a1620& aStart, const NiPoint3_1409a1620& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class Sphere_1409a1620
{
public:
    uint32_t uiHeader;
    NiPoint3_1409a1620 Center;
    float fRadius;
};

class SweptSphere_1409a1620
{
public:
    uint32_t uiHeader;
    Sphere_1409a1620 mShape;
    NiPoint3_1409a1620 Translation;
};

class Capsule_1409a1620 : public Shape_1409a1620
{
public:
    LineSegment_1409a1620 Segment;
    float fRadius;
    Capsule_1409a1620(const NiPoint3_1409a1620& aStart, const NiPoint3_1409a1620& aTranslation, float aRadius)
        : Shape_1409a1620(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CalculateDistanceSquared(LineSegment const&, NiPoint3 const&)
extern float CombatMathUtilities_CalculateDistanceSquared(const LineSegment_1409a1620& arSegment, const NiPoint3_1409a1620& arPoint);

class CheckIntersectionDispatcher2_1409a1620
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_12(const Sphere_1409a1620& arShape1, const SweptSphere_1409a1620& arShape2);
};

bool CheckIntersectionDispatcher2_1409a1620::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_12(const Sphere_1409a1620& arShape1, const SweptSphere_1409a1620& arShape2)
{
    // the moving sphere is tested as a capsule swept along the reversed translation
    Capsule_1409a1620 capsule(arShape1.Center, -arShape2.Translation, arShape1.fRadius);
    const float fRadius = capsule.fRadius + arShape2.mShape.fRadius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule.Segment, arShape2.mShape.Center) <= fRadius * fRadius;
}
}   // namespace f4m_1409a1620

// @f4 0x1409a1700
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::AABB>::CheckIntersection   combatmathutilities.cpp:2076
namespace f4m_1409a1710 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_5(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_13(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_5(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a1710

// @f4 0x1409a1770
// CombatMathUtilities::CheckIntersectionDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2076
namespace f4m_1409a1780 {
// The records touched by this routine: a bounded point and a capsule whose
// segment is an origin, an axis and the length of that axis.
struct RangePoint {
    uint32_t kind;
    float x;
    float y;
    float z;
    float radius;
};

struct RangeCapsule {
    uint32_t kind;
    float x;
    float y;
    float z;
    float axisX;
    float axisY;
    float axisZ;
    float axisLength;
    float radius;
};

// Squared distance from a point to a capsule; both arguments start at the
// first coordinate of the corresponding geometry block.
float CombatMathUtilities_CalculateDistanceSquared(const float* capsule, const float* point);

// No published symbol name is known at this address.
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_15(const RangePoint* point, const RangeCapsule* capsule) {
    float reach = capsule->radius + point->radius;
    float distanceSq = CombatMathUtilities_CalculateDistanceSquared(&capsule->x, &point->x);
    return distanceSq <= reach * reach;
}
}   // namespace f4m_1409a1780

// @f4 0x1409a3da0
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2072
namespace f4m_1409a3db0 {
struct LineSegment {
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

float SegmentDistanceSquared(const LineSegment& a, const LineSegment& b);

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;     // capsule shape type

namespace CombatMathUtilities {

template <class T>
class ShapeT {
public:
    uint16_t usID;
    uint8_t ucType;
    uint8_t ucFlags;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
};

template <class A, class B>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const A& arShape1, const B& arShape2);
};

// Sweeps the sphere into a capsule and tests it against the capsule.
// src: PC_PDB_2019 0x1409a3db0
template <>
bool CheckIntersectionDispatcher3<SweptShape<Sphere>, Capsule>::CheckIntersection(const SweptShape<Sphere>& arShape1, const Capsule& arShape2)
{
    const NiPoint3& start = arShape1.mShape.Center;
    const NiPoint3& offset = arShape1.Translation;
    Capsule capsule;
    capsule.usID = 0;
    capsule.ucType = CombatMathUtilities_ShapeT_uiShapeType_2;
    capsule.ucFlags = 0;
    NiPoint3 end;
    end.x = start.x + offset.x;
    end.y = start.y + offset.y;
    end.z = start.z + offset.z;
    capsule.Segment.Vector.x = end.x - start.x;
    capsule.Segment.Vector.y = end.y - start.y;
    capsule.Segment.Start = start;
    capsule.Segment.Vector.z = end.z - start.z;
    capsule.Segment.fSquaredLength = capsule.Segment.Vector.x * capsule.Segment.Vector.x
        + capsule.Segment.Vector.y * capsule.Segment.Vector.y
        + capsule.Segment.Vector.z * capsule.Segment.Vector.z;
    capsule.fRadius = arShape1.mShape.fRadius;
    float fRadiusSum = capsule.fRadius + arShape2.fRadius;
    return SegmentDistanceSquared(capsule.Segment, arShape2.Segment) <= fRadiusSum * fRadiusSum;
}

}
}   // namespace f4m_1409a3db0

// @f4 0x1409a3fd0
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::Point>::CheckIntersection   combatmathutilities.cpp:2072
namespace f4m_1409a3fe0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
inline bool CheckIntersection(const Capsule &arCapsule, const Point &arPoint) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}
template <class A, class B> struct CheckIntersectionDispatcher3 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
// src: PC_PDB_2019 0x1409a3fe0
bool CheckIntersectionDispatcher3<SweptShape<Sphere>, Point>::CheckIntersection(
    const SweptShape<Sphere> &arShape1, const Point &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1.mShape, arShape1.Translation), arShape2);
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409a3fe0

// @f4 0x1409a42e0
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::AABB,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2071
namespace f4m_1409a42f0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_5(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_30(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_5(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a42f0

// @f4 0x1409a4520
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::Capsule,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2071
namespace f4m_1409a4530 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_2(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_33(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_2(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace f4m_1409a4530

// @f4 0x1409a4740
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::Capsule,CombatMathUtilities::Point>::CheckIntersection   combatmathutilities.cpp:2071
namespace f4m_1409a4750 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_34(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409a4750

// @f4 0x1409a4770
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::Capsule,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2071
namespace f4m_1409a4780 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_35(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a4780

// @f4 0x1409a4ce0
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CheckIntersection   combatmathutilities.cpp:2073
namespace f4m_1409a4cf0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

namespace CombatMathUtilities
{

class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template <class T>
class ShapeT
{
public:
    uint32_t header;    // 0x00
};

class Point : public ShapeT<Point>
{
public:
    NiPoint3 m_Point;   // 0x04
};

class Sphere : public ShapeT<Sphere>
{
public:
    NiPoint3 Center;    // 0x04
    float fRadius;      // 0x10
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> >
{
public:
    T mShape;           // 0x04
    NiPoint3 Translation;
};

struct Capsule
{
    uint16_t usID;
    uint8_t ucType;
    uint8_t Flags;
    LineSegment Segment;
    float fRadius;
};

template <class A, class B> struct CheckIntersectionDispatcher3
{
    static bool CheckIntersection(const A& arShape1, const B& arShape2);
};

// src: PC_PDB_2019 0x1409a4cf0
template <>
bool CheckIntersectionDispatcher3<Point, SweptShape<Sphere> >::CheckIntersection(const Point& arShape1, const SweptShape<Sphere>& arShape2)
{
    const Sphere& sphere = arShape2.mShape;
    Capsule capsule;
    capsule.usID = 0;
    capsule.ucType = CombatMathUtilities_ShapeT_uiShapeType_2;
    capsule.Flags = 0;
    NiPoint3 end;
    end.x = sphere.Center.x + arShape2.Translation.x;
    end.y = sphere.Center.y + arShape2.Translation.y;
    end.z = sphere.Center.z + arShape2.Translation.z;
    capsule.Segment.Vector.x = end.x - sphere.Center.x;
    capsule.Segment.Vector.y = end.y - sphere.Center.y;
    capsule.Segment.Start = sphere.Center;
    capsule.Segment.Vector.z = end.z - sphere.Center.z;
    capsule.Segment.fSquaredLength = capsule.Segment.Vector.x * capsule.Segment.Vector.x
        + capsule.Segment.Vector.y * capsule.Segment.Vector.y
        + capsule.Segment.Vector.z * capsule.Segment.Vector.z;
    float radius = sphere.fRadius;
    capsule.fRadius = radius;
    float distance = CalculateDistanceSquared(capsule.Segment, arShape1.m_Point);
    return distance <= radius * radius;
}

}
}   // namespace f4m_1409a4cf0

// @f4 0x1409a4df0
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::Point,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2071
namespace f4m_1409a4e00 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_39(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409a4e00

// @f4 0x1409a4f10
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::Sphere,CombatMathUtilities::AABB>::CheckIntersection   combatmathutilities.cpp:2071
namespace f4m_1409a4f20 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_5(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_40(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_5(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a4f20

// @f4 0x1409a4f80
// CombatMathUtilities::CheckIntersectionDispatcher3<CombatMathUtilities::Sphere,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2071
namespace f4m_1409a4f90 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_42(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409a4f90

// @f4 0x1409ad470
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule>,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >::CheckIntersection   combatmathutilities.cpp:2081
namespace f4m_1409ad480 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_20;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_11;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_8;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_7;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_17;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_20; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_11; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_7; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_17; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_8; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    float r = arC1.fRadius + arC2.fRadius;
    if (r * r >= distSq) return true;
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return CalculateDistanceSquared(arC1.Segment, arP2.Position) <= arC1.fRadius * arC1.fRadius;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return CalculateDistanceSquared(arC2.Segment, arP1.Position) <= arC2.fRadius * arC2.fRadius;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    float r = arS1.fRadius + arC2.fRadius;
    if (r * r >= distSq) return true;
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    Capsule cap(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius);
    return CheckIntersection<T1, Capsule>(arS1.mShape, cap);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    if (r * r >= distSq) return true;
    return false;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409ad480
template <>
bool CheckIntersectionDispatcher<SweptShape<Capsule>, SweptShape<Capsule> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Capsule>& s1 = static_cast<const SweptShape<Capsule>&>(arShape1);
    const SweptShape<Capsule>& s2 = static_cast<const SweptShape<Capsule>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Capsule> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Capsule>, Capsule>(rel, s2.mShape);
    }
    return CombatMathUtilities::CheckIntersection<SweptShape<Capsule>, SweptShape<Capsule> >(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409ad480

// @f4 0x1409ae0d0
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule>,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CheckIntersection   combatmathutilities.cpp:2081
namespace f4m_1409ae0e0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_3;

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator+(const NiPoint3& other) const {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

struct LineSegment {
    NiPoint3 Start;
    NiPoint3 Delta;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd)
        : Start(arStart), Delta(arEnd - arStart), fLengthSquared(Delta.SqrLength()) {}
};

} // namespace CombatMathUtilities

float CombatMathUtilities_CalculateDistanceSquared_2(const CombatMathUtilities::LineSegment& arSeg1, const CombatMathUtilities::LineSegment& arSeg2);

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usID;
    uint8_t ucType;
    int8_t Flags;

    Shape(uint8_t aucType) : usID(0), ucType(aucType), Flags(0) {}

    bool HasFlag(int aiFlag) const {
        return (static_cast<uint8_t>(static_cast<unsigned int>(static_cast<int>(Flags)) >> aiFlag) & 1) != 0;
    }
};

class Sphere : public Shape {
public:
    NiPoint3 Center;
    float fRadius;

    Sphere(const NiPoint3& arCenter, float afRadius)
        : Shape(0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arStart, const NiPoint3& arEnd, float afRadius)
        : Shape(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arStart, arEnd), fRadius(afRadius) {}
};

template <class T>
class SweptShape : public Shape {
public:
    T InnerShape;
    NiPoint3 Velocity;

    SweptShape(const T& arShape, const NiPoint3& arVelocity)
        : Shape(CombatMathUtilities_ShapeT_uiShapeType_3), InnerShape(arShape), Velocity(arVelocity) {}
};

template <class T1, class T2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
};

template <class T1, class T2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

inline bool CheckCapCapRev(const Capsule& arCap2, const Capsule& arCap1) {
    float fRadiusSum = arCap1.fRadius + arCap2.fRadius;
    float fDistSq = CombatMathUtilities_CalculateDistanceSquared_2(arCap1.Segment, arCap2.Segment);
    if (fDistSq <= fRadiusSum * fRadiusSum) {
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x1409ae0e0
template <>
bool CheckIntersectionDispatcher<SweptShape<Capsule>, SweptShape<Sphere> >::CheckIntersection(
    const Shape& arShape1,
    const Shape& arShape2) {
    const SweptShape<Capsule>& rSweptCapsule = static_cast<const SweptShape<Capsule>&>(arShape1);
    const SweptShape<Sphere>& rSweptSphere = static_cast<const SweptShape<Sphere>&>(arShape2);

    if (arShape1.HasFlag(1) && arShape2.HasFlag(1)) {
        NiPoint3 kRelVel = rSweptCapsule.Velocity - rSweptSphere.Velocity;
        return CheckCapCapRev(
            Capsule(rSweptSphere.InnerShape.Center, rSweptSphere.InnerShape.Center + (-kRelVel), rSweptSphere.InnerShape.fRadius),
            SweptShape<Capsule>(rSweptCapsule.InnerShape, kRelVel).InnerShape);
    }

    return CheckIntersectionDispatcher3<SweptShape<Capsule>, SweptShape<Sphere> >::CheckIntersection(
        rSweptCapsule,
        rSweptSphere);
}

} // namespace CombatMathUtilities
}   // namespace f4m_1409ae0e0

// @f4 0x1409b0640
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CheckIntersection   combatmathutilities.cpp:2081
namespace f4m_1409b0650 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_20;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_11;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_8;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_7;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_17;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_20; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_11; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_7; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_17; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_8; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0650
template <>
bool CheckIntersectionDispatcher<SweptShape<Point>, SweptShape<Sphere> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Point>& s1 = static_cast<const SweptShape<Point>&>(arShape1);
    const SweptShape<Sphere>& s2 = static_cast<const SweptShape<Sphere>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Point> rel(s1.mShape, s1.Translation - s2.Translation);
        return CheckIntersectionSweptSphere2(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Point>, SweptShape<Sphere> >::CheckIntersection(s1, s2);
}



}  // namespace CombatMathUtilities
}   // namespace f4m_1409b0650

// @f4 0x1409b0820
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CheckIntersection   combatmathutilities.cpp:2081
namespace f4m_1409b0830 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_20;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_11;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_8;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_7;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_17;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_20; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_11; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_7; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_17; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_8; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0830
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Sphere> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Sphere>& s2 = static_cast<const SweptShape<Sphere>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        return CheckIntersectionSweptSphere2(SweptShape<Sphere>(s1.mShape, s1.Translation - s2.Translation), s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> >::CheckIntersection(s1, s2);
}



}  // namespace CombatMathUtilities
}   // namespace f4m_1409b0830

// @f4 0x1409b1120
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >::CheckIntersection   combatmathutilities.cpp:2081
namespace f4m_1409b1130 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_20;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_11;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_8;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_7;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_17;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_20; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_11; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_7; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_17; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_8; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1130
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Capsule> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Capsule>& s2 = static_cast<const SweptShape<Capsule>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Capsule>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Capsule> >::CheckIntersection(s1, s2);
}



}  // namespace CombatMathUtilities
}   // namespace f4m_1409b1130

// @f4 0x1409b1490
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >::CheckIntersection   combatmathutilities.cpp:2081
namespace f4m_1409b14a0 {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_20;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_11;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_8;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_7;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_17;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_uiShapeType_2), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_20; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_11; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_7; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_17; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_8; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b14a0
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Point> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Point>& s2 = static_cast<const SweptShape<Point>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Point>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Point> >::CheckIntersection(s1, s2);
}



}  // namespace CombatMathUtilities
}   // namespace f4m_1409b14a0

// @f4 0x1409b1630
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::AABB,CombatMathUtilities::AABB>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b1640 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<AABB, AABB>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const AABB& box = static_cast<const AABB&>(shapeA);
    const AABB& otherBox = static_cast<const AABB&>(shapeB);
    if (otherBox.minimum.x > box.maximum.x || !(otherBox.maximum.x >= box.minimum.x) ||
        otherBox.minimum.y > box.maximum.y || !(otherBox.maximum.y >= box.minimum.y) ||
        otherBox.minimum.z > box.maximum.z || !(otherBox.maximum.z >= box.minimum.z))
        return false;
    return true;
}

}
}   // namespace f4m_1409b1640

// @f4 0x1409b17e0
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::AABB,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b17f0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_5(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_313(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_5(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b17f0

// @f4 0x1409b1980
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::Capsule,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b1990 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_2(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_337(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_2(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace f4m_1409b1990

// @f4 0x1409b1ae0
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::Capsule,CombatMathUtilities::Point>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b1af0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_352(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409b1af0

// @f4 0x1409b1b10
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::Capsule,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b1b20 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_355(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b1b20

// @f4 0x1409b1fa0
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::Point,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b1fb0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_409(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409b1fb0

// @f4 0x1409b2020
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::Point,CombatMathUtilities::Sphere>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b2030 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Point, Sphere>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace f4m_1409b2030

// @f4 0x1409b21a0
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::AABB>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b21b0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_5(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_424(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_5(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b21b0

// @f4 0x1409b2210
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::Capsule>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b2220 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_430(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b2220

// @f4 0x1409b22c0
// CombatMathUtilities::CheckIntersectionDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::Point>::CheckIntersection   combatmathutilities.cpp:2080
namespace f4m_1409b22d0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, Point>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace f4m_1409b22d0

// @f4 0x1409b2390
// CombatMathUtilities::CheckIntersection   combatmathutilities.h:413
namespace f4m_1409b23a0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersection_354(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1409b23a0

// @f4 0x1409b2460
// CombatMathUtilities::CheckIntersection   combatmathutilities.h:419
namespace f4m_1409b2470 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_5(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_355(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_5(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b2470

// @f4 0x1409b24d0
// CombatMathUtilities::CheckIntersection   combatmathutilities.h:414
namespace f4m_1409b24e0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool CombatMathUtilities_CheckIntersection_357(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1409b24e0

// @f4 0x1409b25f0
// CombatMathUtilities::ShapeCollection::Clear   combatmathutilities.h:347
namespace f4m_1409b2600 {
// src: reasoned name. A small array of items kept inline when the top bit of its capacity word is set, with its count
// at +0x148.
struct ClearedInlineArray148 {
    uint32_t capacityAndFlag;  // 000
    uint32_t pad004;           // 004
    union {
        void* heapItems;         // 008
        char inlineItems[0x140]; // 008
    };
    uint32_t count;            // 148
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(ClearedInlineArray148* array);  // frees the items

// src: reasoned name (one instance of a clear template). Frees the items, when there are any, and empties the array.
void CombatMathUtilities_ShapeCollection_Clear(ClearedInlineArray148* array)
{
    void* items = (array->capacityAndFlag & 0x80000000) ? array->inlineItems : array->heapItems;
    if (items) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace f4m_1409b2600

// @f4 0x1409b2a10
// ActorState::IsAttackingFromCover   actorstate.h:128
namespace f4m_1409b2a20 {
struct Object;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
};



unsigned char ActorState_IsAttackingFromCover(Object* apThis)
{
	unsigned int v0 = apThis->uc;
	unsigned int v1 = ((v0 >> 0xb) & 7) - 2;
	if ((v1) <= 3)
	{
	if (!((((v0 >> 0xe) & 0xf) - 6) & 0xfffffffd))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1409b2a20

// @f4 0x1409b2a40
// ActorState::IsInEdgeCover   actorstate.h:126
namespace f4m_1409b2a50 {
// src: reasoned name. The fields this function touches.
struct Record_1409b2a50 {
    char unk0[0xc];
    uint32_t bits;  // c
};

// src: reasoned name. Whether the 3-bit field at bits 11-13 is 4 or 5.
bool ActorState_IsInEdgeCover(const Record_1409b2a50* record)
{
    return ((record->bits >> 11) & 7) - 4 <= 1;
}
}   // namespace f4m_1409b2a50

// @f4 0x142a72aa0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a72ab0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a72ab0

// @f4 0x142a72ad0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a72ae0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a72ae0

// @f4 0x142a72ae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a72af0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a72af0

// @f4 0x142a72af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a72b00 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a72b00

// @f4 0x142a72b00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a72b10 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a72b10

// @f4 0x142a72b10
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72b20 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_6;

void init_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_6 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72b20

// @f4 0x142a72b30
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> > >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72b40 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_8;

void init_uiShapeType_2()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_8 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72b40

// @f4 0x142a72b50
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> > >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72b60 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_9;

void init_uiShapeType_3()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_9 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72b60

// @f4 0x142a72b70
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> > >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72b80 {
// init_uiShapeType_4: hand out the next sequential slot, remembering the previous one.
// The counter is copied to the "last issued" slot, then advanced and returned.
extern int32_t uiShapeTypeCounter_f;
extern int32_t CombatMathUtilities_ShapeT_uiShapeType_12;

int32_t init_uiShapeType_4()
{
    CombatMathUtilities_ShapeT_uiShapeType_12 = uiShapeTypeCounter_f;
    return ++uiShapeTypeCounter_f;
}
}   // namespace f4m_142a72b80

// @f4 0x142a72b90
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> > >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72ba0 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_15;

void init_uiShapeType_5()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_15 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72ba0

// @f4 0x142a72bb0
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> > >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72bc0 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_18;

void init_uiShapeType_6()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_18 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72bc0

// @f4 0x142a72bd0
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> > >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72be0 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_21;

void init_uiShapeType_7()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_21 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72be0

// @f4 0x142a72bf0
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72c00 {
// The next free id.
extern uint32_t uiShapeTypeCounter_f;
// The id taken here.
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;

// Start-up step: takes the next free id for this global.
void init_uiShapeType_8()
{
    CombatMathUtilities_ShapeT_uiShapeType_5 = uiShapeTypeCounter_f++;
}
}   // namespace f4m_142a72c00

// @f4 0x142a72c10
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::Box> >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72c20 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_7;

void init_uiShapeType_9()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_7 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72c20

// @f4 0x142a72c30
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72c40 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;

void init_uiShapeType_10()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_3 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72c40

// @f4 0x142a72c50
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::Cone> >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72c60 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_11;

void init_uiShapeType_11()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_11 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72c60

// @f4 0x142a72c70
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::HalfSpace> >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72c80 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_14;

void init_uiShapeType_12()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_14 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72c80

// @f4 0x142a72c90
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72ca0 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_17;

void init_uiShapeType_13()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_17 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72ca0

// @f4 0x142a72cb0
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72cc0 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_20;

void init_uiShapeType_14()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_20 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72cc0

// @f4 0x142a72cd0
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::AABB>::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72ce0 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;

void init_uiShapeType_15()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_4 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72ce0

// @f4 0x142a72cf0
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::Box>::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72d00 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType;

void init_uiShapeType_16()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72d00

// @f4 0x142a72d10
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::Capsule>::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72d20 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;

void init_uiShapeType_17()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_2 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72d20

// @f4 0x142a72d30
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::Cone>::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72d40 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_10;

void init_uiShapeType_18()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_10 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72d40

// @f4 0x142a72d50
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::HalfSpace>::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72d60 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_13;

void init_uiShapeType_19()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_13 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72d60

// @f4 0x142a72d70
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::Point>::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72d80 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_16;

void init_uiShapeType_20()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_16 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72d80

// @f4 0x142a72d90
// `dynamic initializer for 'CombatMathUtilities::ShapeT<CombatMathUtilities::Sphere>::uiShapeType''   combatmathutilities.cpp:2097
namespace f4m_142a72da0 {
extern uint32_t uiShapeTypeCounter_f;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_19;

void init_uiShapeType_21()
{
    uint32_t value = uiShapeTypeCounter_f;
    CombatMathUtilities_ShapeT_uiShapeType_19 = value;
    uiShapeTypeCounter_f = value + 1;
}
}   // namespace f4m_142a72da0

// @f4 0x142a72e10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a72e20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a72e20

// @f4 0x142a72e20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a72e30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a72e30

// @f4 0x142a72e40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a72e50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a72e50

// @f4 0x142a72e60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a72e70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a72e70

// @f4 0x142a72e80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a72e90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a72e90

// @f4 0x142a72ea0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a72eb0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5cfa4;
extern float DAT_145a5cfa8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5cfa4 = fBS2HkScaleSC_f;
	DAT_145a5cfa8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a72eb0

// @f4 0x142a72ed0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a72ee0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5cf94;
extern float DAT_145a5cf98;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5cf94 = fHk2BSScaleSC;
	DAT_145a5cf98 = fHk2BSScaleSC;
}
}   // namespace f4m_142a72ee0

// @f4 0x142bc5c00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5c10 {
// Handle-referenced object: the low 10 bits of the count are the reference count; slot 1 deletes it.
class HandleObject
{
public:
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 0x08
};

// One slot of the global handle table: the object and its handle bookkeeping.
struct HandleEntry
{
    HandleObject* object;
    uint64_t bits;  // 0x08

    ~HandleEntry()
    {
        HandleObject* held = object;
        if (held && (_InterlockedDecrement(&held->handleRefCount) & 0x3ff) == 0)
            held->DeleteThis();
    }
};

extern HandleEntry DAT_1438cd038[0x200000];

// Exit-time destructor of the global handle table, last entry first.
void destroy_HandleEntries()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142bc5c10

// @f4 0x142bc5c60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc5c70

// @f4 0x142bc5c70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc5c80

// @f4 0x142bc5c80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5c90
