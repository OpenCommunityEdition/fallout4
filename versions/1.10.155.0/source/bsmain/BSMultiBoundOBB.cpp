#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>

// @f4 0x141cac9b0
// BSMultiBoundOBB::CreateClone   bsmultiboundobb.cpp:45
namespace f4m_141cac9c0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c5b1d8[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor(Result1*);
void BSMultiBoundOBB_CopyMembers(unsigned __int64, Result1*, unsigned __int64);

Result1* BSMultiBoundOBB_CreateClone(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x70, 0x10, true));
	Result1* v0;
	if (r1)
	{
	BSMultiBoundAABB_ctor(r1);
	r1->pVtable = DAT_142c5b1d8;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	BSMultiBoundOBB_CopyMembers(auiArg0, v0, auiArg1);
	return v0;
}
}   // namespace f4m_141cac9c0

// @f4 0x141caca40
// BSMultiBoundOBB::CopyMembers   bsmultiboundobb.cpp:57
namespace f4m_141caca50 {
struct WeightedVector {
    uint32_t mode;
    float x;
    float y;
    float z;
};

struct ShapeBase {
    uint8_t unk00[0x40];
};

struct WeightedShape : ShapeBase {
    WeightedVector first;
    WeightedVector second;
    WeightedVector third;
};

inline void CopyVector(WeightedVector* destination, const WeightedVector* source) {
    uint32_t mode = source->mode;
    float x = source->x;
    float y = source->y;
    float z = source->z;
    destination->mode = mode;
    destination->x = x;
    destination->y = y;
    destination->z = z;
}

void BSMultiBoundAABB_CopyMembers(const WeightedShape* source, WeightedShape* destination);

// Copies the shape into destination: the base part first, then the three weighted vectors.
void BSMultiBoundOBB_CopyMembers(const WeightedShape* source, WeightedShape* destination) {
    BSMultiBoundAABB_CopyMembers(source, destination);
    uint32_t mode = source->first.mode;
    float z = source->first.z;
    float y = source->first.y;
    float x = source->first.x;
    destination->first.mode = mode;
    destination->first.x = x;
    destination->first.y = y;
    destination->first.z = z;
    CopyVector(&destination->second, &source->second);
    CopyVector(&destination->third, &source->third);
}
}   // namespace f4m_141caca50

// @f4 0x141cacae0
// BSMultiBoundOBB::LoadBinary   bsmultiboundobb.cpp:72
namespace f4m_141cacaf0 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Member member;

    void BSMultiBoundOBB_LoadBinary(Arg* arg);
};

void BSMultiBoundAABB_LoadBinary(Owner* owner, Arg* arg);
void NiMatrix3_LoadBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::BSMultiBoundOBB_LoadBinary(Arg* arg)
{
    BSMultiBoundAABB_LoadBinary(this, arg);
    NiMatrix3_LoadBinary(&member, arg);
}
}   // namespace f4m_141cacaf0

// @f4 0x141cacb20
// BSMultiBoundOBB::LinkObject   bsmultiboundobb.cpp:83
namespace f4m_141cacb30 {
void BSMultiBoundAABB_LinkObject();

void BSMultiBoundOBB_LinkObject(void)
{
    BSMultiBoundAABB_LinkObject();
    return;
}
}   // namespace f4m_141cacb30

// @f4 0x141cacb30
// BSMultiBoundOBB::RegisterStreamables   bsmultiboundobb.cpp:95
namespace f4m_141cacb40 {
unsigned char BSMultiBoundAABB_RegisterStreamables();

bool BSMultiBoundOBB_RegisterStreamables()
{
    unsigned char result = BSMultiBoundAABB_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cacb40

// @f4 0x141cacb50
// BSMultiBoundOBB::SaveBinary   bsmultiboundobb.cpp:109
namespace f4m_141cacb60 {
// Writes an oriented multi-bound: its axis-aligned data, then its rotation.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiMatrix3.h (three rows of four floats).
class NiMatrix3
{
public:
    void NiMatrix3_SaveBinary(NiStream& stream);   // writes the matrix

    float entry[3][4];
};

// src: RTTI (BSMultiBoundAABB)
class BSMultiBoundAABB
{
public:
    void BSMultiBoundAABB_SaveBinary(NiStream& stream);   // BSMultiBoundAABB::SaveBinary, the base class's own

    unsigned char unknown000[0x40];
};

// src: RTTI (BSMultiBoundOBB); the field as the NIF format names it (NifTools nif.xml).
class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    void BSMultiBoundOBB_SaveBinary(NiStream& stream);

    NiMatrix3 rotation;
};

void BSMultiBoundOBB::BSMultiBoundOBB_SaveBinary(NiStream& stream)
{
    BSMultiBoundAABB::BSMultiBoundAABB_SaveBinary(stream);
    rotation.NiMatrix3_SaveBinary(stream);
}
}   // namespace f4m_141cacb60

// @f4 0x141cacb90
// BSMultiBoundOBB::IsEqual   bsmultiboundobb.cpp:121
namespace f4m_141cacba0 {
// Compares this oriented multi-bound box with another object: equal as boxes (the base class's test) and with equal
// rotations (NiMatrix3_op_equals).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiMatrix3.h (three rows of four floats)
class NiMatrix3
{
public:
    bool NiMatrix3_op_equals(const NiMatrix3& other) const;   // whether the two matrices are equal

