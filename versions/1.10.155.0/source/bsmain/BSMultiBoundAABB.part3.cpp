#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include "NiRefObject.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stddef.h>

// @f4 0x141cab960
// BSMultiBoundAABB::CreateClone   bsmultiboundaabb.cpp:51
namespace f4m_141cab970 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;struct Transform {unsigned x,y,z,w;};
struct Object {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void SetTransform(const Transform*);void* field8;void* field10;void* field18;Transform transform;unsigned field30,field34,field38;Object* BSMultiBoundAABB_ctor();void BSMultiBoundShape_CopyMembers(Object*,Clone*);Object* BSMultiBoundAABB_CreateClone(Clone*);};
Object* Object::BSMultiBoundAABB_CreateClone(Clone* clone){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);Object* result=(Object*)DAT_1438cc980.Allocate(0x40,16,true);if(result)result=result->BSMultiBoundAABB_ctor();else result=0;BSMultiBoundShape_CopyMembers(result,clone);result->SetTransform(&transform);result->field30=field30;result->field34=field34;result->field38=field38;return result;}
}   // namespace f4m_141cab970

// @f4 0x141cabab0
// BSMultiBoundAABB::RegisterStreamables   bsmultiboundaabb.cpp:103
namespace f4m_141cabac0 {
unsigned char BSMultiBoundShape_RegisterStreamables();

bool BSMultiBoundAABB_RegisterStreamables()
{
    unsigned char result = BSMultiBoundShape_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_141cabac0

// @f4 0x141cabba0
// BSMultiBoundAABB::CreateObject   bsmultiboundaabb.cpp:147
namespace f4m_141cabbb0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Object_141cabbb0
{
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }
    char data[0x40];
};

Object_141cabbb0* BSMultiBoundAABB_ctor(void* memory);

Object_141cabbb0* BSMultiBoundAABB_CreateObject()
{
    void* memory = new Object_141cabbb0;
    if (memory)
        return BSMultiBoundAABB_ctor(memory);
    return 0;
}
}   // namespace f4m_141cabbb0

// @f4 0x141cabcb0
// BSMultiBoundAABB::GetVertices   bsmultiboundaabb.cpp:191
namespace f4m_141cabcc0 {
// src: PC_PDB_2019 (BSMultiBoundShape; only its size matters here)
class BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundShape();

    unsigned char pad_0008[0x20 - 0x8];
};

// src: PC_PDB_2019 (BSMultiBoundAABB: an axis-aligned box given by its centre and half extents, 0x40 bytes)
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    void GetVertices(NiPoint3* apPoints) const;

    NiPoint3A Center;        // +0x20
    NiPoint3A HalfExtents;   // +0x30
};

// BSMultiBoundAABB::GetVertices: writes the box's eight corners.
// src: PC_PDB_2019 0x141cabcc0
void BSMultiBoundAABB::GetVertices(NiPoint3* apPoints) const
{
    float fMaxX = Center.x + HalfExtents.x;
    float fMinX = Center.x - HalfExtents.x;
    float fMaxY = Center.y + HalfExtents.y;
    float fMinY = Center.y - HalfExtents.y;
    float fMaxZ = Center.z + HalfExtents.z;
    float fMinZ = Center.z - HalfExtents.z;

    apPoints[0].x = fMaxX;
    apPoints[0].y = fMaxY;
    apPoints[0].z = fMaxZ;
    apPoints[1].x = fMaxX;
    apPoints[1].y = fMaxY;
    apPoints[1].z = fMinZ;
    apPoints[2].x = fMaxX;
    apPoints[2].y = fMinY;
    apPoints[2].z = fMaxZ;
    apPoints[3].x = fMaxX;
    apPoints[3].y = fMinY;
    apPoints[3].z = fMinZ;
    apPoints[4].x = fMinX;
    apPoints[4].y = fMaxY;
    apPoints[4].z = fMaxZ;
    apPoints[5].x = fMinX;
    apPoints[5].y = fMaxY;
    apPoints[5].z = fMinZ;
    apPoints[6].x = fMinX;
    apPoints[6].y = fMinY;
    apPoints[6].z = fMaxZ;
    apPoints[7].x = fMinX;
    apPoints[7].y = fMinY;
    apPoints[7].z = fMinZ;
}
}   // namespace f4m_141cabcc0

