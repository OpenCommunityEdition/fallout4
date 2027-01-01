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