    float entry[3][4];
};

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();
};

// src: RTTI (BSMultiBoundAABB; NiObject's line first)
class BSMultiBoundAABB : public NiObject
{
public:
    bool BSMultiBoundAABB_IsEqual(NiObject* object);   // BSMultiBoundAABB::IsEqual (src: CommonLibF4 NiObject.h, slot 1F)

    unsigned char unknown008[0x38];
};

// src: RTTI (BSMultiBoundOBB; BSMultiBoundAABB first); the field as the NIF format names it (NifTools nif.xml)
class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    bool IsEqual(NiObject* object);   // src: CommonLibF4 NiObject.h (NiObject slot 1F; vtable from the f4decomp symbol map)

    NiMatrix3 rotation;   // 40
};

bool BSMultiBoundOBB::IsEqual(NiObject* object)
{
    bool equal = BSMultiBoundAABB_IsEqual(object);
    if (equal)
        equal = rotation.NiMatrix3_op_equals(static_cast<BSMultiBoundOBB*>(object)->rotation);
    return equal;
}
}   // namespace f4m_141cacba0

// @f4 0x141cacbd0
// BSMultiBoundOBB::CreateObject   bsmultiboundobb.cpp:138
namespace f4m_141cacbe0 {
struct MemoryManager;
struct OrientedMultiBound {
    const void* const* dispatch;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c5b1d8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BSMultiBoundAABB_ctor(OrientedMultiBound* bound);

OrientedMultiBound* BSMultiBoundOBB_CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    auto* bound = static_cast<OrientedMultiBound*>(MemoryManager_Allocate(&DAT_1438cc980, 0x70, 16, true));
    if (bound) {
        BSMultiBoundAABB_ctor(bound);
        bound->dispatch = DAT_142c5b1d8;
        return bound;
    }
    return nullptr;
}
}   // namespace f4m_141cacbe0

// @f4 0x141cacc40
// BSMultiBoundOBB::BSMultiBoundOBB   bsmultiboundobb.cpp:34
namespace f4m_141cacc50 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSMultiBoundAABB_ctor(ConstructedObject* object);

extern const char DAT_142c5b1d8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSMultiBoundOBB_ctor(ConstructedObject* object)
{
    BSMultiBoundAABB_ctor(object);
    object->vtable = &DAT_142c5b1d8;
    return object;
}
}   // namespace f4m_141cacc50

// @f4 0x141cacc70
// BSMultiBoundOBB::QType   bsmultiboundobb.cpp:169
namespace f4m_141cacc80 {
class BSMultiBoundOBB;

unsigned int BSMultiBoundOBB_QType(const BSMultiBoundOBB*)
{
    return 0x2u;
}
}   // namespace f4m_141cacc80