// @f4 0x141cabd80
// BSMultiBoundAABB::CheckBound   bsmultiboundaabb.cpp:270
namespace f4m_141cabd90 {
// src: PC_PDB_2019 0x141cabd90

using namespace DirectX;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};

class BSMultiBoundShape
{
public:
    enum BSMBIntersectResult { None, Partial, ContainsTarget };
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
private:
    unsigned char state[0x10];
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual BSMBIntersectResult CheckBound(const NiBound& aTargetBound) const;
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};
static_assert(sizeof(BSMultiBoundAABB) == 0x40, "BSMultiBoundAABB layout");

inline XMVECTOR RepeatXInW(FXMVECTOR v)
{
    XMVECTORI32 lanes = {v.m128_i32[0], v.m128_i32[1], v.m128_i32[2], v.m128_i32[0]};
    return lanes.v;
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundAABB::CheckBound(const NiBound& aTargetBound) const
{
    XMVECTOR extents = _mm_loadu_ps(reinterpret_cast<const float*>(&HalfExtents));
    XMVECTOR bound = _mm_loadu_ps(reinterpret_cast<const float*>(&aTargetBound));
    XMVECTOR radius = XMVectorSplatW(bound);
    XMVECTOR center = _mm_loadu_ps(reinterpret_cast<const float*>(&Center));
    XMVECTOR offset = XMVectorAbs(XMVectorSubtract(bound, center));

    XMVECTOR inner = XMVectorSubtract(offset, XMVectorSubtract(extents, radius));
    XMVECTOR outer = XMVectorSubtract(offset, XMVectorAdd(extents, radius));
    inner = RepeatXInW(inner);
    outer = RepeatXInW(outer);
    uint32_t innerFlags = XMVector4GreaterR(inner, XMVectorZero());
    uint32_t outerFlags = XMVector4GreaterR(outer, XMVectorZero());
    if ((innerFlags & XM_CRMASK_CR6FALSE) != 0)
        return ContainsTarget;
    return (outerFlags & XM_CRMASK_CR6FALSE) != 0 ? Partial : None;
}
}   // namespace f4m_141cabd90

// @f4 0x141cac0c0
// BSMultiBoundAABB::WithinFrustum   bsmultiboundaabb.cpp:656
namespace f4m_141cac0d0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
};


class NiObject : public NiRefObject
{
};

class BSMultiBoundShape : public NiObject
{
public:
    uint32_t kCullResult;    // BSMultiBoundShape::BSMBCullResult
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual bool WithinFrustum(const NiFrustumPlanes& aPlanes) const;
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

// src: PC_PDB_2019 0x141cac0d0
bool BSMultiBoundAABB::WithinFrustum(const NiFrustumPlanes& aPlanes) const
{
    const float hiX = Center.x + HalfExtents.x;
    const float loX = Center.x - HalfExtents.x;
    const float hiY = Center.y + HalfExtents.y;
    const float loY = Center.y - HalfExtents.y;
    const float hiZ = Center.z + HalfExtents.z;
    const float loZ = Center.z - HalfExtents.z;
    NiPoint3 kboxpoints[8];
    kboxpoints[0].x = hiX;
    kboxpoints[0].y = hiY;
    kboxpoints[0].z = hiZ;
    kboxpoints[1].x = hiX;
    kboxpoints[1].y = hiY;
    kboxpoints[1].z = loZ;
    kboxpoints[2].x = hiX;
    kboxpoints[2].y = loY;
    kboxpoints[2].z = hiZ;
    kboxpoints[3].x = hiX;
    kboxpoints[3].y = loY;
    kboxpoints[3].z = loZ;
    kboxpoints[4].x = loX;
    kboxpoints[4].y = hiY;
    kboxpoints[4].z = hiZ;
    kboxpoints[5].x = loX;
    kboxpoints[5].y = hiY;
    kboxpoints[5].z = loZ;
    kboxpoints[6].x = loX;
    kboxpoints[6].y = loY;
    kboxpoints[6].z = hiZ;
    kboxpoints[7].x = loX;
    kboxpoints[7].y = loY;
    kboxpoints[7].z = loZ;

    bool inside = true;
    int step = 1;
    unsigned int mask = 1;
    int first = 0;
    unsigned int heightBits;
    memcpy(&heightBits, &HalfExtents.z, sizeof(heightBits));
    if (heightBits == 0) {
        step = 2;
        first = 1;
    }

    for (int i = 0; i < 6 && inside; ++i, mask <<= 1) {
        if (aPlanes.m_uiActivePlanes & mask) {
            bool allBehind = true;
            for (int j = first; j < 8 && allBehind; j += step) {
                const NiPoint3& point = kboxpoints[j];
                const NiPlane& plane = aPlanes.m_akCullingPlanes[i];
                const NiPoint3& normal = plane.m_kNormal;
                const float distance = point.x * normal.x + point.y * normal.y + point.z * normal.z - plane.m_fConstant;
                const int side = !(distance >= 0.0f) ? 2 : (distance > 0.0f ? 1 : 0);
                allBehind = side == 2;
            }
            inside = !allBehind;
        }
    }
    return inside;
}
}   // namespace f4m_141cac0d0