// @f4 0x141cacc80
// BSMultiBoundOBB::GetVertices   bsmultiboundobb.cpp:180
namespace f4m_141cacc90 {
struct BoxCorner {
  float x, y, z;
  BoxCorner &operator*=(float factor) {
    x *= factor;
    y *= factor;
    z *= factor;
    return *this;
  }
  BoxCorner(const BoxCorner &p) : x(p.x), y(p.y), z(p.z) {}
  void operator+=(const BoxCorner &p) {
    x += p.x;
    y += p.y;
    z += p.z;
  }
  void operator-=(const BoxCorner &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
  }
  BoxCorner(float xValue, float yValue, float zValue)
      : x(xValue), y(yValue), z(zValue) {}
  BoxCorner &operator=(const BoxCorner &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct BoxVector {
  BoxCorner value;
  float w;
};
struct BSMultiBoundOBB {
  unsigned char baseObject[0x20];
  BoxVector center;
  BoxVector halfExtents;
  BoxVector axes[3];
};

// src: reasoned from the eight corners and RTTI-identified BSMultiBoundOBB
// callers
void GetOrientedBoxCorners(const BSMultiBoundOBB &box, BoxCorner *corners) {
  BoxCorner xAxis =
      BoxCorner(box.axes[0].value.x, box.axes[0].value.y, box.axes[0].value.z);
  xAxis *= box.halfExtents.value.x;
  BoxCorner yAxis =
      BoxCorner(box.axes[1].value.x, box.axes[1].value.y, box.axes[1].value.z);
  yAxis *= box.halfExtents.value.y;
  BoxCorner zAxis =
      BoxCorner(box.axes[2].value.x, box.axes[2].value.y, box.axes[2].value.z);
  zAxis *= box.halfExtents.value.z;
  BoxCorner positive = box.center.value;
  positive += xAxis;
  BoxCorner negative = box.center.value;
  negative -= xAxis;
  BoxCorner sum = zAxis;
  sum += yAxis;
  BoxCorner difference = yAxis;
  difference -= zAxis;
  corners[0] = positive;
  corners[0] += sum;
  corners[1] = positive;
  corners[1] += difference;
  corners[2] = positive;
  corners[2] -= difference;
  corners[3] = positive;
  corners[3] -= sum;
  corners[4] = negative;
  corners[4] += sum;
  corners[5] = negative;
  corners[5] += difference;
  corners[6] = negative;
  corners[6] -= difference;
  corners[7] = negative;
  corners[7] -= sum;
}
}   // namespace f4m_141cacc90

// @f4 0x141cad5b0
// BSMultiBoundOBB::WithinFrustum   bsmultiboundobb.cpp:399
namespace f4m_141cad5c0 {
class NiPoint3 {
public:
    float x, y, z;

    float Dot(const NiPoint3& point) const {
        return x * point.x + y * point.y + z * point.z;
    }
};

class NiPlane {
public:
    enum Side { OnPlane, Positive, Negative };

    Side WhichSide(const NiPoint3& point) const {
        const float distance = normal.Dot(point) - constant;
        if (!(distance >= 0.0f))
            return Negative;
        if (distance > 0.0f)
            return Positive;
        return OnPlane;
    }

private:
    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes {
public:
    NiPlane planes[6];
    unsigned int activePlanes;
};

struct BoxCorner {
    NiPoint3 point;
};

struct BSMultiBoundAABB {
    virtual ~BSMultiBoundAABB();
    unsigned char shapeBase[0x18];
    NiPoint3 center;
    unsigned int centerPadding;
    NiPoint3 halfExtents;
};

struct BSMultiBoundOBB : BSMultiBoundAABB {
    virtual bool WithinFrustum(const NiFrustumPlanes& frustum) const;
};

void GetOrientedBoxCorners(const BSMultiBoundOBB& bound, BoxCorner* corners);

// src: PC_PDB_2019 0x141cad5c0
bool BSMultiBoundOBB::WithinFrustum(const NiFrustumPlanes& frustum) const {
    BoxCorner corners[8];
    GetOrientedBoxCorners(*this, corners);

    bool visible = true;
    unsigned int planeBit = 1;
    int cornerStep = 1;
    int firstCorner = 0;
    uint32_t depthBits;
    std::memcpy(&depthBits, &halfExtents.z, sizeof(depthBits));
    if (depthBits == 0) {
        cornerStep = 2;
        firstCorner = 1;
    }
    const int64_t start = firstCorner;
    const int64_t step = cornerStep;
    for (int plane = 0; plane < 6 && visible; ++plane, planeBit <<= 1) {
        if (frustum.activePlanes & planeBit) {
            bool allOutside = true;
            for (int64_t corner = start; corner < 8 && allOutside; corner += step)
                allOutside = frustum.planes[plane].WhichSide(corners[corner].point) == NiPlane::Negative;
            visible = !allOutside;
        }
    }
    return visible;
}
}   // namespace f4m_141cad5c0

// @f4 0x141cad780
// BSMultiBoundOBB::IntersectPlane   bsmultiboundobb.cpp:481
namespace f4m_141cad790 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

enum PlaneSide
{
    NO_SIDE,
    POSITIVE_SIDE,
    NEGATIVE_SIDE
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    PlaneSide WhichSide(const NiPoint3& kPoint) const
    {
        float fDistance = m_kNormal * kPoint - m_fConstant;
        if (!(fDistance >= 0.0f))
            return NEGATIVE_SIDE;
        return fDistance > 0.0f ? POSITIVE_SIDE : NO_SIDE;
    }
};

class BSMultiBoundOBB
{
public:
    virtual bool IntersectPlane(const NiPlane& aPlane) const;
    void GetVertices(NiPoint3* apVertices) const;
};

// src: PC_PDB_2019 0x141cad790
bool BSMultiBoundOBB::IntersectPlane(const NiPlane& aPlane) const
{
    NiPoint3 kboxpoints[8];
    GetVertices(kboxpoints);
    PlaneSide eFirstSide = aPlane.WhichSide(kboxpoints[0]);
    for (int i = 1; i < 8; ++i)
    {
        PlaneSide eSide = aPlane.WhichSide(kboxpoints[i]);
        if (eSide != eFirstSide)
            return true;
    }
    return false;
}
}   // namespace f4m_141cad790

// @f4 0x141cada20
// BSMultiBoundOBB::MoveToWorld   bsmultiboundobb.cpp:587
namespace f4m_141cada30 {
class BSMultiBoundOBB;

struct VTable_141cada30
{
    void* unk00[0x30];
    void (*transform)(BSMultiBoundOBB* object, NiPoint3A* point);
};

class BSMultiBoundOBB
{
public:
    virtual bool MoveToWorld(const NiTransform& akWorld);

    uint8_t unk08[0x18];
    NiPoint3A Center;
    NiPoint3A HalfExtents;
    NiMatrix3 Axis;
};

struct Splat3_141cada30
{
    __m128 x;
    __m128 y;
    __m128 z;
};

struct Tail_141cada30
{
    float y;
    float z;
    float w;
    const Tail_141cada30& operator=(const NiPoint4& t) { y = t.v.y; z = t.v.z; w = t.v.w; return *this; }
};

// src: PC_PDB_2019 0x141cada30
bool BSMultiBoundOBB::MoveToWorld(const NiTransform& arg)
{
    __m128 v = _mm_load_ps(&Center.x);
    __m128 t = _mm_load_ps(&arg.m_Translate.x);

    __m128 vy = _mm_shuffle_ps(v, v, 0x55);
    __m128 vx = _mm_shuffle_ps(v, v, 0x00);
    __m128 vz = _mm_shuffle_ps(v, v, 0xaa);

    vy = _mm_mul_ps(vy, _mm_load_ps(&arg.m_Rotate.m_pEntry[1].v.x));
    vx = _mm_mul_ps(vx, _mm_load_ps(&arg.m_Rotate.m_pEntry[0].v.x));
    vz = _mm_mul_ps(vz, _mm_load_ps(&arg.m_Rotate.m_pEntry[2].v.x));

    vy = _mm_add_ps(vy, vx);
    vy = _mm_add_ps(vy, vz);
    __m128 scaleValue = _mm_shuffle_ps(t, t, 0xff);
    vy = _mm_mul_ps(vy, scaleValue);
    vy = _mm_add_ps(vy, t);

    __m128 result = vy;
    VTable_141cada30* vtable = *reinterpret_cast<VTable_141cada30**>(this);
    vtable->transform(this, reinterpret_cast<NiPoint3A*>(&result));

    __m128 scale = _mm_set_ps1(arg.m_fScale);
    __m128 scaled = _mm_load_ps(&HalfExtents.x);
    scaled = _mm_mul_ps(scaled, scale);
    _mm_store_ss(&HalfExtents.x, scaled);
    __m128 scaledY = _mm_shuffle_ps(scaled, scaled, 0x55);
    __m128 scaledZ = _mm_shuffle_ps(scaled, scaled, 0xaa);
    _mm_store_ss(&HalfExtents.y, scaledY);
    _mm_store_ss(&HalfExtents.z, scaledZ);

    __m128 c0 = _mm_load_ps(&Axis.m_pEntry[0].v.x);
    __m128 c1 = _mm_load_ps(&Axis.m_pEntry[1].v.x);
    __m128 a0 = _mm_load_ps(&arg.m_Rotate.m_pEntry[0].v.x);
    __m128 a1 = _mm_load_ps(&arg.m_Rotate.m_pEntry[1].v.x);
    __m128 a2 = _mm_load_ps(&arg.m_Rotate.m_pEntry[2].v.x);

    Splat3_141cada30 sp0 = { _mm_shuffle_ps(c0, c0, 0x00), _mm_shuffle_ps(c0, c0, 0x55), _mm_shuffle_ps(c0, c0, 0xaa) };
    __m128 c0x = sp0.x;
    __m128 c0y = sp0.y;
    __m128 c0z = sp0.z;
    __m128 c1y = _mm_shuffle_ps(c1, c1, 0x55);
    __m128 c1x = _mm_shuffle_ps(c1, c1, 0x00);
    c0x = _mm_mul_ps(c0x, a0);
    c1y = _mm_mul_ps(c1y, a1);
    c0z = _mm_mul_ps(c0z, a2);
    c0y = _mm_mul_ps(c0y, a1);
    __m128 new0 = _mm_add_ps(c0y, c0x);
    __m128 c1z = _mm_shuffle_ps(c1, c1, 0xaa);
    new0 = _mm_add_ps(new0, c0z);
    __m128 c2 = _mm_load_ps(&Axis.m_pEntry[2].v.x);
    _mm_store_ss(&Axis.m_pEntry[0].v.x, new0);
    c1x = _mm_mul_ps(c1x, a0);
    c1z = _mm_mul_ps(c1z, a2);
    __m128 new1 = _mm_add_ps(c1y, c1x);
    __m128 c2x = _mm_shuffle_ps(c2, c2, 0x00);
    new1 = _mm_add_ps(new1, c1z);
    __m128 c2y = _mm_shuffle_ps(c2, c2, 0x55);
    c2x = _mm_mul_ps(c2x, a0);
    __m128 c2z = _mm_shuffle_ps(c2, c2, 0xaa);
    _mm_store_ss(&Axis.m_pEntry[1].v.x, new1);
    c2z = _mm_mul_ps(c2z, a2);
    c2y = _mm_mul_ps(c2y, a1);
    __m128 new2 = _mm_add_ps(c2y, c2x);
    __m128 new0Y = _mm_shuffle_ps(new0, new0, 0x55);
    new2 = _mm_add_ps(new2, c2z);
    __m128 new0Z = _mm_shuffle_ps(new0, new0, 0xaa);
    __m128 new0W = _mm_shuffle_ps(new0, new0, 0xff);
    NiPoint4 tmp0;
    _mm_store_ps(&tmp0.v.x, new0);
    *reinterpret_cast<Tail_141cada30*>(&Axis.m_pEntry[0].v.y) = tmp0;

    __m128 new1Y = _mm_shuffle_ps(new1, new1, 0x55);
    __m128 new1Z = _mm_shuffle_ps(new1, new1, 0xaa);
    __m128 new1W = _mm_shuffle_ps(new1, new1, 0xff);
    _mm_store_ss(&Axis.m_pEntry[1].v.y, new1Y);
    _mm_store_ss(&Axis.m_pEntry[1].v.z, new1Z);
    _mm_store_ss(&Axis.m_pEntry[1].v.w, new1W);

    __m128 new2Y = _mm_shuffle_ps(new2, new2, 0x55);
    _mm_store_ss(&Axis.m_pEntry[2].v.x, new2);
    __m128 new2Z = _mm_shuffle_ps(new2, new2, 0xaa);
    __m128 new2W = _mm_shuffle_ps(new2, new2, 0xff);
    _mm_store_ss(&Axis.m_pEntry[2].v.y, new2Y);
    _mm_store_ss(&Axis.m_pEntry[2].v.z, new2Z);
    _mm_store_ss(&Axis.m_pEntry[2].v.w, new2W);

    return true;
}
}   // namespace f4m_141cada30

// @f4 0x141cadbc0
// CreateNS_BSMultiBoundOBB::Create   bsmultiboundobb.cpp:141
namespace f4m_141cadbd0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c5b1d8[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor(Result1*);

Result1* CreateNS_BSMultiBoundOBB_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x70, 0x10, true));
	if (r1)
	{
	BSMultiBoundAABB_ctor(r1);
	r1->pVtable = DAT_142c5b1d8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cadbd0

// @f4 0x142af4630
// `dynamic initializer for 'BSMultiBoundOBB::ms_RTTI''   bsmultiboundobb.cpp:28
namespace f4m_142af4640 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundOBB_ms_RTTI;
extern TypeInfo BSMultiBoundAABB_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundOBB type by name.  src: STRING "BSMultiBoundOBB"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundOBB_ms_RTTI, "BSMultiBoundOBB", &BSMultiBoundAABB_ms_RTTI);
}
}   // namespace f4m_142af4640