// @f4 0x141cac290
// BSMultiBoundAABB::WithinPlanes   bsmultiboundaabb.cpp:562
namespace f4m_141cac2a0 {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
}

class NiObject : public NiRefObject {};

class BSMultiBoundShape : public NiObject {
public:
  enum BSMBCullResult {};
  BSMBCullResult kCullResult;
};

extern const __m128 DAT_142e2eb30;
extern const __m128 DAT_142e2eb40;
extern const __m128 DAT_142e2eb50;
extern const __m128 DAT_142c66b00;

class __declspec(align(16)) BSMultiBoundAABB : public BSMultiBoundShape {
public:
  __declspec(align(16)) NiPoint3A Center;
  NiPoint3A HalfExtents;
  bool WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const;
};

static inline __m128 Load3(const NiPoint3 &p) {
  __m128 x = _mm_load_ss(&p.x);
  __m128 y = _mm_load_ss(&p.y);
  __m128 z = _mm_load_ss(&p.z);
  return _mm_movelh_ps(_mm_unpacklo_ps(x, y), z);
}

struct PlaneIterator {
  const DirectX::XMFLOAT4A* planes;
  unsigned index;
  __m128 Get() const { return _mm_load_ps(&planes[index].x); }
  void Advance() { ++index; }
};

// src: PC_PDB_2019 0x141cac2a0
bool BSMultiBoundAABB::WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const {
  __m128 xCorners[2];
  __m128 selection[2];
  __m128 extentLane[3];
  __m128 centerLane[3];
  __m128 zero = _mm_setzero_ps();
  __m128 extents = Load3(HalfExtents);
  __m128 center = Load3(Center);
  __m128 flat = _mm_cmpeq_ps(extents, zero);

  extentLane[2] = _mm_shuffle_ps(extents, extents, 0xaa);
  extentLane[1] = _mm_shuffle_ps(extents, extents, 0x55);
  extentLane[0] = _mm_shuffle_ps(extents, extents, 0);
  __m128 yDelta = _mm_mul_ps(extentLane[1], DAT_142e2eb50);
  __m128 zDelta = _mm_mul_ps(extentLane[2], DAT_142e2eb40);

  centerLane[2] = _mm_shuffle_ps(center, center, 0xaa);
  centerLane[1] = _mm_shuffle_ps(center, center, 0x55);
  centerLane[0] = _mm_shuffle_ps(center, center, 0);
  __m128 yCorners = _mm_add_ps(yDelta, centerLane[1]);
  __m128 zCorners = _mm_add_ps(zDelta, centerLane[2]);
  xCorners[0] = _mm_add_ps(centerLane[0], extentLane[0]);
  xCorners[1] = _mm_sub_ps(centerLane[0], extentLane[0]);

  // Apply the corner mask only when the Z half-extent is zero.
  selection[0] = _mm_and_ps(_mm_shuffle_ps(flat, flat, 0xaa), DAT_142e2eb30);
  selection[1] = _mm_and_ps(selection[0], DAT_142c66b00);

  PlaneIterator it = {apPlanes, 0};
  for (; it.index < 6; it.Advance()) {
    __m128 plane = it.Get();
    __m128 pz = _mm_shuffle_ps(plane, plane, 0xaa);
    __m128 pw = _mm_shuffle_ps(plane, plane, 0xff);
    __m128 px = _mm_shuffle_ps(plane, plane, 0);
    __m128 py = _mm_shuffle_ps(plane, plane, 0x55);

    __m128 yz = _mm_add_ps(zero, _mm_mul_ps(zCorners, pz));
    yz = _mm_add_ps(yz, _mm_mul_ps(yCorners, py));
    __m128 hi = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(px, xCorners[0]), yz), pw);
    hi = _mm_or_ps(_mm_andnot_ps(selection[0], hi), selection[1]);
    __m128 lo = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(px, xCorners[1]), yz), pw);
    lo = _mm_or_ps(_mm_andnot_ps(selection[0], lo), selection[1]);
    if (_mm_movemask_ps(_mm_cmplt_ps(hi, zero)) == 0xf &&
        _mm_movemask_ps(_mm_cmplt_ps(lo, zero)) == 0xf)
      return false;
  }
  return true;
}
}   // namespace f4m_141cac2a0

// @f4 0x141cac4f0
// BSMultiBoundAABB::GetNiBound   bsmultiboundaabb.cpp:772
namespace f4m_141cac500 {
struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint8_t unknown02c[4];
    __m128 vector030;
};

struct Result
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    float unknown00c;
};

extern __m128 DirectX_g_XMInfinity;

void BSMultiBoundAABB_GetNiBound(Object* object, Result* result)
{
    __m128 sum = object->vector030;
    sum = _mm_mul_ps(sum, sum);
    __m128 scratch = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, scratch);
    scratch = _mm_shuffle_ps(scratch, scratch, 0x55);
    sum = _mm_add_ss(sum, scratch);
    sum = _mm_shuffle_ps(sum, sum, 0);
    scratch = _mm_sqrt_ps(sum);
    __m128 mask = _mm_load_ps((const float*)&DirectX_g_XMInfinity);
    result->unknown000 = object->unknown020;
    result->unknown004 = object->unknown024;
    result->unknown008 = object->unknown028;
    _mm_store_ss(&result->unknown00c, _mm_and_ps(_mm_cmpneq_ps(mask, scratch), scratch));
}
}   // namespace f4m_141cac500

// @f4 0x141cac8f0
// CreateNS_BSMultiBoundAABB::Create   bsmultiboundaabb.cpp:150
namespace f4m_141cac900 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor(unsigned __int64);

void CreateNS_BSMultiBoundAABB_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x40, 0x10, true);
	if (r1)
	{
	BSMultiBoundAABB_ctor(r1);
	return;
	}
}
}   // namespace f4m_141cac900

// @f4 0x141cac970
// DirectX::XMVectorSwizzle   directxmathvector.inl:1230
namespace f4m_141cac980 {
__m128 DirectX_XMVectorSwizzle(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    __m128 vectorValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1)) = value61;
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 4) = value151;
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg4)) * 4));
    const uint32_t value321 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg5)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 8) = value251;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 12) = value321;
    const __m128 value431 = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uintptr_t>(&vectorValue1)));
    return value431;
}
}   // namespace f4m_141cac980

// @f4 0x142af4610
// `dynamic initializer for 'BSMultiBoundAABB::ms_RTTI''   bsmultiboundaabb.cpp:31
namespace f4m_142af4620 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundAABB_ms_RTTI;
extern TypeInfo BSMultiBoundShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundAABB type by name.  src: STRING "BSMultiBoundAABB"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundAABB_ms_RTTI, "BSMultiBoundAABB", &BSMultiBoundShape_ms_RTTI);
}
}   // namespace f4m_142af4620
