#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include <math.h>
#include <cstdint>
#include <windows.h>
#include <Windows.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141811840
// hkgpConvexHull::BuildConfig::BuildConfig   hkgpconvexhull.cpp:38
namespace f4m_141811850 {
// src: PC_PDB_2019 0x141811850 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_01
{
    hkBool_01() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x2];
};

struct hkBool_08
{
    hkBool_08() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_09
{
    hkBool_09() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_0A
{
    hkBool_0A() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0B
{
    hkBool_0B() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_0C
{
    hkBool_0C() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0D
{
    hkBool_0D() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0E
{
    hkBool_0E() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

namespace hkgpConvexHull {
class BuildConfig
{
public:
    BuildConfig();

    hkBool m_allowLowerDimensions;   // 00 hkBool
    hkBool_01 m_alwaysComputeProjectionPlane;   // 01 hkBool
    float m_minCosAngle;   // 04
    hkBool_08 m_setSourceIndices;   // 08 hkBool
    hkBool_09 m_buildIndices;   // 09 hkBool
    hkBool_0A m_buildMassProperties;   // 0A hkBool
    hkBool_0B m_sortInputs;   // 0B hkBool
    hkBool_0C m_internalInputs;   // 0C hkBool
    hkBool_0D m_checkForDegeneratedMassProperties;   // 0D hkBool
    hkBool_0E m_ensurePlaneEnclosing;   // 0E hkBool
};
}


hkgpConvexHull::BuildConfig::BuildConfig()
    : m_allowLowerDimensions(), m_alwaysComputeProjectionPlane(), m_minCosAngle(0.999989986f), m_setSourceIndices(), m_buildIndices(), m_buildMassProperties(), m_sortInputs(), m_internalInputs(), m_checkForDegeneratedMassProperties(), m_ensurePlaneEnclosing()
{
}
}   // namespace f4m_141811850

// @f4 0x141811870
// hkgpConvexHull::SimplifyConfig::SimplifyConfig   hkgpconvexhull.cpp:48
namespace f4m_141811880 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
    unsigned short m10; // +0x10
};


Object* hkgpConvexHull_SimplifyConfig_ctor(Object* apArg1)
{
    apArg1->m0 = 0xffffffff;
    apArg1->m4 = 1;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_141811880

// @f4 0x141811890
// hkgpConvexHull::AbsoluteScaleConfig::AbsoluteScaleConfig   hkgpconvexhull.cpp:55
namespace f4m_1418118a0 {
// src: PC_PDB_2019 0x1418118a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hkgpConvexHull {
class AbsoluteScaleConfig
{
public:
    AbsoluteScaleConfig();

    struct { uint32_t unk00; } m_method;   // 00 hkgpConvexHull::AbsoluteScaleConfig::Method
    float m_minComDistance;   // 04
    float m_featurePreservationFactor;   // 08
};
}


hkgpConvexHull::AbsoluteScaleConfig::AbsoluteScaleConfig()
{
    m_method.unk00 = (uint32_t)0x1;
    m_minComDistance = 9.99999975e-06f;
    m_featurePreservationFactor = 0.0f;
}
}   // namespace f4m_1418118a0

// @f4 0x1418118b0
// hkgpConvexHull::hkgpConvexHull   hkgpconvexhull.cpp:63
namespace f4m_1418118c0 {
// src: PC_PDB_2019 0x1418118c0 (declaration types; members are read and written at byte offsets)

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t DAT_142dcb148[];
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);
uint8_t* hkgpConvexHullImpl_ctor(uint8_t*);

uint64_t hkgpConvexHull_ctor(uint8_t* a0)
{
    uint8_t* v0;
    uint32_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint8_t* r6;
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142dcb148;
    t0 = hkMemoryRouter_s_memoryRouter;
    r1 = TlsGetValue(t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x58);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    r4 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8))(t2, 0x1f0);
    t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8);
    if ((r4 != (uint64_t)0)) {
        r6 = hkgpConvexHullImpl_ctor((uint8_t*)r4);
        v0 = r6;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(a0 + 0x10) = (uint64_t)v0;
    *(uint64_t*)(v0 + 0x10) = (uint64_t)a0;
    *(uint64_t*)(a0 + 0x18) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    return (uint64_t)a0;
}
}   // namespace f4m_1418118c0

// @f4 0x141811920
// hkgpConvexHull::~hkgpConvexHull   hkgpconvexhull.cpp:71
namespace f4m_141811930 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142dcb148[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkgpConvexHull_deleteUserObject(uint64_t);
extern void hkgpConvexHullImpl_dtor(uint64_t);

void hkgpConvexHull_dtor(uint64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dcb148);
  if (value1 != 0) {
    hkgpConvexHullImpl_dtor((uint64_t)(value1));
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x1f0));
  }
  hkgpConvexHull_deleteUserObject((uint64_t)(argument1));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_141811930

// @f4 0x1418119d0
// hkgpConvexHull::reset   hkgpconvexhull.cpp:77
namespace f4m_1418119e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHull_deleteUserObject(void*);
void hkgpConvexHullImpl_reset(void*, int);

void hkgpConvexHull_reset(Object* apArg1)
{
    hkgpConvexHullImpl_reset(apArg1->m10, 0);
    hkgpConvexHull_deleteUserObject(apArg1);
}
}   // namespace f4m_1418119e0

// @f4 0x141811a00
// hkgpConvexHull::clone   hkgpconvexhull.cpp:83
namespace f4m_141811a10 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_141811a10;
struct Object2_141811a10;
struct Object3_141811a10;
struct hkgpConvexHull;
struct Object5_141811a10;
struct Object6_141811a10;

struct Object_141811a10
{
    uint8_t pad0[0x58];
    Object2_141811a10* m58; // +0x58
};

struct Object2_141811a10
{
    virtual void vf0();
    virtual void* vf1(int);
    virtual void* vf2(void*, int);
};

struct Object3_141811a10
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct hkgpConvexHull
{
    Object3_141811a10* clone() const;
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    Object6_141811a10* m20; // +0x20
};

struct Object5_141811a10
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object6_141811a10
{
    virtual void vf0();
    virtual void* vf1();
};

extern int hkMemoryRouter_s_memoryRouter;
Object3_141811a10* hkgpConvexHull_ctor(void*);
void* hkgpConvexHullImpl_dtor(void*);
Object5_141811a10* hkgpConvexHullImpl_clone(void*);
extern "C" __declspec(dllimport) Object_141811a10* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141811a10
Object3_141811a10* hkgpConvexHull::clone() const
{
    Object_141811a10* result = (Object_141811a10*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0x28);
    Object3_141811a10* value5;
    if (result2 != 0)
    {
        Object3_141811a10* result3 = (Object3_141811a10*)hkgpConvexHull_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    void* value10 = value5->m10;
    if (value5->m10 != 0)
    {
        void* value6 = value5->m10;
        hkgpConvexHullImpl_dtor(value5->m10);
        Object_141811a10* result5 = (Object_141811a10*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->vf2(value6, 0x1f0);
        value10 = value6;
    }
    value5->m10 = 0;
    Object5_141811a10* result7 = (Object5_141811a10*)hkgpConvexHullImpl_clone(this->m10);
    value5->m10 = result7;
    result7->m10 = value5;
    value5->m18 = this->m18;
    if (this->m20 != 0)
    {
        void* result8 = this->m20->vf1();
        value5->m20 = result8;
        return value5;
    }
    value5->m20 = 0;
    return value5;
}
}   // namespace f4m_141811a10

// @f4 0x141811b00
// hkgpConvexHull::deleteUserObject   hkgpconvexhull.cpp:105
namespace f4m_141811b10 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkgpConvexHull_deleteUserObject(int64_t argument1)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x20);
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  *(uint64_t *)(argument1 + 0x20) = 0;
  return;
}
}   // namespace f4m_141811b10

// @f4 0x141811b30
// hkgpConvexHull::build   hkgpconvexhull.cpp:126
namespace f4m_141811b40 {
extern void hkgpConvexHullImpl_build(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkgpConvexHull_build(int64_t argument1,uint64_t argument2,uint64_t argument3,uint32_t *argument4)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x10);
  *value1 = *argument4;
  value1[1] = argument4[1];
  value1[2] = argument4[2];
  value1[3] = argument4[3];
  hkgpConvexHullImpl_build((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_141811b40

// @f4 0x141811b80
// hkgpConvexHull::build   hkgpconvexhull.cpp:132
namespace f4m_141811b90 {
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig;
    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);
};

// src: PC_PDB_2019 0x141811b90
int hkgpConvexHull::build(const hkStridedVertices& vertices, const BuildConfig& config)
{
    if (vertices.m_striding == sizeof(hkVector4f) && (reinterpret_cast<hkUlong>(vertices.m_vertices) & 15) == 0) {
        return build(reinterpret_cast<const hkVector4f*>(vertices.m_vertices), vertices.m_numVertices, config);
    } else {
        const hkReal* vertex = vertices.m_vertices;
        hkArrayBase<hkVector4f> positions;
        positions._setSize(hkContainerHeapAllocator::s_alloc, vertices.m_numVertices);
        for (int i = 0; i < vertices.m_numVertices; ++i) {
            positions[i].load<3, HK_IO_BYTE_ALIGNED>(vertex);
            positions[i].zeroComponent<3>();
            vertex = reinterpret_cast<const hkReal*>(reinterpret_cast<const char*>(vertex) + vertices.m_striding);
        }
        const int result = build(positions.getSize() ? positions.begin() : 0, positions.getSize(), config);
        positions._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
        return result;
    }
}
}   // namespace f4m_141811b90

// @f4 0x141811ce0
// hkgpConvexHull::buildPlanar   hkgpconvexhull.cpp:164
namespace f4m_141811cf0 {
struct Vec4_141811cf0
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t unk08;                   
    uint32_t unk0c;                   
};

struct TargetObject_141811cf0
{
    Vec4_141811cf0 vec00;             
    uint8_t unk10[0xf0];              
    __m128 vec100;                    
};

struct RootObject_141811cf0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    TargetObject_141811cf0* target;   
};

void hkgpConvexHullImpl_build(TargetObject_141811cf0* target, void* arg2, void* arg3, bool flag, void* extra);

void hkgpConvexHull_buildPlanar(RootObject_141811cf0* root, void* arg2, void* arg3,
                   __m128* arg4, Vec4_141811cf0* arg5)
{
    root->target->vec00 = *arg5;
    root->target->vec100 = *arg4;
    hkgpConvexHullImpl_build(root->target, arg2, arg3, true, 0);
}
}   // namespace f4m_141811cf0

// @f4 0x141812df0
// hkgpConvexHull::simplify   hkgpconvexhull.cpp:467
namespace f4m_141812e00 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_simplify(void*, void*);

void* hkgpConvexHull_simplify(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_simplify(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_141812e00

// @f4 0x141812e20
// hkgpConvexHull::ensureContainment   hkgpconvexhull.cpp:472
namespace f4m_141812e30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_ensureContainment(void*, void*);

void* hkgpConvexHull_ensureContainment(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_ensureContainment(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_141812e30

// @f4 0x141812e50
// hkgpConvexHull::decimateVertices   hkgpconvexhull.cpp:477
namespace f4m_141812e60 {
class hkgpConvexHullImpl
{
public:
    bool decimateVertices(int maxVertices, bool ensureContainment, bool optimizeGeometry);
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool decimateVertices(int maxVertices, hkBool ensureContainment, hkBool optimizeGeometry);

private:
    hkgpConvexHullImpl* m_impl;
};

// src: PC_PDB_2019 0x141812e60
hkBool hkgpConvexHull::decimateVertices(int maxVertices, hkBool ensureContainment, hkBool optimizeGeometry)
{
    return m_impl->decimateVertices(maxVertices, ensureContainment, optimizeGeometry);
}
}   // namespace f4m_141812e60

// @f4 0x141818bd0
// hkgpConvexHull::buildIndices   hkgpconvexhull.cpp:1877
namespace f4m_141818be0 {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x4];
    float m4; // +0x4
    uint8_t pad8[0x1e6];
    unsigned char m1ee; // +0x1ee
};

void hkgpConvexHullImpl_buildIndices(void*, float, unsigned char);

void hkgpConvexHull_buildIndices(Object* apArg1, float apArg2, unsigned char apArg3, Tag)
{
    if (apArg3 != 0)
    {
        apArg1->m10->m1ee = 0;
    }
    apArg1->m10->m4 = apArg2;
    hkgpConvexHullImpl_buildIndices(apArg1->m10, apArg2, apArg3);
}
}   // namespace f4m_141818be0

// @f4 0x141818c30
// hkgpConvexHull::buildMassProperties   hkgpconvexhull.cpp:1889
namespace f4m_141818c40 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_buildMassProperties(void*, void*);

void* hkgpConvexHull_buildMassProperties(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_buildMassProperties(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_141818c40

// @f4 0x141818c60
// hkgpConvexHull::hasMassProperties   hkgpconvexhull.cpp:1894
namespace f4m_141818c70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1ec];
    unsigned char m1ec; // +0x1ec
};

struct Object3
{
    unsigned char m0; // +0x0
};


void* hkgpConvexHull_hasMassProperties(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m10->m1ec;
    return apArg2;
}
}   // namespace f4m_141818c70

// @f4 0x141818c80
// hkgpConvexHull::hasValidMassProperties   hkgpconvexhull.cpp:1899
namespace f4m_141818c90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1ec];
    unsigned char m1ec; // +0x1ec
    unsigned char m1ed; // +0x1ed
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object3* hkgpConvexHull_hasValidMassProperties(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m10->m1ec != 0)
    {
        if (apArg1->m10->m1ed == 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141818c90

// @f4 0x141818d80
// hkgpConvexHull::isPointInside   hkgpconvexhull.cpp:1914
namespace f4m_141818d90 {
struct Holder_141818d90 {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

bool hkgpConvexHullImpl_isPointInside(void* inner, void* arg, bool flag, float value);

bool* hkgpConvexHull_isPointInside(Holder_141818d90* holder, bool* result, void* arg, bool flag, float value)
{
    bool r = hkgpConvexHullImpl_isPointInside(holder->inner, arg, flag != 0, value);
    *result = r;
    return result;
}
}   // namespace f4m_141818d90

// @f4 0x141818dc0
// hkgpConvexHull::clipLine   hkgpconvexhull.cpp:1919
namespace f4m_141818dd0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

class hkVector4f { public: __m128 m_quad; };

class hkgpConvexHullImpl
{
public:
    bool clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const;
};

class hkReferencedObject { public: virtual ~hkReferencedObject(); int m_a; int m_b; };

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const;
    hkgpConvexHullImpl* m_data;
};

// src: PC_PDB_2019 0x141818dd0
hkBool hkgpConvexHull::clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const
{
    return m_data->clipLine(a, b, t0, t1, epsilon);
}
}   // namespace f4m_141818dd0

// @f4 0x141818e10
// hkgpConvexHull::maximumDistanceToPlanes   hkgpconvexhull.cpp:1924
namespace f4m_141818e20 {
// This unit's copy of the integer vector constant table.
#define g_intVectorConstants g_intVectorConstants_f
extern "C" { extern __declspec(align(16)) const unsigned int g_intVectorConstants_f[][4]; }

class hkgpConvexHull
{
public:
	int getNumPlanes() const;
	const hkVector4f& getPlane(int index) const;
	hkSimdFloat32 maximumDistanceToPlanes(const hkVector4f& point, int* planeIndexOut) const;
};

// src: PC_PDB_2019 0x141818e20
hkSimdFloat32 hkgpConvexHull::maximumDistanceToPlanes(const hkVector4f& point, int* planeIndexOut) const
{
	hkSimdFloat32 maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
	hkIntVector current; current.setZero();
	hkIntVector index; index.splatImmediate32<-1>();
	const hkIntVector one = hkIntVector::getConstant<HK_QUADINT_1>();
	for (int i = 0; i < getNumPlanes(); ++i)
	{
		const hkSimdFloat32 distance = getPlane(i).dot4xyz1(point);
		const hkVector4fComparison better = maxDistance.less(distance);
		maxDistance.setSelect(better, distance, maxDistance);
		index.setSelect(better, current, index);
		current.setAddU32(one, current);
	}
	if (planeIndexOut)
	{
		index.store<1>((hkUint32*)planeIndexOut);
	}
	return maxDistance;
}
}   // namespace f4m_141818e20

// @f4 0x141818f40
// hkgpConvexHull::getConfiguration   hkgpconvexhull.cpp:1967
namespace f4m_141818f50 {
// hkgpConvexHull_getConfiguration: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkgpConvexHull_getConfiguration(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141818f50

// @f4 0x141818f50
// hkgpConvexHull::getDimensions   hkgpconvexhull.cpp:1972
namespace f4m_141818f60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1e0];
    int m1e0; // +0x1e0
};


int hkgpConvexHull_getDimensions(Object* apArg1)
{
    return apArg1->m10->m1e0;
}
}   // namespace f4m_141818f60

// @f4 0x141819220
// hkgpConvexHull::getOrientedBoundingBox   hkgpconvexhull.cpp:2037
namespace f4m_141819230 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_getOrientedBoundingBox(void*);

void hkgpConvexHull_getOrientedBoundingBox(Object* apArg1)
{
    hkgpConvexHullImpl_getOrientedBoundingBox(apArg1->m10);
}
}   // namespace f4m_141819230

// @f4 0x141819230
// hkgpConvexHull::getOrientedRectangle   hkgpconvexhull.cpp:2042
namespace f4m_141819240 {
struct hkVector4f {
  __m128 m_quad;
};

struct hkTransformf {
  hkVector4f m_rotation[3];
  hkVector4f m_translation;
};

struct hkgpConvexHullImpl;
void hkgpConvexHullImpl_getOrientedRectangle(hkgpConvexHullImpl* a_impl, hkVector4f* a_result, hkVector4f const* a_projection, hkVector4f* a_halfExtents, hkTransformf* a_transform);

// src: PC_PDB_2019 0x141819240
struct hkgpConvexHull {
  void* unk00;
  void* unk08;
  hkgpConvexHullImpl* m_data;  // 10

  void getOrientedRectangle(hkVector4f const& projectionPlane, hkVector4f& halfExtents, hkTransformf& worldTransform) const;
};

void hkgpConvexHull::getOrientedRectangle(hkVector4f const& projectionPlane, hkVector4f& halfExtents, hkTransformf& worldTransform) const
{
  hkVector4f result[1];
  hkgpConvexHullImpl_getOrientedRectangle(m_data, result, &projectionPlane, &halfExtents, &worldTransform);
}
}   // namespace f4m_141819240

// @f4 0x141819280
// hkgpConvexHull::getProjectionPlane   hkgpconvexhull.cpp:2052
namespace f4m_141819290 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};


void* hkgpConvexHull_getProjectionPlane(Object* apArg1)
{
    return &apArg1->m10->m100;
}
}   // namespace f4m_141819290

// @f4 0x1418192a0
// hkgpConvexHull::getNumPlanes   hkgpconvexhull.cpp:2057
namespace f4m_1418192b0 {
extern "C" {
    extern const char DAT_142dcb1b0[];
    extern const char DAT_142dcb200[];
}

struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x70];
    int m70;
    uint8_t pad74[0x174];
    int m1e8;
    uint8_t pad1ec[0x2];
    uint8_t m1ee;
};

class hkErrStream
{
public:
    virtual ~hkErrStream();
};

void hkErrStream_ctor(void* stream, void* buffer, int size);
int hkError_messageError(int id, void* buffer, const char* file, int line);
void* hkOstream_op_shift_left(void* stream, const char* text);
void* hkOstream_op_shift_left_2(void* stream, unsigned int value);
void hkErrStream_dtor(void* stream);

int hkgpConvexHull_getNumPlanes(Object* apArg1)
{
    uint8_t buffer[0x200];
    uint8_t streamStorage[0x20];

    if (apArg1->m10->m1ee == 0)
    {
        Object2* value = apArg1->m10;
        hkErrStream_ctor(streamStorage, buffer, 0x200);
        void* stream = hkOstream_op_shift_left(streamStorage, "No index available (");
        stream = hkOstream_op_shift_left_2(stream, value->m1e8);
        hkOstream_op_shift_left(stream, DAT_142dcb1b0);
        int result = hkError_messageError(0x79f9d886, buffer, DAT_142dcb200, 0x166);
        if (result != 0)
            __debugbreak();
        hkErrStream_dtor(streamStorage);
    }

    return apArg1->m10->m70;
}
}   // namespace f4m_1418192b0

// @f4 0x141819370
// hkgpConvexHull::getPlane   hkgpconvexhull.cpp:2063
namespace f4m_141819380 {
struct Element_141819380
{
    uint64_t unk00;                  
    uint64_t unk08;                  
};

struct Inner_141819380
{
    uint8_t unk000[0x68];            
    Element_141819380* data;         
    uint8_t unk070[0x178];           
    uint32_t indexValue;             
    uint8_t unk1ec[2];               
    uint8_t flag;                    
};

struct Outer_141819380
{
    uint8_t unk000[0x10];            
    Inner_141819380* inner;          
};

struct StringBuilder_141819380
{
    uint8_t unk000[0x20];            
};

extern const char DAT_142dcb1b0[];
extern char DAT_142dcb200;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_op_shift_left(void*, const char*);
void* hkOstream_op_shift_left_2(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void*);

Element_141819380* hkgpConvexHull_getPlane(Outer_141819380* outer, int index)
{
    Inner_141819380* inner = outer->inner;
    if (!inner->flag)
    {
        StringBuilder_141819380 builder;
        char buffer[0x200];
        hkErrStream_ctor(&builder, buffer, 0x200);
        StringBuilder_141819380* result = reinterpret_cast<StringBuilder_141819380*>(hkOstream_op_shift_left(&builder, "No index available ("));
        result = reinterpret_cast<StringBuilder_141819380*>(hkOstream_op_shift_left_2(result, inner->indexValue));
        result = reinterpret_cast<StringBuilder_141819380*>(hkOstream_op_shift_left(result, DAT_142dcb1b0));
        if (hkError_messageError(0x79f9d886, buffer, reinterpret_cast<const char*>(&DAT_142dcb200), 0x166) != 0)
            __debugbreak();
        hkErrStream_dtor(&builder);
    }
    return &outer->inner->data[index];
}
}   // namespace f4m_141819380

// @f4 0x141819430
// hkgpConvexHull::getNumVertices   hkgpconvexhull.cpp:2069
namespace f4m_141819440 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};


int hkgpConvexHull_getNumVertices(Object* apArg1)
{
    return apArg1->m10->m38;
}
}   // namespace f4m_141819440

// @f4 0x141819440
// hkgpConvexHull::getFirstVertex   hkgpconvexhull.cpp:2074
namespace f4m_141819450 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* hkgpConvexHull_getFirstVertex(Object* apArg1)
{
    return apArg1->m10->m30;
}
}   // namespace f4m_141819450

// @f4 0x141819450
// hkgpConvexHull::getIndex   hkgpconvexhull.cpp:2079
namespace f4m_141819460 {
extern char DAT_142dcb198[];
extern char DAT_142dcb1b0[];
extern char DAT_142dcb200[];

struct hkErrStream_141819460 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct hkgpConvexHullImpl_141819460 {
    uint64_t unk000[0x1e8 / 8];
    int32_t index;
    uint8_t pad1ec[2];
    uint8_t hasIndex;
};

struct hkgpConvexHullResult_141819460 {
    uint64_t unk00[6];
    uint32_t unk30;
    int32_t result;
};

class hkReferencedObject {};

class hkgpConvexHull_819460 {
public:
    struct Vertex {};

private:
    hkReferencedObject base00;
    uint64_t pad08[1];
    hkgpConvexHullImpl_141819460* m_data;
    void* m_userData;
    void* m_userObject;

public:
    int getIndex(Vertex const* vertex) const;
};

extern "C" void hkErrStream_ctor(hkErrStream_141819460* stream, void* buffer, int size);
extern "C" hkErrStream_141819460* hkOstream_op_shift_left(hkErrStream_141819460* stream, const char* text);
extern "C" hkErrStream_141819460* hkOstream_op_shift_left_2(hkErrStream_141819460* stream, uint32_t value);
extern "C" int hkError_messageError(uint32_t id, const char* message, const char* source, int line);
extern "C" void hkErrStream_dtor(hkErrStream_141819460* stream);

// src: PC_PDB_2019 0x141819460
int hkgpConvexHull_819460::getIndex(Vertex const* vertex) const
{
    hkgpConvexHullImpl_141819460* data = m_data;
    hkgpConvexHullResult_141819460* result = (hkgpConvexHullResult_141819460*)vertex;
    if (data->hasIndex == 0) {
        hkErrStream_141819460 stream;
        char buffer[0x200];
        hkErrStream_ctor(&stream, buffer, 0x200);
        hkErrStream_141819460* out = hkOstream_op_shift_left(&stream, DAT_142dcb198);
        out = hkOstream_op_shift_left_2(out, (uint32_t)data->index);
        hkOstream_op_shift_left(out, DAT_142dcb1b0);
        if (hkError_messageError(0x79f9d886, buffer, DAT_142dcb200, 0x166))
            __debugbreak();
        hkErrStream_dtor(&stream);
        return result->result;
    }
    return result->result;
}
}   // namespace f4m_141819460

// @f4 0x141819510
// hkgpConvexHull::getNext   hkgpconvexhull.cpp:2085
namespace f4m_141819520 {
// src: PC_PDB_2019 0x141819520  hkgpConvexHull::getNext
void* hkgpConvexHull_getNext(void* self, void* vertex)
{
    return *(void**)vertex;
}
}   // namespace f4m_141819520

// @f4 0x141819520
// hkgpConvexHull::getPosition   hkgpconvexhull.cpp:2090
namespace f4m_141819530 {
class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct Vertex;
    class IUserObject;

    hkVector4f getPosition(const Vertex* vertex) const;

private:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PC_PDB_2019 0x141819530
hkVector4f hkgpConvexHull::getPosition(const Vertex* vertex) const
{
    const unsigned char* impl = reinterpret_cast<const unsigned char*>(m_data);
    const hkVector4f& offset = *reinterpret_cast<const hkVector4f*>(impl + 0x110);
    const hkVector4f& scale = *reinterpret_cast<const hkVector4f*>(impl + 0x130);
    const unsigned char* storage = reinterpret_cast<const unsigned char*>(vertex);
    const int* quantized = reinterpret_cast<const int*>(storage + 0x20);
    hkIntVector coordinates;
    coordinates.set(quantized[0], quantized[1], quantized[2], 0);
    hkVector4f position;
    coordinates.convertS32ToF32(position);
    hkVector4f xyz;
    xyz.setXYZ_0(position);
    position.setAddMul(offset, xyz, scale);
    return position;
}
}   // namespace f4m_141819530

// @f4 0x141819580
// hkgpConvexHull::getSourcePosition   hkgpconvexhull.cpp:2095
namespace f4m_141819590 {
struct V_141819590 { char pad[16]; float v[4]; };
struct Obj_141819590 { const float* hkgpConvexHull_getSourcePosition(const V_141819590* v) const; };
const float* Obj_141819590::hkgpConvexHull_getSourcePosition(const V_141819590* v) const { return v->v; }
}   // namespace f4m_141819590

// @f4 0x141819590
// hkgpConvexHull::getNumTriangles   hkgpconvexhull.cpp:2100
namespace f4m_1418195a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    int m50; // +0x50
};


int hkgpConvexHull_getNumTriangles(Object* apArg1)
{
    return apArg1->m10->m50;
}
}   // namespace f4m_1418195a0

// @f4 0x1418195a0
// hkgpConvexHull::getFirstTriangle   hkgpconvexhull.cpp:2105
namespace f4m_1418195b0 {
class hkgpConvexHullImpl;

// Havok convex hull builder; only the members this file touches are named.
class hkgpConvexHull
{
public:
    struct Triangle;

    Triangle* getFirstTriangle() const;

    void* m_vtable;              // hkReferencedObject base
    unsigned int m_memSizeAndRefCount;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

// Implementation data: the triangle list head sits at +0x48.
class hkgpConvexHullImpl
{
public:
    char m_pad[0x48];
    hkgpConvexHull::Triangle* m_firstTriangle;
};

// src: PC_PDB_2019 0x1418195b0
// Returns the first triangle of the hull's triangle list.
hkgpConvexHull::Triangle* hkgpConvexHull::getFirstTriangle() const
{
    return m_data->m_firstTriangle;
}
}   // namespace f4m_1418195b0

// @f4 0x1418195b0
// hkgpConvexHull::getIndex   hkgpconvexhull.cpp:2110
namespace f4m_1418195c0 {
struct hkgpConvexHullImpl {
    uint8_t data[0x1e8];
    uint32_t index;
    uint16_t field1ec;
    uint8_t hasError;
};

struct hkgpConvexHull_8195c0 {
    uint8_t base[0x10];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

    struct Triangle {
        uint8_t data;
    };

    int getIndex(const Triangle* triangle) const;
};

struct hkErrStream {
    uint8_t data[0x20];
};

extern char DAT_142dcb1b0[];
extern char DAT_142dcb200[];

void hkErrStream_ctor(hkErrStream* stream, void* buffer, int size);
void hkErrStream_dtor(hkErrStream* stream);
hkErrStream& hkOstream_op_shift_left(hkErrStream& stream, const char* text);
hkErrStream& hkOstream_op_shift_left_2(hkErrStream& stream, uint32_t value);
int hkError_messageError(uint32_t code, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x1418195c0
int hkgpConvexHull_8195c0::getIndex(const Triangle* triangle) const
{
    hkgpConvexHullImpl* impl = m_data;
    if (impl->hasError == 0) {
        hkErrStream stream;
        char buffer[0x200];
        hkErrStream_ctor(&stream, buffer, 0x200);
        hkErrStream& out = hkOstream_op_shift_left(stream, "No index available (");
        hkErrStream& out2 = hkOstream_op_shift_left_2(out, impl->index);
        hkOstream_op_shift_left(out2, DAT_142dcb1b0);
        if (hkError_messageError(0x79f9d886, buffer, DAT_142dcb200, 0x166) != 0)
            __debugbreak();
        hkErrStream_dtor(&stream);
    }
    return *(const int*)((const uint8_t*)triangle + 0x64);
}
}   // namespace f4m_1418195c0

// @f4 0x141819670
// hkgpConvexHull::getNext   hkgpconvexhull.cpp:2116
namespace f4m_141819680 {
// src: PC_PDB_2019 0x141819680  hkgpConvexHull::getNext
void* hkgpConvexHull_getNext_2(void* self, void* triangle)
{
    return *(void**)triangle;
}
}   // namespace f4m_141819680

// @f4 0x141819680
// hkgpConvexHull::getPlaneIndex   hkgpconvexhull.cpp:2121
namespace f4m_141819690 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x1e8];
    int m1e8;
    uint8_t pad1ec[0x2];
    uint8_t m1ee;
};

struct Object3
{
    uint8_t pad0[0x58];
    int m58;
};

extern "C" char DAT_142dcb1b0[];
extern "C" char DAT_142dcb200[];
extern "C" int hkError_messageError(int, void*, const char*, int);
extern "C" void hkErrStream_ctor(void*, void*, int);
extern "C" void hkErrStream_dtor(void*);
extern "C" void* hkOstream_op_shift_left(void*, const char*);
extern "C" void* hkOstream_op_shift_left_2(void*, int);

int hkgpConvexHull_getPlaneIndex(Object* apArg1, Object3* apArg2)
{
    unsigned char tmp[512];
    unsigned char tmp2[32];

    if (apArg1->m10->m1ee == 0)
    {
        Object2* value = apArg1->m10;
        hkErrStream_ctor(tmp2, tmp, 0x200);
        void* result2 = hkOstream_op_shift_left(tmp2, "No index available (");
        void* result3 = hkOstream_op_shift_left_2(result2, value->m1e8);
        hkOstream_op_shift_left(result3, DAT_142dcb1b0);
        int result5 = hkError_messageError(0x79f9d886, tmp, DAT_142dcb200, 0x166);
        if (result5 != 0)
            __debugbreak();
        hkErrStream_dtor(tmp2);
    }

    return apArg2->m58;
}
}   // namespace f4m_141819690

// @f4 0x141819740
// hkgpConvexHull::getPlaneEquation   hkgpconvexhull.cpp:2127
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141819750 {
// Use the Havok constants referenced by this translation unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkgpConvexHull
{
public:
    struct Vertex;
    struct Triangle;

    Vertex* getVertex(const Triangle* triangle, int corner) const;
    const hkVector4f& getSourcePosition(const Vertex* vertex) const;
    hkVector4f getPlaneEquation(const Triangle* triangle) const;
};

// src: PC_PDB_2019 0x141819750
hkVector4f hkgpConvexHull::getPlaneEquation(const Triangle* triangle) const
{
    hkVector4f origin = getSourcePosition(getVertex(triangle, 0));
    hkVector4f edgeA;
    edgeA.setSub(getSourcePosition(getVertex(triangle, 1)), origin);
    hkVector4f edgeB;
    edgeB.setSub(getSourcePosition(getVertex(triangle, 2)), origin);

    const int yzxw = _MM_SHUFFLE(3, 0, 2, 1);
    const __m128 a = edgeA.m_quad;
    const __m128 b = edgeB.m_quad;
    const __m128 forward = _mm_mul_ps(_mm_shuffle_ps(b, b, yzxw), a);
    const __m128 reverse = _mm_mul_ps(_mm_shuffle_ps(a, a, yzxw), b);
    const __m128 cross = _mm_sub_ps(forward, reverse);
    hkVector4f plane;
    plane.m_quad = _mm_shuffle_ps(cross, cross, yzxw);
    plane.normalize<3>();

    origin.mul(plane);
    const hkSimdFloat32 offset = -origin.horizontalAdd<3>();
    plane.setXYZ_W(plane, offset);
    return plane;
}
}   // namespace f4m_141819750
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141819890
// hkgpConvexHull::getVertex   hkgpconvexhull.cpp:2138
namespace f4m_1418198a0 {
class hkgpConvexHull
{
public:
    struct Triangle;
    struct Vertex;

    Vertex* getVertex(const Triangle* triangle, int index) const;
};

// The implementation's triangle behind the public handle: list links, then its three corner vertices.
struct hkgpConvexHullTriangle
{
    hkgpConvexHullTriangle* m_prev;
    hkgpConvexHullTriangle* m_next;
    hkgpConvexHull::Vertex* m_vertices[3];
};

// src: PC_PDB_2019 0x1418198a0
// Corner `index` (0-2) of a hull triangle.
hkgpConvexHull::Vertex* hkgpConvexHull::getVertex(const Triangle* triangle, int index) const
{
    return reinterpret_cast<const hkgpConvexHullTriangle*>(triangle)->m_vertices[index];
}
}   // namespace f4m_1418198a0

// @f4 0x1418198a0
// hkgpConvexHull::getNeighbour   hkgpconvexhull.cpp:2144
namespace f4m_1418198b0 {
struct UnkObject_1418198b0 {
    uint8_t unk00[0x28];
    uint64_t entries[1];
};

uint64_t hkgpConvexHull_getNeighbour(UnkObject_1418198b0* unused, UnkObject_1418198b0* obj, int index)
{
    return obj->entries[index] & 0xfffffffffffffffcULL;
}
}   // namespace f4m_1418198b0

// @f4 0x1418198c0
// hkgpConvexHull::getWidth   hkgpconvexhull.cpp:2151
namespace f4m_1418198d0 {
class hkVector4f
{
public:
    template <int I> void zeroComponent();
    __m128 m_quad;
};

template <>
inline void hkVector4f::zeroComponent<3>()
{
    m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
}

class hkSimdFloat32
{
public:
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& other) : m_real(other.m_real) {}
    hkSimdFloat32 operator-(const hkSimdFloat32& r) const
    {
        hkSimdFloat32 out;
        out.m_real = _mm_sub_ps(m_real, r.m_real);
        return out;
    }
    __m128 m_real;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    int m_a;
    int m_b;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkSimdFloat32 getMinimumDistanceFromPlane(const hkVector4f& plane) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f& plane) const;
    hkSimdFloat32 getWidth(const hkVector4f& direction) const;
};

// src: PC_PDB_2019 0x1418198d0
hkSimdFloat32 hkgpConvexHull::getWidth(const hkVector4f& direction) const
{
    hkVector4f plane = direction;
    plane.zeroComponent<3>();
    return getMaximumDistanceFromPlane(plane) - getMinimumDistanceFromPlane(plane);
}
}   // namespace f4m_1418198d0

// @f4 0x141819930
// hkgpConvexHull::getMinWidth   hkgpconvexhull.cpp:2157
namespace f4m_141819940 {
// src: PC_PDB_2019 0x141819940

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    void getWidthBounds(hkSimdFloat32& minWidth, hkSimdFloat32& maxWidth) const;
    hkSimdFloat32 getMaxWidth() const;
};

hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
    hkSimdFloat32 widths[2];
    getWidthBounds(widths[0], widths[1]);
    return widths[0];
}
}   // namespace f4m_141819940

// @f4 0x141819960
// hkgpConvexHull::getMaxWidth   hkgpconvexhull.cpp:2163
namespace f4m_141819970 {
// src: PC_PDB_2019 0x141819970
struct hkSimdFloat32
{
    __m128 v;
};

class hkgpConvexHull
{
public:
    hkSimdFloat32 getMaxWidth() const;

private:
    void* f00;
    void* f08;
    void* m_data;
    void* m_userData;
    void* m_userObject;
};

extern "C" void hkgpConvexHull_getWidthBounds(const hkgpConvexHull* self, hkSimdFloat32* out1, hkSimdFloat32* out2);

hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
    struct Both { hkSimdFloat32 a; hkSimdFloat32 b; } cells;
    hkgpConvexHull_getWidthBounds(this, &cells.a, &cells.b);
    hkSimdFloat32 result;
    __m128 f = _mm_load_ps((const float*)&cells.b.v);
    _mm_store_si128((__m128i*)&result.v, _mm_castps_si128(f));
    return result;
}
}   // namespace f4m_141819970

// @f4 0x141819990
// hkgpConvexHull::getWidthBounds   hkgpconvexhull.cpp:2169
namespace f4m_1418199a0 {
struct Obj_1418199a0;

void hkgpConvexHull_getOrientedBoundingBox(Obj_1418199a0* obj, __m128* out, __m128* scratch);
int hkgpConvexHull_getDimensions(Obj_1418199a0* obj);

extern float hkVector4fComparison_maskToComparison_f[];

static inline __m128 ReduceFirst_1418199a0(__m128 value, __m128 mask)
{
    __m128 masked = _mm_and_ps(value, mask);
    return _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
}

static inline __m128 ReduceTail_1418199a0(__m128 value)
{
    return _mm_or_ps(_mm_shuffle_ps(value, value, 0xb1), value);
}

void hkgpConvexHull_getWidthBounds(Obj_1418199a0* obj, __m128* minOut, __m128* maxOut)
{
    __m128 local = _mm_setzero_ps();
    __m128 scratch[4];
    hkgpConvexHull_getOrientedBoundingBox(obj, &local, scratch);
    __m128 mask = local;

    __m128 initial = _mm_shuffle_ps(mask, mask, 0);
    *minOut = initial;
    *maxOut = initial;

    for (int i = 1; i < hkgpConvexHull_getDimensions(obj); ++i)
    {
        int index = (1 << i) * 4;

        __m128 t = ReduceFirst_1418199a0(_mm_load_ps(&hkVector4fComparison_maskToComparison_f[index]), mask);
        __m128 currentMin = *minOut;
        __m128 h = ReduceTail_1418199a0(t);
        *minOut = _mm_min_ps(currentMin, h);

        __m128 t2 = ReduceFirst_1418199a0(_mm_load_ps(&hkVector4fComparison_maskToComparison_f[index]), mask);
        __m128 h2 = ReduceTail_1418199a0(t2);
        __m128 currentMax = *maxOut;
        *maxOut = _mm_max_ps(currentMax, h2);
    }
}
}   // namespace f4m_1418199a0

// @f4 0x141819aa0
// hkgpConvexHull::getMinimumDistanceFromPlane   hkgpconvexhull.cpp:2183
namespace f4m_141819ab0 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkReferencedObject
{
public:
    int m_pad[4];
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

    void getSupportingVertex(hkVector4f const& direction, hkVector4f& vertexOut) const;
    hkSimdFloat32 getMinimumDistanceFromPlane(hkVector4f const& plane) const;
};

// src: PC_PDB_2019 0x141819ab0
hkSimdFloat32 hkgpConvexHull::getMinimumDistanceFromPlane(hkVector4f const& plane) const
{
    hkVector4f sv;
    sv.m_quad = _mm_setzero_ps();

    hkVector4f dir;
    dir.m_quad = _mm_xor_ps(plane.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));

    getSupportingVertex(dir, sv);

    __m128 prod = _mm_mul_ps(sv.m_quad, plane.m_quad);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55),
                                                  _mm_shuffle_ps(prod, prod, 0x00)),
                                       _mm_shuffle_ps(prod, prod, 0xaa)),
                            _mm_shuffle_ps(plane.m_quad, plane.m_quad, 0xff));

    hkSimdFloat32 distance;
    distance.m_real = sum;
    return distance;
}
}   // namespace f4m_141819ab0

// @f4 0x141819b30
// hkgpConvexHull::getMaximumDistanceFromPlane   hkgpconvexhull.cpp:2190
namespace f4m_141819b40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkVector4f
{
public:
    __m128 unknown000;
};

class hkSimdFloat32
{
public:
    __m128 unknown000;
};

class hkgpConvexHull
{
public:
    void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertex) const;
    hkSimdFloat32 hkgpConvexHull_getMaximumDistanceFromPlane(const hkVector4f& plane) const;
};

hkSimdFloat32 hkgpConvexHull::hkgpConvexHull_getMaximumDistanceFromPlane(const hkVector4f& plane) const
{
    hkVector4f vertex;
    vertex.unknown000 = _mm_setzero_ps();
    getSupportingVertex(plane, vertex);
    __m128 product = _mm_mul_ps(plane.unknown000, vertex.unknown000);
    __m128 y = _mm_shuffle_ps(product, product, 0x55);
    __m128 x = _mm_shuffle_ps(product, product, 0x00);
    __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    __m128 w = _mm_shuffle_ps(plane.unknown000, plane.unknown000, 0xff);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
    hkSimdFloat32 result;
    result.unknown000 = sum;
    return result;
}
}   // namespace f4m_141819b40

// @f4 0x141819f10
// hkgpConvexHull::getCentroid   hkgpconvexhull.cpp:2218
namespace f4m_141819f20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_getCentroid(void*);

void hkgpConvexHull_getCentroid(Object* apArg1)
{
    hkgpConvexHullImpl_getCentroid(apArg1->m10);
}
}   // namespace f4m_141819f20

// @f4 0x141819f20
// hkgpConvexHull::getEdgeLengths   hkgpconvexhull.cpp:2235
namespace f4m_141819f30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_getEdgeLengths(void*, void*);

void* hkgpConvexHull_getEdgeLengths(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_getEdgeLengths(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_141819f30

// @f4 0x141819f50
// hkgpConvexHull::getSphericity   hkgpconvexhull.cpp:2240
namespace f4m_141819f60 {
// src: PC_PDB_2019 0x141819f60
extern float DAT_142dcb480;
extern float DAT_142dcb484;

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    hkSimdFloat32 getVolume() const;
    hkSimdFloat32 getSurfaceArea() const;
    hkSimdFloat32 hkgpConvexHull_getSphericity() const;
};

__forceinline __m128 splat(float value)
{
    __m128 v = _mm_load_ss(&value);
    return _mm_shuffle_ps(v, v, 0);
}

hkSimdFloat32 hkgpConvexHull::hkgpConvexHull_getSphericity() const
{
    float power = powf(getVolume().m_real.m128_f32[0], DAT_142dcb480);
    hkSimdFloat32 result;
    result.m_real = _mm_mul_ps(splat(DAT_142dcb484), splat(power));
    result.m_real = _mm_div_ps(result.m_real, getSurfaceArea().m_real);
    return result;
}
}   // namespace f4m_141819f60

// @f4 0x141819fe0
// hkgpConvexHull::getVolume   hkgpconvexhull.cpp:2223
namespace f4m_141819ff0 {
extern "C" const char DAT_142dcb270[];
extern char DAT_142dcb290;
extern char DAT_142dcb200;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_op_shift_left(void*, const char*);
void* hkOstream_op_shift_left_2(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void* builder);

struct MassState_141819ff0
{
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
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    uint64_t unke0; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    float mass[4]; 
    uint64_t unk1d0; 
    uint64_t unk1d8; 
    uint64_t unk1e0; 
    uint32_t unk1e8; 
    bool valid; 
};

struct SourceObject_141819ff0
{
    uint64_t unk00; 
    uint64_t unk08; 
    MassState_141819ff0* state; 
};

struct Vector4_141819ff0
{
    __m128i value; 
};

struct LogLocals_141819ff0
{
    char builder[0x20]; 
    char message[0x200]; 
};

Vector4_141819ff0* hkgpConvexHull_getVolume(SourceObject_141819ff0* object, Vector4_141819ff0* out)
{
    MassState_141819ff0* state = object->state;
    if (!state->valid)
    {
        LogLocals_141819ff0 locals;
        hkErrStream_ctor(locals.builder, locals.message, 0x200);
        char* text = reinterpret_cast<char*>(hkOstream_op_shift_left(locals.builder, DAT_142dcb270));
        text = reinterpret_cast<char*>(hkOstream_op_shift_left_2(text, state->unk1e8));
        reinterpret_cast<char*>(hkOstream_op_shift_left(text, reinterpret_cast<const char*>(&DAT_142dcb290)));
        if (hkError_messageError(0x79f9d887, locals.message, reinterpret_cast<const char*>(&DAT_142dcb200), 0x16e) != 0)
            __debugbreak();
        hkErrStream_dtor(locals.builder);
    }
    out->value = _mm_castps_si128(_mm_load_ps(object->state->mass));
    return out;
}
}   // namespace f4m_141819ff0

// @f4 0x14181a0a0
// hkgpConvexHull::getSurfaceArea   hkgpconvexhull.cpp:2229
namespace f4m_14181a0b0 {
extern "C" char DAT_142dcb270;
extern "C" char DAT_142dcb290;
extern "C" char DAT_142dcb200;

struct MessageBuilder_14181a0b0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
};

extern "C" void hkErrStream_ctor(MessageBuilder_14181a0b0* builder, char* buffer, uint32_t size);
extern "C" MessageBuilder_14181a0b0* hkOstream_op_shift_left(MessageBuilder_14181a0b0* builder, const char* text);
extern "C" MessageBuilder_14181a0b0* hkOstream_op_shift_left_2(MessageBuilder_14181a0b0* builder, uint32_t value);
extern "C" int hkError_messageError(uint32_t code, char* buffer, const char* source, uint32_t line);
extern "C" void hkErrStream_dtor(MessageBuilder_14181a0b0* builder);

struct Vector_14181a0b0
{
    __m128i data; 
};

struct Inner_14181a0b0
{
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
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    uint64_t unke0; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    uint64_t unk1c0; 
    uint64_t unk1c8; 
    __m128 velocity; 
    uint64_t unk1e0; 
    uint32_t massValue; 
    uint8_t hasMass; 
};

struct Outer_14181a0b0
{
    uint64_t unk00; 
    uint64_t unk08; 
    Inner_14181a0b0* inner; 
};

Vector_14181a0b0* hkgpConvexHull_getSurfaceArea(Outer_14181a0b0* object, Vector_14181a0b0* out)
{
    Inner_14181a0b0* inner = object->inner;
    if (!inner->hasMass)
    {
        char buffer[0x200];
        MessageBuilder_14181a0b0 builder;
        hkErrStream_ctor(&builder, buffer, 0x200);
        MessageBuilder_14181a0b0* part = hkOstream_op_shift_left(&builder, &DAT_142dcb270);
        part = hkOstream_op_shift_left_2(part, inner->massValue);
        hkOstream_op_shift_left(part, &DAT_142dcb290);
        if (hkError_messageError(0x79f9d887, buffer, &DAT_142dcb200, 0x16e) != 0)
            __debugbreak();
        hkErrStream_dtor(&builder);
    }
    __m128 loaded = _mm_load_ps(reinterpret_cast<const float*>(&object->inner->velocity));
    out->data = _mm_castps_si128(loaded);
    return out;
}
}   // namespace f4m_14181a0b0

// @f4 0x14181a260
// hkgpConvexHull::getWorldInertia   hkgpconvexhull.cpp:2257
namespace f4m_14181a270 {
extern char DAT_142dcb290;
extern char DAT_142dcb200;

void hkErrStream_ctor(void* builder, void* buffer, uint32_t size);
void* hkOstream_op_shift_left(void* builder, const char* text);
void* hkOstream_op_shift_left_2(void* builder, uint32_t value);
uint32_t hkError_messageError(uint32_t id, void* buffer, const void* data, uint32_t length);
void hkErrStream_dtor(void* builder);

struct MassData_14181a270
{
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
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unkA0;    
    uint64_t unkA8;    
    uint64_t unkB0;    
    uint64_t unkB8;    
    uint64_t unkC0;    
    uint64_t unkC8;    
    uint64_t unkD0;    
    uint64_t unkD8;    
    uint64_t unkE0;    
    uint64_t unkE8;    
    uint64_t unkF0;    
    uint64_t unkF8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    uint64_t unk128;   
    uint64_t unk130;   
    uint64_t unk138;   
    uint64_t unk140;   
    uint64_t unk148;   
    uint64_t unk150;   
    uint64_t unk158;   
    uint64_t unk160;   
    uint64_t unk168;   
    uint64_t unk170;   
    uint64_t unk178;   
    uint64_t unk180;   
    uint64_t unk188;   
    uint64_t unk190;   
    uint64_t unk198;   
    uint64_t unk1a0;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint64_t unk1b8;   
    uint64_t unk1c0;   
    uint64_t unk1c8;   
    uint64_t unk1d0;   
    uint64_t unk1d8;   
    uint64_t unk1e0;   
    uint32_t unk1e8;   
    uint8_t unk1ec;    
};

struct Object_14181a270
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    MassData_14181a270* massData;    
};

struct MessageBuilder_14181a270
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
};

struct MessageFrame_14181a270
{
    MessageBuilder_14181a270 builder;  
    uint8_t buffer[0x200];             
};

void* hkgpConvexHull_getWorldInertia(Object_14181a270* object)
{
    MassData_14181a270* massData = object->massData;
    if (massData->unk1ec == 0)
    {
        MessageFrame_14181a270 frame;
        hkErrStream_ctor(&frame.builder, &frame.buffer, 0x200);
        void* result = hkOstream_op_shift_left(&frame.builder, "No mass properties available (");
        result = hkOstream_op_shift_left_2(result, massData->unk1e8);
        hkOstream_op_shift_left(result, &DAT_142dcb290);
        if (hkError_messageError(0x79f9d887, &frame.buffer, &DAT_142dcb200, 0x16e))
            __debugbreak();
        hkErrStream_dtor(&frame.builder);
    }
    return &object->massData->unk190;
}
}   // namespace f4m_14181a270

// @f4 0x14181a310
// hkgpConvexHull::getCenterOfMass   hkgpconvexhull.cpp:2263
namespace f4m_14181a320 {
struct PhysicsObject_14181a320
{
    uint64_t unk000; 
    uint64_t unk008; 
    uint64_t unk010; 
    uint64_t unk018; 
    uint64_t unk020; 
    uint64_t unk028; 
    uint64_t unk030; 
    uint64_t unk038; 
    uint64_t unk040; 
    uint64_t unk048; 
    uint64_t unk050; 
    uint64_t unk058; 
    uint64_t unk060; 
    uint64_t unk068; 
    uint64_t unk070; 
    uint64_t unk078; 
    uint64_t unk080; 
    uint64_t unk088; 
    uint64_t unk090; 
    uint64_t unk098; 
    uint64_t unk0A0; 
    uint64_t unk0A8; 
    uint64_t unk0B0; 
    uint64_t unk0B8; 
    uint64_t unk0C0; 
    uint64_t unk0C8; 
    uint64_t unk0D0; 
    uint64_t unk0D8; 
    uint64_t unk0E0; 
    uint64_t unk0E8; 
    uint64_t unk0F0; 
    uint64_t unk0F8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t result; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1A0; 
    uint64_t unk1A8; 
    uint64_t unk1B0; 
    uint64_t unk1B8; 
    uint64_t unk1C0; 
    uint64_t unk1C8; 
    uint64_t unk1D0; 
    uint64_t unk1D8; 
    uint64_t unk1E0; 
    int unk1E8;      
    uint8_t flag1EC; 
};

struct MainObject_14181a320
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    PhysicsObject_14181a320* physics;     
};

struct MessageBuilder_14181a320
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
};

struct Locals_14181a320
{
    MessageBuilder_14181a320 builder; 
    char buffer[512];                 
};

extern char DAT_142dcb290;
extern char DAT_142dcb200;
void hkErrStream_ctor(void*, void*, uint32_t);
void* hkOstream_op_shift_left(void*, const char*);
void* hkOstream_op_shift_left_2(void*, uint32_t);
uint32_t hkError_messageError(uint32_t, void*, const void*, uint32_t);
void hkErrStream_dtor(void* builder);

void* hkgpConvexHull_getCenterOfMass(MainObject_14181a320* mainObj)
{
    PhysicsObject_14181a320* physics = mainObj->physics;
    if (!physics->flag1EC)
    {
        Locals_14181a320 locals;
        hkErrStream_ctor(&locals.builder, locals.buffer, 0x200);
        MessageBuilder_14181a320* builder = reinterpret_cast<MessageBuilder_14181a320*>(hkOstream_op_shift_left(&locals.builder, "No mass properties available ("));
        builder = reinterpret_cast<MessageBuilder_14181a320*>(hkOstream_op_shift_left_2(builder, physics->unk1E8));
        reinterpret_cast<MessageBuilder_14181a320*>(hkOstream_op_shift_left(builder, reinterpret_cast<const char*>(&DAT_142dcb290)));
        if (hkError_messageError(0x79f9d887, locals.buffer, reinterpret_cast<const char*>(&DAT_142dcb200), 0x16E) != 0)
            __debugbreak();
        hkErrStream_dtor(&locals.builder);
    }
    return &mainObj->physics->result;
}
}   // namespace f4m_14181a320

// @f4 0x14181a790
// hkgpConvexHull::getBestProjectionPlane   hkgpconvexhull.cpp:2281
namespace f4m_14181a7a0 {
extern unsigned char DAT_140000000[];
extern const __m128 DAT_142dcb0b0;
extern const __m128 hkMath_hkSse_floatThree;
extern const __m128 hkMath_hkSse_floatHalf;

// hkgpConvexHullImpl: layout from PC_PDB_2019 (fields used by this function only)
struct hkgpConvexHullImpl_14181a7a0
{
    unsigned char reserved[0xf0];
    __m128i m_projectionAxis;
    hkQuadFloat32 m_projectionPlane;
    unsigned char reserved2[0xd0];
    unsigned int m_dimensions;
};

// src: PC_PDB_2019 0x14181a7a0
class hkgpConvexHull
{
public:
    unsigned char reserved[0x10];
    hkgpConvexHullImpl_14181a7a0* m_data;

    hkVector4f getBestProjectionPlane() const;
};

void hkgpConvexHull_getOrientedBoundingBox(const hkgpConvexHull* hull, hkVector4f* extents, hkTransformf* transform);

hkVector4f hkgpConvexHull::getBestProjectionPlane() const
{
    const hkgpConvexHull* hull = this;
    hkVector4f ret;
    __m128i* result = reinterpret_cast<__m128i*>(&ret);
    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(reinterpret_cast<float*>(result), zero);

    hkgpConvexHullImpl_14181a7a0* data = hull->m_data;
    unsigned int mode = data->m_dimensions;

    switch (mode)
    {
    case 1:
    {
        __m128i v = data->m_projectionAxis;
        __m128 squared = _mm_castsi128_ps(v);
        __m128 x = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(v, 4), 4));
        squared = _mm_mul_ps(squared, squared);
        __m128 sqA = _mm_shuffle_ps(squared, squared, 0x55);
        __m128 sqB = _mm_shuffle_ps(squared, squared, 0x00);
        __m128 sumA = _mm_add_ps(sqA, sqB);

        __m128 other = _mm_shuffle_ps(x, x, 0xce);
        __m128 signVec = _mm_shuffle_ps(x, x, 0xf1);

        __m128 otherSq = _mm_mul_ps(other, other);
        __m128 t1 = _mm_shuffle_ps(otherSq, otherSq, 0x4e);
        __m128 t2 = _mm_add_ps(t1, otherSq);
        __m128 t3 = _mm_shuffle_ps(t2, t2, 0xb1);
        __m128 sumB = _mm_add_ps(t3, t2);

        __m128 cmp = _mm_cmplt_ps(sumA, sumB);
        __m128 signBit = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
        __m128 selected = _mm_or_ps(
            _mm_andnot_ps(cmp, _mm_xor_ps(signVec, signBit)),
            _mm_and_ps(_mm_xor_ps(signBit, other), cmp));

        __m128 selSq = _mm_mul_ps(selected, selected);
        __m128 s0 = _mm_shuffle_ps(selSq, selSq, 0x00);
        __m128 s1 = _mm_shuffle_ps(selSq, selSq, 0x55);
        __m128 s2 = _mm_shuffle_ps(selSq, selSq, 0xaa);
        __m128 lenSq = _mm_add_ps(_mm_add_ps(s1, s0), s2);

        __m128 negative = _mm_sub_ps(zero, lenSq);
        __m128 inv = _mm_rsqrt_ps(lenSq);
        __m128 nonPositive = _mm_cmple_ps(lenSq, zero);
        __m128 positive = _mm_cmplt_ps(negative, zero);

        __m128 prod = _mm_mul_ps(_mm_mul_ps(inv, lenSq), inv);
        __m128 halfInv = _mm_mul_ps(inv, hkMath_hkSse_floatHalf);
        __m128 refined = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, prod), halfInv);

        __m128 normalized = _mm_andnot_ps(nonPositive, refined);
        normalized = _mm_mul_ps(normalized, selected);
        normalized = _mm_and_ps(normalized, positive);
        __m128 unchanged = _mm_andnot_ps(positive, selected);
        _mm_store_ps(reinterpret_cast<float*>(result), _mm_or_ps(normalized, unchanged));
    }
        break;
    case 2:
    {
        _mm_store_ps(reinterpret_cast<float*>(result), data->m_projectionPlane);
        break;
    }
    case 3:
    {
        hkVector4f extents;
        hkTransformf transform;
        extents.m_quad = zero;
        hkgpConvexHull_getOrientedBoundingBox(hull, &extents, &transform);

        __m128 e = extents.m_quad;
        __m128 e1 = _mm_shuffle_ps(e, e, 0x55);
        __m128 e0 = _mm_shuffle_ps(e, e, 0x00);
        __m128 e2 = _mm_shuffle_ps(e, e, 0xaa);
        __m128 minA = _mm_min_ps(e1, e0);
        __m128 minB = _mm_min_ps(e2, minA);
        __m128 cmpe = _mm_and_ps(_mm_cmple_ps(e, minB), DAT_142dcb0b0);
        int planeIndex = _mm_movemask_ps(cmpe);
        planeIndex = DAT_140000000[0x2dcab80 + planeIndex];
        planeIndex += planeIndex;
        __m128 planeVec = *reinterpret_cast<const __m128*>(DAT_140000000 + 0x3828620 + planeIndex * 8);

        __m128 p1 = _mm_shuffle_ps(planeVec, planeVec, 0x55);
        __m128 p0 = _mm_shuffle_ps(planeVec, planeVec, 0x00);
        __m128 p2 = _mm_shuffle_ps(planeVec, planeVec, 0xaa);
        __m128 projected = _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(p1, transform.getRotation().getColumn(1).m_quad),
                       _mm_mul_ps(p0, transform.getRotation().getColumn(0).m_quad)),
            _mm_mul_ps(p2, transform.getRotation().getColumn(2).m_quad));
        _mm_store_ps(reinterpret_cast<float*>(result), projected);
        break;
    }
    }

    __m128i out = _mm_load_si128(result);
    out = _mm_srli_si128(_mm_slli_si128(out, 4), 4);
    _mm_store_ps(reinterpret_cast<float*>(result), _mm_castsi128_ps(out));
    return ret;
}
}   // namespace f4m_14181a7a0

// @f4 0x14181a980
// hkgpConvexHull::computeLocalTransform   hkgpconvexhull.cpp:2308
namespace f4m_14181a990 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkRotationf {
public:
    hkVector4f m_col[3];
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkgpConvexHullImpl {
public:
    char m_pad0[0x140];
    hkTransformf m_localTransform;
    char m_pad1[0x1e8 - 0x180];
    unsigned int m_massPropertyCount;
    char m_hasMassProperties;
};

class hkgpConvexHull {
public:
    void hkgpConvexHull_computeLocalTransform(hkTransformf& localTransform) const;

    char m_pad0[0x10];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

void hkErrStream_ctor(void* self, void* buffer, int size);
void* hkOstream_op_shift_left(void* self, char const* text);
void* hkOstream_op_shift_left_2(void* self, unsigned int value);
int hkError_messageError(int id, char const* message, char const* file, int line);
void hkErrStream_dtor(void* self);

extern char DAT_142dcb290;
extern char DAT_142dcb200;

// src: PC_PDB_2019 0x14181a990
void hkgpConvexHull::hkgpConvexHull_computeLocalTransform(hkTransformf& localTransform) const
{
    hkgpConvexHullImpl* data = m_data;
    if (data->m_hasMassProperties == 0) {
        char buffer[0x200];
        char stream[0x20];
        hkErrStream_ctor(stream, buffer, 0x200);
        void* os = hkOstream_op_shift_left(stream, "No mass properties available (");
        os = hkOstream_op_shift_left_2(os, data->m_massPropertyCount);
        os = hkOstream_op_shift_left(os, &DAT_142dcb290);
        if (hkError_messageError(0x79f9d887, buffer, &DAT_142dcb200, 0x16e))
            __debugbreak();
        hkErrStream_dtor(stream);
    }
    localTransform = m_data->m_localTransform;
}
}   // namespace f4m_14181a990

// @f4 0x14181ad70
// hkgpConvexHull::classify   hkgpconvexhull.cpp:2426
namespace f4m_14181ad80 {
class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
    enum Side { COPLANAR, POSITIVE, NEGATIVE, CROSSING };
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    class IUserObject* m_userObject;
    Side classify(const hkVector4f& plane, float thickness, float* boundsR) const;
};
class hkgpConvexHullImpl {
public:
    struct HullVertex {
        HullVertex* m_next;
        HullVertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct List { void* m_allocator; HullVertex* m_first; int m_size; };
    struct Mesh : hkReferencedObject { List m_vertices, m_triangles; };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
};
// src: PC_PDB_2019 0x14181ad80
hkgpConvexHull::Side hkgpConvexHull::classify(const hkVector4f& plane, float thickness, float* boundsR) const {
    Side side;
    int negative = 0, positive = 0;
    hkSimdFloat32 tolerance; tolerance.setFromFloat(thickness);
    hkSimdFloat32 minimum, maximum;
    minimum.setZero(); maximum.setZero();
hkgpConvexHullImpl::HullVertex* vertex = m_data->m_mesh.m_vertices.m_first;
    if (vertex) {
        do {
            hkSimdFloat32 distance = plane.dot4xyz1(vertex->m_source);
            if (!vertex->m_prev) { minimum = distance; maximum = distance; }
            else { minimum.setMin(distance, minimum); maximum.setMax(distance, maximum); }
            hkSimdFloat32 magnitude; magnitude.setAbs(distance);
            if (magnitude.isLess(tolerance)) vertex->m_scratch = 0;
            else {
                vertex->m_scratch = distance.getReal();
                if (distance.isGreaterZero()) ++positive; else ++negative;
            }
            vertex = vertex->m_next;
        } while (vertex);
    }
    if (positive && negative) side = CROSSING;
    else if (negative > positive) side = NEGATIVE;
    else if (positive) side = POSITIVE;
    else side = COPLANAR;
    minimum.store<1>(boundsR); maximum.store<1>(boundsR + 1);
    return side;
}
}   // namespace f4m_14181ad80

// @f4 0x14181ae70
// hkgpConvexHull::splitByPlane   hkgpconvexhull.cpp:2436
namespace f4m_14181ae80 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_splitByPlane(void*);

void hkgpConvexHull_splitByPlane(Object* apArg1)
{
    hkgpConvexHullImpl_splitByPlane(apArg1->m10);
}
}   // namespace f4m_14181ae80

// @f4 0x14181ae80
// hkgpConvexHull::subdivide   hkgpconvexhull.cpp:2441
namespace f4m_14181ae90 {
class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    class IUserObject;

    enum Side
    {
        CROSSING = 3
    };

    virtual ~hkgpConvexHull();
    hkgpConvexHull* clone() const;
    hkResult buildMassProperties();
    hkVector4f getMajorPlane() const;
    Side splitByPlane(const hkVector4f& plane, hkgpConvexHull** front, hkgpConvexHull** back, float thickness) const;
    void subdivide(int recursions, hkArray<hkgpConvexHull*, hkContainerHeapAllocator>& output, float thickness) const;

private:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PC_PDB_2019 0x14181ae90
void hkgpConvexHull::subdivide(int recursions, hkArray<hkgpConvexHull*, hkContainerHeapAllocator>& output,
                              float thickness) const
{
    output.clear();
    output.pushBack(clone());
    for (int pass = 0; pass < recursions; ++pass) {
        const int count = output.getSize();
        for (int i = 0; i < count; ++i) {
            hkgpConvexHull* hull = output[i];
            hkgpConvexHull* pieces[2];
            hull->buildMassProperties();
            if (hull->splitByPlane(hull->getMajorPlane(), &pieces[0], &pieces[1], thickness) == CROSSING) {
                hkgpConvexHull* front = pieces[0];
                hkgpConvexHull* back = pieces[1];
                if (front && back) {
                    output.pushBack(front);
                    output.pushBack(back);
                    output.removeAt(i);
                    delete hull;
                } else {
                    delete front;
                    delete back;
                }
            }
        }
    }
}
}   // namespace f4m_14181ae90

// @f4 0x14181b080
// hkgpConvexHull::fetchPositions   hkgpconvexhull.cpp:2471
namespace f4m_14181b090 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

extern "C" int hkArrayUtil_reserve(void* result, void* allocator, void* data, int needed, int itemSize);

// Vertex in the hull's used-vertex list. // src: reasoned
struct HullVertex
{
    HullVertex* m_next;      // 0x00
    char m_pad08[8];         // 0x08
    __m128 m_source;         // 0x10
    int m_coord[3];          // 0x20
};

// Private hull implementation. // src: reasoned
struct HullData
{
    char m_pad00[0x30];
    HullVertex* m_used;      // 0x30
    int m_numUsed;           // 0x38
    char m_pad3c[0xd4];
    __m128 m_origin;         // 0x110
    char m_pad120[0x10];
    __m128 m_scaleInv;       // 0x130
};

struct Hull
{
    char m_pad00[0x10];
    HullData* m_data;        // 0x10
};

struct PositionArray
{
    __m128* m_data;          // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

// src: PC_PDB_2019 0x14181b090
void hkgpConvexHull_fetchPositions(Hull* hull, int inputs, PositionArray* positions)
{
    HullData* data = hull->m_data;
    int numUsed = data->m_numUsed;
    int oldSize = positions->m_size;
    int capacity = positions->m_capacityAndFlags & 0x3fffffff;
    int required = oldSize + numUsed;
    int result;

    if (inputs == 0)
    {
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, &positions->m_data, required, 16);
        }
        positions->m_size += numUsed;
        HullVertex* vertex = data->m_used;
        __m128* out = positions->m_data + oldSize;
        while (vertex != nullptr)
        {
            __m128* target = out;
            ++out;
            *target = vertex->m_source;
            vertex = vertex->m_next;
        }
    }
    else
    {
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, &positions->m_data, required, 16);
        }
        positions->m_size += numUsed;
        HullVertex* vertex = data->m_used;
        __m128* out = positions->m_data + oldSize;
        int zero = 0;
        while (vertex != nullptr)
        {
            __m128i coords = _mm_set_epi32(zero, vertex->m_coord[2], vertex->m_coord[1], vertex->m_coord[0]);
            __m128* target = out;
            ++out;
            __m128 value = _mm_cvtepi32_ps(coords);
            value = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(value), 4), 4));
            value = _mm_add_ps(_mm_mul_ps(value, data->m_scaleInv), data->m_origin);
            *target = value;
            vertex = vertex->m_next;
        }
    }
}
}   // namespace f4m_14181b090

// @f4 0x14181b1d0
// hkgpConvexHull::fetchPlanes   hkgpconvexhull.cpp:2479
namespace f4m_14181b1e0 {
// Heap allocator instance the arrays grow from. // src: PDB 1.10.155 (hkContainerHeapAllocator::s_alloc)
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x14181b1e0
class hkgpConvexHull
{
public:
    int getNumPlanes() const;
    const hkVector4f& getPlane(int index) const;
    void fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator>& planes) const;
};

// Appends a copy of every plane of the hull to the given array.
// src: PDB 1.10.155 hkgpConvexHull::fetchPlanes
void hkgpConvexHull::fetchPlanes(hkArray<hkVector4f, hkContainerHeapAllocator>& planes) const
{
    hkVector4f* dst = planes._expandBy(hkContainerHeapAllocator_s_alloc, getNumPlanes());
    for (int i = 0, numPlanes = getNumPlanes(); i < numPlanes; ++i)
    {
        *dst++ = getPlane(i);
    }
}
}   // namespace f4m_14181b1e0

// @f4 0x14181b2a0
// hkgpConvexHull::generateIndexedFaces   hkgpconvexhull.cpp:2493
namespace f4m_14181b2b0 {
// src: PC_PDB_2019 0x14181b2b0
// hkgpConvexHull::generateIndexedFaces: forward to the implementation object at +0x10.
struct hkBoolByte {
	char value;
};

struct hkgpConvexHullStub {
	char pad[0x10];
	void *impl;
};

int hkgpConvexHullImpl_generateIndexedFaces(void *impl, void *verticesPerFace, void *indices, bool a, bool b);

int hkgpConvexHull_generateIndexedFaces(const hkgpConvexHullStub *self, int inputs, void *verticesPerFace, void *indices, hkBoolByte maximizeArea)
{
	return hkgpConvexHullImpl_generateIndexedFaces(self->impl, verticesPerFace, indices, inputs == 0, maximizeArea.value != 0);
}
}   // namespace f4m_14181b2b0

// @f4 0x14181b2e0
// hkgpConvexHull::generateIndexedFaces   hkgpconvexhull.cpp:2498
namespace f4m_14181b2f0 {
// src: PC_PDB_2019 0x14181b2f0
// hkgpConvexHull::generateIndexedFaces: forward to the implementation object at +0x10.
struct hkBoolByte {
	char value;
};

struct hkgpConvexHullStub {
	char pad[0x10];
	void *impl;
};

int hkgpConvexHullImpl_generateIndexedFaces_2(void *impl, void *verticesPerFace, void *indices, bool a, bool b);

int hkgpConvexHull_generateIndexedFaces_2(const hkgpConvexHullStub *self, int inputs, void *verticesPerFace, void *indices, hkBoolByte maximizeArea)
{
	return hkgpConvexHullImpl_generateIndexedFaces_2(self->impl, verticesPerFace, indices, inputs == 0, maximizeArea.value != 0);
}
}   // namespace f4m_14181b2f0

// @f4 0x14181b810
// `anonymous namespace'::_intersectLineSphere   hkgpconvexhull.cpp:197
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14181b820 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#undef hkSse_floatHalf
#undef hkSse_floatThree


namespace {

// src: PC_PDB_2019 0x14181b820
bool _intersectLineSphere(const hkVector4& dirOfLine, const hkVector4& pointOnLine,
                          const hkVector4& sphere, hkSimdReal& tMinOut, hkSimdReal& tMaxOut)
{
    hkVector4 offset;
    offset.setSub(pointOnLine, sphere);
    const hkSimdReal radius = sphere.getComponent<3>();
    const hkSimdReal center = -dirOfLine.dot<3>(offset);
    hkVector4 closest;
    closest.setAddMul(offset, dirOfLine, center);
    const hkSimdReal discriminant = radius * radius - closest.dot<3>(closest);
    if (!discriminant.isGreaterEqualZero())
        return false;

    hkSimdReal extent = discriminant;
    extent.mul(hkSimdReal::convert(hkMath::quadReciprocalSquareRoot(discriminant.m_real)));
    extent.zeroIfTrue(discriminant.lessEqualZero());

    tMinOut = center - extent;
    tMaxOut = center + extent;
    return true;
}
}
}   // namespace f4m_14181b820
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14181b8f0
// `anonymous namespace'::_intersectDiscDisc   hkgpconvexhull.cpp:228
namespace f4m_14181b900 {
static __forceinline bool clipLineToSphere(const hkVector4f& sphere, const hkVector4f& origin,
                                         const hkVector4f& direction,
                                         hkSimdFloat32& lo, hkSimdFloat32& hi) {
  hkSimdFloat32 zero;
  zero.setZero();
  hkVector4f offset;
  offset.setSub(origin, sphere);
  const hkSimdFloat32 t = zero - offset.dot<3>(direction);
  hkVector4f projected;
  projected.setAddMul(offset, direction, t);
  const hkSimdFloat32 radius = sphere.getComponent<3>();
  hkSimdFloat32 disc;
  disc.setSub(radius * radius, projected.lengthSquared<3>());
  if (disc.isGreaterEqual(zero)) {
    const hkSimdFloat32 halfWidth = disc.sqrt();
    lo = t - halfWidth;
    hi = t + halfWidth;
    return true;
  }
  return false;
}

// src: PC_PDB_2019 0x14181b900
bool _intersectDiscDisc(const hkVector4f& sphereA, const hkVector4f& normalA,
                        const hkVector4f& sphereB, const hkVector4f& normalB) {
  hkSimdFloat32 zero;
  zero.setZero();
  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  const hkSimdFloat32 cosAngle = zero - normalA.dot<3>(normalB);
  const hkSimdFloat32 det = one - cosAngle * cosAngle;
  if (!det.isGreater(zero))
    return false;

  hkSimdFloat32 invDet;
  invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
  const hkSimdFloat32 planeA = sphereA.dot<3>(normalA);
  const hkSimdFloat32 planeB = sphereB.dot<3>(normalB);
  hkVector4f origin;
  origin.setMul(normalA, planeA + cosAngle * planeB);
  origin.addMul(normalB, planeB + cosAngle * planeA);

  hkVector4f direction;
  direction.setCross(normalA, normalB);
  direction.mul(invDet.sqrt());
  origin.mul(invDet);

  hkSimdFloat32 loA, hiA, loB, hiB;
  if (clipLineToSphere(sphereA, origin, direction, loA, hiA) &&
      clipLineToSphere(sphereB, origin, direction, loB, hiB)) {
    return !(loA > hiB || loB > hiA);
  }
  return false;
}
}   // namespace f4m_14181b900

// @f4 0x14181bbc0
// `anonymous namespace'::_intersectPlanes   hkgpconvexhull.cpp:272
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14181bbd0 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_f

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

// src: PC_PDB_2019 0x14181bbd0
void _intersectPlanes(const hkVector4f *planes, int indexA, int indexB,
                      int indexC, const hkVector4f &crossBC,
                      const hkVector4f &crossCA, const hkVector4f &crossAB,
                      int numPlanes, const hkSimdFloat32 &distanceTolerance,
                      hkArrayBase<hkVector4f> &pointsOut) {
  hkSimdFloat32 det = crossAB.dot<3>(planes[indexC]);
  hkSimdFloat32 magnitude;
  magnitude.setAbs(det);
  if (magnitude.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
    const hkSimdFloat32 invDet = det.reciprocal();
    hkVector4f termA = crossBC;
    termA.mul(planes[indexA].getComponent<3>());
    hkVector4f termB = crossCA;
    termB.mul(planes[indexB].getComponent<3>());
    hkVector4f termC;
    termC.setMul(planes[indexC].getComponent<3>(), crossAB);
    hkVector4f point;
    point.setAdd(termA, termB);
    point.add(termC);
    point.mul(-invDet);
    int i = 0;
    for (; i < indexA; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < indexB; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < indexC; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    for (++i; i < numPlanes; ++i)
      if (planes[i].dot4xyz1(point).isGreater(distanceTolerance))
        return;
    pointsOut._pushBack(hkContainerTempAllocator_s_alloc, point);
  }
}
}   // namespace f4m_14181bbd0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14181be50
// `anonymous namespace'::_addUniqueEdge<0>   hkgpconvexhull.cpp:485
namespace f4m_14181be60 {
struct hkgpConvexHull;
struct hkgpConvexHull_Triangle;
struct hkgpConvexHull_Vertex;

struct hkgpConvexHull_TriangleData {
    uint64_t pad00[2];
    hkgpConvexHull_Vertex* vertices[2];
    uint64_t pad20;
    uint64_t pad28;
};

struct hkgpConvexHull_EdgeList {
    uint32_t* data;
    int32_t count;
};

extern "C" int32_t hkgpConvexHull_getPlaneIndex(hkgpConvexHull* hull, const hkgpConvexHull_Triangle* triangle);
extern "C" int32_t hkgpConvexHull_getIndex(hkgpConvexHull* hull, const hkgpConvexHull_Vertex* vertex);

// src: PC_PDB_2019 0x14181be60
void addUniqueEdge(hkgpConvexHull* hull, const hkgpConvexHull_Triangle* triangle, hkgpConvexHull_EdgeList* edgesOut)
{
    const hkgpConvexHull_TriangleData* tri = (const hkgpConvexHull_TriangleData*)triangle;
    int32_t planeA = hkgpConvexHull_getPlaneIndex(hull, (const hkgpConvexHull_Triangle*)((uint64_t)tri->pad28 & 0xfffffffffffffffcULL));
    int32_t planeB = hkgpConvexHull_getPlaneIndex(hull, triangle);
    if (planeB == planeA)
        return;

    int32_t indexA = hkgpConvexHull_getIndex(hull, tri->vertices[0]);
    int32_t indexB = hkgpConvexHull_getIndex(hull, tri->vertices[1]);
    uint32_t edge;
    if ((uint32_t)indexA < (uint32_t)indexB)
        edge = ((uint32_t)indexA << 16) | (uint16_t)indexB;
    else
        edge = ((uint32_t)indexB << 16) | (uint16_t)indexA;

    int32_t count = edgesOut->count;
    int32_t seen = 0;
    int64_t index = 0;
    if (count > 0) {
        uint32_t* item = edgesOut->data;
        while (index < count) {
            if (*item == edge) {
                if (seen != -1)
                    return;
                break;
            }
            ++index;
            ++seen;
            ++item;
        }
    }
    edgesOut->data[count] = edge;
    ++edgesOut->count;
}
}   // namespace f4m_14181be60

// @f4 0x14181bf10
// `anonymous namespace'::_addUniqueEdge<1>   hkgpconvexhull.cpp:485
namespace f4m_14181bf20 {
class hkgpConvexHull {
public:
    struct Vertex;
    struct Triangle {
        uintptr_t bookkeeping[3];
        Vertex* vertices[3];
        uintptr_t adjacent[3];
    };
    int getIndex(const Vertex*) const;
    int getPlaneIndex(const Triangle*) const;
};

void addUniqueEdge_2(const hkgpConvexHull* hull, const hkgpConvexHull::Triangle* triangle, hkArray<uint32_t>* edges) {
    typedef hkgpConvexHull::Triangle Triangle;
    const Triangle* adjacent = reinterpret_cast<const Triangle*>(triangle->adjacent[0] & ~uintptr_t(3));
    const int otherPlane = hull->getPlaneIndex(adjacent);
    if (hull->getPlaneIndex(triangle) == otherPlane)
        return;
    uint32_t a = hull->getIndex(triangle->vertices[0]);
    uint32_t b = hull->getIndex(triangle->vertices[1]);
    uint32_t key = a < b ? (a << 16) | uint16_t(b) : (b << 16) | uint16_t(a);
    if (edges->indexOf(key) == -1)
        edges->pushBackUnchecked(key);
}
}   // namespace f4m_14181bf20

// @f4 0x14181bfd0
// `anonymous namespace'::_addUniqueEdge<2>   hkgpconvexhull.cpp:485
namespace f4m_14181bfe0 {
struct Hull_14181bfe0;
struct Vertex_14181bfe0;

struct Triangle_14181bfe0 {
    void* unk00;
    void* unk08;
    Vertex_14181bfe0* vertexA;
    void* unk18;
    Vertex_14181bfe0* vertexB;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct EdgeList_14181bfe0 {
    int* edges;
    int count;
    int indexOf(const int& t, int startIdx = 0, int endIdx = -1) const
    {
        if (endIdx < 0) endIdx = count;
        for (int i = startIdx; i < endIdx; ++i)
            if (edges[i] == t) return i;
        return -1;
    }
    void pushBackUnchecked(const int& e) { edges[count] = e; count++; }
};

int hkgpConvexHull_getPlaneIndex(const Hull_14181bfe0* hull, const Triangle_14181bfe0* triangle);
int hkgpConvexHull_getIndex(const Hull_14181bfe0* hull, const Vertex_14181bfe0* vertex);

// src: PC_PDB_2019 0x14181bfe0
void addUniqueEdge_3(const Hull_14181bfe0* hull, const Triangle_14181bfe0* triangle, EdgeList_14181bfe0* edgesOut)
{
    const Triangle_14181bfe0* linkedTriangle = (const Triangle_14181bfe0*)((uintptr_t)triangle->unk38 & ~(uintptr_t)3);
    int linkedPlane = hkgpConvexHull_getPlaneIndex(hull, linkedTriangle);
    int ownPlane = hkgpConvexHull_getPlaneIndex(hull, triangle);
    if (ownPlane == linkedPlane)
        return;

    int firstIndex = hkgpConvexHull_getIndex(hull, triangle->vertexB);
    int secondIndex = hkgpConvexHull_getIndex(hull, triangle->vertexA);
    int edge = (unsigned)firstIndex < (unsigned)secondIndex ? ((firstIndex << 16) | (secondIndex & 0xffff)) : ((secondIndex << 16) | (firstIndex & 0xffff));

    if (edgesOut->indexOf(edge) == -1)
        edgesOut->pushBackUnchecked(edge);
}
}   // namespace f4m_14181bfe0

// @f4 0x14181c090
// `anonymous namespace'::_insertUniqueFaceEdge<0>   hkgpconvexhull.cpp:881
namespace f4m_14181c0a0 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[0] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace f4m_14181c0a0

// @f4 0x14181c250
// `anonymous namespace'::_insertUniqueFaceEdge<1>   hkgpconvexhull.cpp:881
namespace f4m_14181c260 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge_2(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[1] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace f4m_14181c260

// @f4 0x14181c410
// `anonymous namespace'::_insertUniqueFaceEdge<2>   hkgpconvexhull.cpp:881
namespace f4m_14181c420 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge_3(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[2] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace f4m_14181c420

// @f4 0x14181c5d0
// `anonymous namespace'::_calcSideInfo<0,4>   hkgpconvexhull.cpp:1353
namespace f4m_14181c5e0 {
#define g_vectorfConstants g_vectorfConstants_f

class hkgpConvexHull {
  public:
    struct Vertex;
    struct Triangle {};
    const hkVector4f &getSourcePosition(const Vertex *) const;
    int getPlaneIndex(const Triangle *) const;
    const hkVector4f &getPlane(int) const;
};
class hkgpConvexHullImpl {
  public:
    struct HullVertex {
        HullVertex *m_prev, *m_next;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle : hkgpConvexHull::Triangle {
        Triangle *m_prev, *m_next;
        hkgpConvexHull::Vertex *m_vertices[3];
        size_t m_links[3];
    };
};
namespace {
struct VertexInfo {
    int m_count;
    int m_planes[3];
    hkSimdFloat32 m_determinant, m_absDeterminant;

    __forceinline void calculateDeterminant(const hkgpConvexHull *__restrict hull) {
        hkVector4f cross;
        cross.setCross(hull->getPlane(m_planes[0]), hull->getPlane(m_planes[1]));
        m_determinant = cross.dot<3>(hull->getPlane(m_planes[2]));
        m_absDeterminant.setAbs(m_determinant);
    }
    template <int I>
    __forceinline void tryMaximizeDeterminant(const hkgpConvexHull *__restrict hull, int planeIndex) {
        VertexInfo variantInfo = *this;
        variantInfo.m_planes[I] = planeIndex;
        variantInfo.calculateDeterminant(hull);
        if (variantInfo.m_absDeterminant > m_absDeterminant)
            *this = variantInfo;
    }
};

// src: PC_PDB_2019 0x14181c5e0
template <int Side, int N>
void _calcSideInfo(const hkgpConvexHull *__restrict hull, hkgpConvexHull::Triangle *__restrict triangle,
                   hkMxVector<N> &sides, hkVector4f &edgeMask, VertexInfo *__restrict vertexInfos) {
    hkgpConvexHullImpl::Triangle *face = static_cast<hkgpConvexHullImpl::Triangle *>(triangle);
    hkVector4f direction;
    const hkVector4f &end = hull->getSourcePosition(face->m_vertices[(Side + 1) % 3]);
    direction.setSub(end, hull->getSourcePosition(face->m_vertices[Side]));
    sides.setVector<Side>(direction);
    size_t edge = face->m_links[Side];
    int planeIndex = hull->getPlaneIndex(triangle);
    int vertexIndex =
        reinterpret_cast<const hkgpConvexHullImpl::HullVertex *>(face->m_vertices[Side])->m_index;
    const hkgpConvexHull::Triangle *neighbor =
        reinterpret_cast<const hkgpConvexHull::Triangle *>(edge & ~size_t(3));
    if (hull->getPlaneIndex(neighbor) != planeIndex)
        edgeMask.setComponent<Side>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    VertexInfo &info = vertexInfos[vertexIndex];
    switch (info.m_count) {
    case 2:
        if (info.m_planes[0] == planeIndex || info.m_planes[1] == planeIndex)
            return;
        info.m_planes[info.m_count] = planeIndex;
        info.m_count++;
        info.calculateDeterminant(hull);
        break;
    case 1:
        if (info.m_planes[0] == planeIndex)
            break;
    case 0:
        info.m_planes[info.m_count] = planeIndex;
        info.m_count++;
        break;
    default:
        if (info.m_planes[0] == planeIndex || info.m_planes[1] == planeIndex ||
            info.m_planes[2] == planeIndex)
            return;
        info.tryMaximizeDeterminant<0>(hull, planeIndex);
        info.tryMaximizeDeterminant<1>(hull, planeIndex);
        info.tryMaximizeDeterminant<2>(hull, planeIndex);
    }
}

template void _calcSideInfo<0, 4>(const hkgpConvexHull *__restrict, hkgpConvexHull::Triangle *__restrict,
                                  hkMxVector<4> &, hkVector4f &, VertexInfo *__restrict);

}
}   // namespace f4m_14181c5e0

// @f4 0x14181c990
// `anonymous namespace'::_calcSideInfo<1,4>   hkgpconvexhull.cpp:1353
namespace f4m_14181c9a0 {
#define g_vectorfConstants g_vectorfConstants_f

class hkgpConvexHull {
  public:
    struct Vertex;
    struct Triangle {};
    const hkVector4f &getSourcePosition(const Vertex *) const;
    int getPlaneIndex(const Triangle *) const;
    const hkVector4f &getPlane(int) const;
};
class hkgpConvexHullImpl {
  public:
    struct HullVertex {
        HullVertex *m_prev, *m_next;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle : hkgpConvexHull::Triangle {
        Triangle *m_prev, *m_next;
        hkgpConvexHull::Vertex *m_vertices[3];
        size_t m_links[3];
    };
};
namespace {
struct VertexInfo {
    int m_count;
    int m_planes[3];
    hkSimdFloat32 m_determinant, m_absDeterminant;

    __forceinline void calculateDeterminant(const hkgpConvexHull *__restrict hull) {
        hkVector4f cross;
        cross.setCross(hull->getPlane(m_planes[0]), hull->getPlane(m_planes[1]));
        m_determinant = cross.dot<3>(hull->getPlane(m_planes[2]));
        m_absDeterminant.setAbs(m_determinant);
    }
    template <int I>
    __forceinline void tryMaximizeDeterminant(const hkgpConvexHull *__restrict hull, int planeIndex) {
        VertexInfo variantInfo = *this;
        variantInfo.m_planes[I] = planeIndex;
        variantInfo.calculateDeterminant(hull);
        if (variantInfo.m_absDeterminant > m_absDeterminant)
            *this = variantInfo;
    }
};

// src: PC_PDB_2019 0x14181c9a0
template <int Side, int N>
void _calcSideInfo(const hkgpConvexHull *__restrict hull, hkgpConvexHull::Triangle *__restrict triangle,
                   hkMxVector<N> &sides, hkVector4f &edgeMask, VertexInfo *__restrict vertexInfos) {
    hkgpConvexHullImpl::Triangle *face = static_cast<hkgpConvexHullImpl::Triangle *>(triangle);
    hkVector4f direction;
    const hkVector4f &end = hull->getSourcePosition(face->m_vertices[(Side + 1) % 3]);
    direction.setSub(end, hull->getSourcePosition(face->m_vertices[Side]));
    sides.setVector<Side>(direction);
    size_t edge = face->m_links[Side];
    int planeIndex = hull->getPlaneIndex(triangle);
    int vertexIndex =
        reinterpret_cast<const hkgpConvexHullImpl::HullVertex *>(face->m_vertices[Side])->m_index;
    const hkgpConvexHull::Triangle *neighbor =
        reinterpret_cast<const hkgpConvexHull::Triangle *>(edge & ~size_t(3));
    if (hull->getPlaneIndex(neighbor) != planeIndex)
        edgeMask.setComponent<Side>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    VertexInfo &info = vertexInfos[vertexIndex];
    switch (info.m_count) {
    case 2:
        if (info.m_planes[0] == planeIndex || info.m_planes[1] == planeIndex)
            return;
        info.m_planes[info.m_count] = planeIndex;
        info.m_count++;
        info.calculateDeterminant(hull);
        break;
    case 1:
        if (info.m_planes[0] == planeIndex)
            break;
    case 0:
        info.m_planes[info.m_count] = planeIndex;
        info.m_count++;
        break;
    default:
        if (info.m_planes[0] == planeIndex || info.m_planes[1] == planeIndex ||
            info.m_planes[2] == planeIndex)
            return;
        info.tryMaximizeDeterminant<0>(hull, planeIndex);
        info.tryMaximizeDeterminant<1>(hull, planeIndex);
        info.tryMaximizeDeterminant<2>(hull, planeIndex);
    }
}

template void _calcSideInfo<1, 4>(const hkgpConvexHull *__restrict, hkgpConvexHull::Triangle *__restrict,
                                  hkMxVector<4> &, hkVector4f &, VertexInfo *__restrict);

}
}   // namespace f4m_14181c9a0

// @f4 0x14181cd50
// `anonymous namespace'::_calcSideInfo<2,4>   hkgpconvexhull.cpp:1353
namespace f4m_14181cd60 {
#define g_vectorfConstants g_vectorfConstants_f

class hkgpConvexHull {
  public:
    struct Vertex;
    struct Triangle {};
    const hkVector4f &getSourcePosition(const Vertex *) const;
    int getPlaneIndex(const Triangle *) const;
    const hkVector4f &getPlane(int) const;
};
class hkgpConvexHullImpl {
  public:
    struct HullVertex {
        HullVertex *m_prev, *m_next;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle : hkgpConvexHull::Triangle {
        Triangle *m_prev, *m_next;
        hkgpConvexHull::Vertex *m_vertices[3];
        size_t m_links[3];
    };
};
namespace {
struct VertexInfo {
    int m_count;
    int m_planes[3];
    hkSimdFloat32 m_determinant, m_absDeterminant;

    __forceinline void calculateDeterminant(const hkgpConvexHull *__restrict hull) {
        hkVector4f cross;
        cross.setCross(hull->getPlane(m_planes[0]), hull->getPlane(m_planes[1]));
        m_determinant = cross.dot<3>(hull->getPlane(m_planes[2]));
        m_absDeterminant.setAbs(m_determinant);
    }
    template <int I>
    __forceinline void tryMaximizeDeterminant(const hkgpConvexHull *__restrict hull, int planeIndex) {
        VertexInfo variantInfo = *this;
        variantInfo.m_planes[I] = planeIndex;
        variantInfo.calculateDeterminant(hull);
        if (variantInfo.m_absDeterminant > m_absDeterminant)
            *this = variantInfo;
    }
};

// src: PC_PDB_2019 0x14181cd60
template <int Side, int N>
void _calcSideInfo(const hkgpConvexHull *__restrict hull, hkgpConvexHull::Triangle *__restrict triangle,
                   hkMxVector<N> &sides, hkVector4f &edgeMask, VertexInfo *__restrict vertexInfos) {
    hkgpConvexHullImpl::Triangle *face = static_cast<hkgpConvexHullImpl::Triangle *>(triangle);
    hkVector4f direction;
    const hkVector4f &end = hull->getSourcePosition(face->m_vertices[(Side + 1) % 3]);
    direction.setSub(end, hull->getSourcePosition(face->m_vertices[Side]));
    sides.setVector<Side>(direction);
    size_t edge = face->m_links[Side];
    int planeIndex = hull->getPlaneIndex(triangle);
    int vertexIndex =
        reinterpret_cast<const hkgpConvexHullImpl::HullVertex *>(face->m_vertices[Side])->m_index;
    const hkgpConvexHull::Triangle *neighbor =
        reinterpret_cast<const hkgpConvexHull::Triangle *>(edge & ~size_t(3));
    if (hull->getPlaneIndex(neighbor) != planeIndex)
        edgeMask.setComponent<Side>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    VertexInfo &info = vertexInfos[vertexIndex];
    switch (info.m_count) {
    case 2:
        if (info.m_planes[0] == planeIndex || info.m_planes[1] == planeIndex)
            return;
        info.m_planes[info.m_count] = planeIndex;
        info.m_count++;
        info.calculateDeterminant(hull);
        break;
    case 1:
        if (info.m_planes[0] == planeIndex)
            break;
    case 0:
        info.m_planes[info.m_count] = planeIndex;
        info.m_count++;
        break;
    default:
        if (info.m_planes[0] == planeIndex || info.m_planes[1] == planeIndex ||
            info.m_planes[2] == planeIndex)
            return;
        info.tryMaximizeDeterminant<0>(hull, planeIndex);
        info.tryMaximizeDeterminant<1>(hull, planeIndex);
        info.tryMaximizeDeterminant<2>(hull, planeIndex);
    }
}

template void _calcSideInfo<2, 4>(const hkgpConvexHull *__restrict, hkgpConvexHull::Triangle *__restrict,
                                  hkMxVector<4> &, hkVector4f &, VertexInfo *__restrict);

}
}   // namespace f4m_14181cd60

// @f4 0x14181d190
// hkMemoryAllocator::_bufAlloc<`anonymous namespace'::EdgeCollapseData>   hkmemoryallocator.h:187
namespace f4m_14181d1a0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_14181d1a0

// @f4 0x14181d1d0
// hkMemoryAllocator::_bufAlloc<hkArray<hkVector4f,hkContainerHeapAllocator> >   hkmemoryallocator.h:187
namespace f4m_14181d1e0 {
struct hkVector4f { float v[4]; };
struct hkContainerHeapAllocator;
template <class T, class A> class hkArray { public: T* m_data; int m_size; int m_capacityAndFlags; };

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class TYPE> TYPE* _bufAlloc(int& reqNumInOut);
};

// src: PC_PDB_2019 0x14181d1e0
template <>
hkArray<hkVector4f, hkContainerHeapAllocator>* hkMemoryAllocator::_bufAlloc<hkArray<hkVector4f, hkContainerHeapAllocator> >(int& reqNumInOut)
{
	const int SIZE_ELEM = sizeof(hkArray<hkVector4f, hkContainerHeapAllocator>);
	int n = reqNumInOut * SIZE_ELEM;
	void* p = bufAlloc(n);
	reqNumInOut = n / SIZE_ELEM;
	return static_cast<hkArray<hkVector4f, hkContainerHeapAllocator>*>(p);
}
}   // namespace f4m_14181d1e0

// @f4 0x14181d210
// hkMemoryAllocator::_bufAlloc<hkSphere>   hkmemoryallocator.h:187
namespace f4m_14181d220 {
// src: PC_PDB_2019 0x14181d220
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* hkMemoryAllocator_bufAlloc_2(hkMemoryAllocator& alloc, int& count)
{
    int bytes = count * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    count = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace f4m_14181d220

// @f4 0x14181d250
// hkAlgorithm::_explicitStackQuickSort<unsigned int,hkAlgorithm::less<unsigned int> >   hksort.inl:155
namespace f4m_14181d260 {
// src: PC_PDB_2019 0x14181d260

void __cdecl f4_14181d260(uint32_t* arr, int count) {
    if (count <= 1) {
        return;
    }
    uint32_t* loStack[64];
    uint32_t* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = arr + (count - 1);

    do {
        uint32_t* lo = loStack[sp];
        uint32_t* hi = hiStack[sp];
        for (;;) {
            uint32_t* i = lo;
            uint32_t* j = hi;
            uint32_t pivot = lo[(hi - lo) >> 1];
            do {
                while (*i < pivot) {
                    ++i;
                }
                while (pivot < *j) {
                    --j;
                }
                if (j >= i) {
                    if (j != i) {
                        uint32_t tmp = *j;
                        *j = *i;
                        *i = tmp;
                    }
                    --j;
                    ++i;
                }
            } while (i <= j);

            if (lo < j) {
                if (i < hi) {
                    if ((hi - i) > (j - lo)) {
                        loStack[sp] = i;
                        hiStack[sp] = hi;
                        ++sp;
                        hi = j;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = j;
                        ++sp;
                        lo = i;
                    }
                    continue;
                }
                hi = j;
                continue;
            }
            if (i < hi) {
                lo = i;
                continue;
            }
            break;
        }
        --sp;
    } while (sp >= 0);
}
}   // namespace f4m_14181d260

// @f4 0x14181d380
// hkgpConvexHullImpl::accumulateMass<1,2,0>   hkgpconvexhullinternals.h:1804
namespace f4m_14181d390 {
struct hkVector4f { __m128 m_quad; };
struct hkSimdFloat32 { __m128 m_real; };
struct hkMatrix4f { hkVector4f m_col0, m_col1, m_col2, m_col3; };

#define SPLAT(v, i) _mm_shuffle_ps(v, v, _MM_SHUFFLE(i, i, i, i))

static inline __m128 sumXYZ(__m128 v)
{
    return _mm_add_ps(_mm_add_ps(SPLAT(v, 1), SPLAT(v, 0)), SPLAT(v, 2));
}

static inline void setY(hkVector4f& dst, __m128 value)
{
    __m128 old = dst.m_quad;
    dst.m_quad = _mm_shuffle_ps(_mm_unpacklo_ps(old, value), old, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkgpConvexHullImpl
{
public:
    template <int I, int J, int K>
    void accumulateMass(const hkMatrix4f& mTransposed, const hkSimdFloat32& det, hkVector4f& diag, hkVector4f& offd);
};

// src: PC_PDB_2019 0x14181d390
template <>
void hkgpConvexHullImpl::accumulateMass<1, 2, 0>(const hkMatrix4f& mTransposed, const hkSimdFloat32& det, hkVector4f& diag, hkVector4f& offd)
{
    __m128 a = mTransposed.m_col1.m_quad;
    __m128 t = _mm_mul_ps(_mm_add_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)), a), a);
    __m128 d = _mm_add_ps(_mm_mul_ps(sumXYZ(t), det.m_real), SPLAT(diag.m_quad, 1));
    setY(diag, d);

    __m128 c = mTransposed.m_col2.m_quad;
    __m128 b = mTransposed.m_col0.m_quad;
    __m128 o = _mm_add_ps(_mm_mul_ps(sumXYZ(b), sumXYZ(c)), sumXYZ(_mm_mul_ps(b, c)));
    o = _mm_add_ps(_mm_mul_ps(o, det.m_real), SPLAT(offd.m_quad, 1));
    setY(offd, o);
}
}   // namespace f4m_14181d390

// @f4 0x14181d640
// hkgpTopology::Edge<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkgpConvexHullImpl::Vertex *>::applyFan<hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAs   hkgptopology.inl:103
namespace f4m_14181d650 {
class hkFourTransposedPointsf;

class hkGeometryProcessing {
public:
  static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f &a, const hkVector4f &b,
                                                        const hkVector4f &c, const hkVector4f &d) {
    hkMatrix3f m;
    m.getColumn<0>().setSub(b, a);
    m.getColumn<1>().setSub(c, a);
    m.getColumn<2>().setSub(d, a);
    return m.getDeterminant();
  }
};

namespace hkgpTopology {
template <class Derived, class Vertex, class Triangle, class VertexRef> struct Edge {
  Triangle *m_triangle;
  unsigned m_index;
  int index() const { return static_cast<int>(m_index); }
  static unsigned nextIndex(unsigned i) { return (9 >> (2 * i)) & 3; }
  static unsigned prevIndex(unsigned i) { return (18 >> (2 * i)) & 3; }
  VertexRef start() const { return m_triangle->vertex(index()); }
  VertexRef end() const { return m_triangle->vertex(nextIndex(m_index)); }
  VertexRef apex() const { return m_triangle->vertex(prevIndex(m_index)); }
  Derived previous() const { return Derived(m_triangle, prevIndex(m_index)); }
  Derived next() const { return Derived(m_triangle, nextIndex(m_index)); }
  hkUlong packedLink() const { return m_triangle->m_links[index()]; }
  Derived across() const { return Derived(packedLink()); }
  Derived self() const { return Derived(m_triangle, m_index); }
  hkUlong id() const { return hkUlong(m_triangle) + m_index; }
  template <class Action> bool applyFan(Action &action) const;
};
} // namespace hkgpTopology

class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    Vertex *vertex(int i) const { return m_vertices[i]; }
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex *> {
    Edge(Triangle *face, unsigned corner) {
      m_triangle = face;
      m_index = corner;
    }
    explicit Edge(hkUlong packed) {
      m_index = unsigned(packed & 3);
      m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    }
  };
  struct PositionAsTransform {};
  template <class Transform> struct FanVolume;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs,
        m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  __forceinline hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>(reinterpret_cast<const unsigned *>(v.m_x));
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};

template <class Transform> struct hkgpConvexHullImpl::FanVolume {
  hkgpConvexHullImpl *m_hull;
  float m_volume;

  __forceinline bool operator()(Edge edge) {
    const hkVector4f origin = m_hull->worldPosition(*edge.end());
    const hkVector4f start = m_hull->worldPosition(*edge.start());
    const hkVector4f apex = m_hull->worldPosition(*edge.apex());
    const hkVector4f oppositeApex = m_hull->worldPosition(*edge.across().apex());
    const hkSimdFloat32 volume =
        hkGeometryProcessing::tetrahedronVolume6(origin, start, apex, oppositeApex);
    m_volume += volume.getReal();
    return true;
  }
};

typedef hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex,
                           hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>
    HullEdge;
typedef hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform> HullFanVolume;

// src: PC_PDB_2019 0x14181d650
template <> template <> bool HullEdge::applyFan<HullFanVolume>(HullFanVolume &action) const {
  const auto start = self();
  auto edge = start;
  do {
    if (!action(edge))
      return false;
    const hkUlong link = edge.previous().packedLink();
    const unsigned corner = unsigned(link) & 3;
    const auto face = reinterpret_cast<hkgpConvexHullImpl::Triangle *>(link & ~hkUlong(3));
    edge = hkgpConvexHullImpl::Edge(face, corner);
    if (!face)
      break;
    if (hkUlong(face) + corner == start.id())
      return true;
  } while (true);

  // At a boundary, visit the remaining triangles from the other direction.
  edge = start.across().next();
  while (edge.m_triangle) {
    if (!action(edge))
      return false;
    edge = edge.across().next();
  }
  return true;
}
}   // namespace f4m_14181d650

// @f4 0x14181da70
// hkgpTopology::Edge<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkgpConvexHullImpl::Vertex *>::applyFan<hkgpConvexHullImpl::FanIncrementAndCheck>   hkgptopology.inl:103
namespace f4m_14181da80 {
// src: Havok 2014.1.0 SDK
class hkgpTopology {
public:
    typedef uintptr_t Uid;
    template<class T> static void unpackUid(Uid id, T*& triangle, unsigned& index) {
        index = unsigned(id & 3);
        triangle = reinterpret_cast<T*>(id & ~Uid(3));
    }
    template<class EDGE, class VERTEX, class TRIANGLE, class VERTEX_MEMBER>
    struct Edge {
        TRIANGLE* m_triangle;
        unsigned m_index;

        Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        static unsigned ip1mod3(unsigned i) { return (9 >> (i << 1)) & 3; }
        static unsigned ip2mod3(unsigned i) { return (18 >> (i << 1)) & 3; }
        EDGE self() const { return EDGE(m_triangle, m_index); }
        EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
        EDGE link() const { return EDGE(m_triangle->link(m_index)); }
        EDGE turnCw() const { return prev().link(); }
        EDGE turnCcw() const { return link().next(); }
        VERTEX_MEMBER& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        Uid uid() const { return reinterpret_cast<Uid>(m_triangle) + m_index; }
        bool isValid() const { return m_triangle != 0; }
        bool operator!=(const EDGE& e) const { return uid() != e.uid(); }
        template<class FNC> bool applyFan(FNC& fnc) const;
    };
};



class hkgpConvexHullImpl {
public:
    struct Vertex {
        Vertex* m_next;
        Vertex* m_prev;
        float m_source[4];
        float m_position[4];
    };

    // src: Havok 2014.1.0 SDK
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkgpTopology::Uid m_links[3];
        Vertex*& vertex(int i) { return m_vertices[i]; }
        hkgpTopology::Uid& link(int i) { return m_links[i]; }
    };

    struct Edge;
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> EdgeBase;
    struct Edge : EdgeBase {
        Edge(Triangle* t, unsigned i) : EdgeBase(t, i) {}
        Edge(const hkgpTopology::Uid& id) : EdgeBase(id) {}
    };

    struct FanIncrementAndCheck {
        bool m_visited;
        bool operator()(const Edge& edge) {
            float& count = edge.end()->m_position[3];
            count += 1.0f;
            if (count > 1.0f)
                m_visited = true;
            return true;
        }
    };
};

// src: PC_PDB_2019 0x14181da80
// src: Havok 2014.1.0 SDK
template<> template<>
bool hkgpConvexHullImpl::EdgeBase::applyFan(hkgpConvexHullImpl::FanIncrementAndCheck& fnc) const {
    hkgpConvexHullImpl::Edge base(self());
    hkgpConvexHullImpl::Edge curr(base);
    do {
        if (!fnc(curr))
            return false;
        curr = curr.turnCw();
    } while (curr.isValid() && curr != base);
    if (!curr.isValid()) {
        curr = base.turnCcw();
        while (curr.isValid()) {
            if (!fnc(curr))
                return false;
            curr = curr.turnCcw();
        }
    }
    return true;
}
}   // namespace f4m_14181da80

// @f4 0x14181fad0
// hkgpConvexHullImpl::classify<hkgpConvexHullImpl::PositionAsSource>   hkgpconvexhullinternals.h:2257
namespace f4m_14181fae0 {
// src: PC_PDB_2019 0x14181fae0

typedef float hkReal;

class hkSimdFloat32
{
public:
    void setZero() { m_real = _mm_setzero_ps(); }
    void store1(hkReal* p) const { _mm_store_ss(p, m_real); }

    void operator=(const hkSimdFloat32& v) { m_real = v.m_real; }

    void setMin(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_min_ps(a.m_real, b.m_real); }
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_max_ps(a.m_real, b.m_real); }

    void setAbs(const hkSimdFloat32& a)
    {
        m_real = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(a.m_real), 1), 1));
    }

    hkReal getReal() const { hkReal r; _mm_store_ss(&r, m_real); return r; }

    int operator<(const hkSimdFloat32& r) const { return _mm_ucomilt_ss(m_real, r.m_real); }
    int operator>(const hkSimdFloat32& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

class hkVector4f
{
public:
    void setMul(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_mul_ps(a.m_quad, b.m_quad); }

    void setXYZ_W(const hkVector4f& xyz, const hkVector4f& w)
    {
        m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
    }

    hkSimdFloat32 horizontalAdd4() const
    {
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 0, 3, 2)), m_quad);
        hkSimdFloat32 r;
        r.m_real = _mm_add_ps(_mm_shuffle_ps(sum0, sum0, _MM_SHUFFLE(2, 3, 0, 1)), sum0);
        return r;
    }

    // plane . (p.x, p.y, p.z, 1)
    hkSimdFloat32 dot4xyz1(const hkVector4f& p) const
    {
        hkVector4f t;
        t.setMul(p, *this);
        t.setXYZ_W(t, *this);
        return t.horizontalAdd4();
    }

    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    // Names reasoned from the classification logic below.
    enum Side
    {
        INPLANE  = 0,
        ABOVE    = 1,
        BELOW    = 2,
        CROSSING = 3
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* next() const { return m_next; }
        Vertex* prev() const { return m_prev; }

        Vertex*        m_next;      // 0x00
        Vertex*        m_prev;      // 0x08
        hkVector4f     m_source;    // 0x10
        int            iUnknown20;  // 0x20
        int            iUnknown24;  // 0x24
        int            iUnknown28;  // 0x28
        mutable hkReal m_scratch;   // 0x2C
    };

    struct PositionAsSource
    {
        static const hkVector4f& get(const Vertex* v) { return v->m_source; }
    };

    template <typename POSITION>
    hkgpConvexHull::Side classify(const hkVector4f& plane, const hkSimdFloat32& thickness, int* counts, hkSimdFloat32* bounds) const;

    void*   pConfig00;      // 0x00
    void*   pConfig08;      // 0x08
    void*   m_hull;         // 0x10
    void*   pMesh18;        // 0x18
    void*   pMesh20;        // 0x20
    void*   pMesh28;        // 0x28
    Vertex* m_firstVertex;  // 0x30 (m_mesh vertex list head)
};

template <>
hkgpConvexHull::Side hkgpConvexHullImpl::classify<hkgpConvexHullImpl::PositionAsSource>(const hkVector4f& plane, const hkSimdFloat32& thickness, int* counts, hkSimdFloat32* bounds) const
{
    hkSimdFloat32 tmpbounds[2];
    if (!bounds)
        bounds = tmpbounds;
    counts[0] = counts[1] = 0;
    bounds[0].setZero();
    bounds[1].setZero();

    for (const Vertex* v = m_firstVertex; v; v = v->next())
    {
        const hkSimdFloat32 d = plane.dot4xyz1(PositionAsSource::get(v));
        if (!v->prev())
        {
            bounds[0] = d;
            bounds[1] = d;
        }
        else
        {
            bounds[0].setMin(d, bounds[0]);
            bounds[1].setMax(d, bounds[1]);
        }

        hkSimdFloat32 absD;
        absD.setAbs(d);
        if (absD < thickness)
        {
            v->m_scratch = 0.0f;
        }
        else
        {
            d.store1(&v->m_scratch);
            hkSimdFloat32 zero;
            zero.setZero();
            if (d > zero)
                counts[0]++;
            else
                counts[1]++;
        }
    }

    if (counts[0] && counts[1])
        return hkgpConvexHull::CROSSING;
    if (counts[1] > counts[0])
        return hkgpConvexHull::BELOW;
    return counts[0] ? hkgpConvexHull::ABOVE : hkgpConvexHull::INPLANE;
}
}   // namespace f4m_14181fae0

// @f4 0x14181fe80
// hkArrayUtil::destruct<hkArray<int,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_14181fe90 {
// src: PC_PDB_2019 0x14181fe90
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
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_14181fe90
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14181fe90
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike_14181fe90>(CellLike_14181fe90* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14181fe90

// @f4 0x14181ff00
// hkArrayUtil::destruct<hkArray<hkVector4f,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_14181ff10 {
// src: PC_PDB_2019 0x14181ff10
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

struct hkVector4f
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
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14181ff10
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<hkVector4f, hkContainerHeapAllocator> >(
	hkArray<hkVector4f, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14181ff10

// @f4 0x14181ffb0
// hkAlgorithm::explicitStackQuickSort<unsigned int,hkAlgorithm::less<unsigned int> >   hksort.inl:244
namespace f4m_14181ffc0 {
// src: PC_PDB_2019 0x14181ffc0

void __cdecl f4_14181ffc0(uint32_t* arr, int count) {
    if (count <= 1) {
        return;
    }
    uint32_t* loStack[64];
    uint32_t* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = arr + (count - 1);

    do {
        uint32_t* lo = loStack[sp];
        uint32_t* hi = hiStack[sp];
        for (;;) {
            uint32_t* i = lo;
            uint32_t* j = hi;
            uint32_t pivot = lo[(hi - lo) >> 1];
            do {
                while (*i < pivot) {
                    ++i;
                }
                while (pivot < *j) {
                    --j;
                }
                if (j >= i) {
                    if (j != i) {
                        uint32_t tmp = *j;
                        *j = *i;
                        *i = tmp;
                    }
                    --j;
                    ++i;
                }
            } while (i <= j);

            if (lo < j) {
                if (i < hi) {
                    if ((hi - i) > (j - lo)) {
                        loStack[sp] = i;
                        hiStack[sp] = hi;
                        ++sp;
                        hi = j;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = j;
                        ++sp;
                        lo = i;
                    }
                    continue;
                }
                hi = j;
                continue;
            }
            if (i < hi) {
                lo = i;
                continue;
            }
            break;
        }
        --sp;
    } while (sp >= 0);
}
}   // namespace f4m_14181ffc0

// @f4 0x1418200e0
// hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsSource>   hkgpconvexhullinternals.h:1021
namespace f4m_1418200f0 {
class hkgpConvexHullImpl // src: PC_PDB_2019 0x1418200f0
{
public:
    struct PositionAsSource {}; // src: PC_PDB_2019 0x1418200f0

    struct HullVertex // src: PDB 1.10.155
    {
        HullVertex* m_next; // src: PDB 1.10.155
        void* m_pad08;
        hkVector4f m_source; // src: PDB 1.10.155
    };

    struct VertexList
    {
        void* m_allocator;
        HullVertex* m_used; // src: PDB 1.10.155
        int m_numUsed; // src: PDB 1.10.155
        unsigned int m_uid;
    };

    struct AbstractMesh
    {
        char m_pad00[0x10];
        VertexList m_vertices; // src: PDB 1.10.155
    };

    char m_pad00[0x18];
    AbstractMesh m_mesh; // src: PDB 1.10.155

    template <typename T>
    void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;
};

// src: PC_PDB_2019 0x1418200f0
template <>
void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsSource>(
    hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    int count = m_mesh.m_vertices.m_numUsed;
    hkVector4f* dest = positions.expandBy(count);
    for (const HullVertex* vertex = m_mesh.m_vertices.m_used; vertex != 0; vertex = vertex->m_next)
    {
        *dest++ = vertex->m_source;
    }
}
}   // namespace f4m_1418200f0

// @f4 0x141820180
// hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>   hkgpconvexhullinternals.h:1021
namespace f4m_141820190 {
// hkgpConvexHullImpl::fetchWorldPositions<PositionAsTransform>: appends every hull vertex, transformed back to world space.
// src: PC_PDB_2019 0x141820190

struct hkgpConvexHullImpl
{
    struct HullVertex
    {
        HullVertex* m_next;                 // 00
        char m_pad08[0x18];
        int m_pos[3];                   // 20
    };
    struct PositionAsTransform {};

    template <typename T> __forceinline void fetchWorldPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;

    char m_pad00[0x18];
    char m_pad18[0x18];
    HullVertex* m_vertexList;               // 30 (mesh vertex list)
    int m_numVertices;                  // 38
    char m_pad3c[0xd4];
    hkVector4f m_origin;                // 110
    hkVector4f m_scale;                 // 120
    hkVector4f m_scaleInv;              // 130
};

template <>
__forceinline void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    hkVector4f* out = positions.expandBy(m_numVertices);
    for (const HullVertex* v = m_vertexList; v; v = v->m_next)
    {
        hkIntVector iv;
        iv.set(v->m_pos[0], v->m_pos[1], v->m_pos[2], 0);
        hkVector4f p;
        iv.convertS32ToF32(p);
        p.zeroComponent<3>();
        p.mul(m_scaleInv);
        p.add(m_origin);
        *out++ = p;
    }
}

void hkgpConvexHullImpl_fetchWorldPositions(const hkgpConvexHullImpl* self, hkArray<hkVector4f, hkContainerHeapAllocator>& positions)
{
    self->fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(positions);
}
}   // namespace f4m_141820190

// @f4 0x1418213e0
// hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsSource>   hkgpconvexhullinternals.h:1837
namespace f4m_1418213f0 {
// hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsSource>() const
// src: PC_PDB_2019 0x1418213f0 (function name)
// src: PDB 1.10.155 (hkgpConvexHullImpl with its m_mesh and m_centroids, Vertex with m_source, PositionAsSource::get; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions,
//      hkgpAbstractMesh)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (PoolAllocator)

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }
        __forceinline int getSize() const { return (m_numUsed); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

    private:
        VERTEX m_vertices[3];
        hkUlong m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };

    struct Triangle
    {
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Triangle;

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        hkUint8 m_plane[32];
        int m_pid;
        int m_index;
    };

    struct PositionAsSource
    {
        static const hkVector4f& get(const hkgpConvexHullImpl*, const Vertex* v) { return v->m_source; }
    };

    template <typename Source>
    const hkVector4f& getCentroid() const;

    hkUint8 m_gap00[0x18];
    hkgpAbstractMesh<Edge, Vertex, Triangle> m_mesh;
    hkUint8 m_gap58[0x38];
    mutable hkVector4f m_centroids[2];
};

template <>
const hkVector4f& hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsSource>() const
{
    hkVector4f& c = m_centroids[0];
    if (c.getComponent<3>().isEqual(hkSimdReal::getConstant<HK_QUADREAL_MAX>()))
    {
        c.setZero();
        for (const Vertex* v = m_mesh.m_vertices.getFirst(); v; v = v->next())
        {
            c.add(PositionAsSource::get(this, v));
        }
        const int n = m_mesh.m_vertices.getSize();
        if (n)
        {
            hkSimdReal inv;
            inv.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdReal::fromInt32(n));
            c.mul(inv);
        }
        c.zeroComponent<3>();
    }
    return c;
}
}   // namespace f4m_1418213f0

// @f4 0x141821460
// hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsTransform>   hkgpconvexhullinternals.h:1837
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141821470 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkgpConvexHullImpl {
public:
    struct HullVertex {
        HullVertex* m_next;
        uint8_t pad08[0x18];
        int m_x;
        int m_y;
        int m_z;
    };

    struct PositionAsTransform {
        static const int INDEX = 1;
    };

    uint8_t pad00[0x30];
    HullVertex* m_vertices;
    int m_numVertices;
    uint8_t pad3c[0x54];
    mutable hkVector4f m_centroids[2];
    uint8_t padb0[0x60];
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;

    template <typename Source>
    const hkVector4f& getCentroid() const;
};

// src: PC_PDB_2019 0x141821470
template <>
const hkVector4f& hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsTransform>() const {
    hkVector4f& centroid = m_centroids[PositionAsTransform::INDEX];
    if (centroid.getComponent<3>().isEqual(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>())) {
        centroid.setZero();
        for (const HullVertex* v = m_vertices; v != 0; v = v->m_next) {
            hkIntVector iv;
            iv.set(v->m_x, v->m_y, v->m_z, 0);
            hkVector4f p;
            iv.convertS32ToF32(p);
            p.zeroComponent<3>();
            p.setAddMul(m_origin, p, m_scaleInv);
            centroid.add(p);
        }
        if (m_numVertices) {
            hkSimdFloat32 invCount;
            invCount.setFromInt32(m_numVertices);
            invCount.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(invCount);
            centroid.mul(invCount);
        }
        centroid.zeroComponent<3>();
    }
    return centroid;
}
}   // namespace f4m_141821470
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141821510
// hkSimdFloat32::getConstant<22>   hkssesimdreal.inl:20
namespace f4m_141821520 {
extern __m128 DAT_1438285b0;

__m128* hkSimdFloat32_getConstant(__m128* result)
{
    *result = DAT_1438285b0;
    return result;
}
}   // namespace f4m_141821520

// @f4 0x141821520
// hkgpConvexHullImpl::getFarthestVertex<hkgpConvexHullImpl::PositionAsSource>   hkgpconvexhullinternals.h:893
namespace f4m_141821530 {
struct Node_141821530
{
    Node_141821530* next;          
    uint64_t unk08;
    __declspec(align(16)) float position[4];  
};

struct List_141821530
{
    uint8_t unk00[0x30];
    Node_141821530* head;          
};

void hkgpConvexHullImpl_getFarthestVertex(List_141821530* list, const float* target, float* out)
{
    __m128 targetVec = _mm_load_ps(target);
    _mm_store_ps(out, targetVec);

    __m128 best = _mm_setzero_ps();
    Node_141821530* node = list->head;
    while (node != 0)
    {
        __m128 nodePos = _mm_load_ps(node->position);
        __m128 diff = _mm_sub_ps(_mm_load_ps(target), nodePos);
        __m128 sq = _mm_mul_ps(diff, diff);
        __m128 sumYX = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0));
        __m128 total = _mm_add_ps(sumYX, _mm_shuffle_ps(sq, sq, 0xaa));
        if (_mm_ucomigt_ss(total, best))
        {
            best = total;
            _mm_store_ps(out, nodePos);
        }
        node = node->next;
    }
}
}   // namespace f4m_141821530

// @f4 0x141821580
// hkgpConvexHullImpl::getFarthestVertex<hkgpConvexHullImpl::PositionAsTransform>   hkgpconvexhullinternals.h:893
namespace f4m_141821590 {
class hkFourTransposedPointsf;

// src: PC_PDB_2019 for the hull and config types. Config members describe the build options.
class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        float m_minCosFaceAngle;
        float m_minCosEdgeAngle;
        float m_scale;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
    };
};

// src: PC_PDB_2019 for the hull layout and nested types. Vertex and mesh members are inferred from their use.
class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x;
        int m_y;
        int m_z;
        int m_index;
    };

    struct Triangle;

    class Mesh
    {
    public:
        virtual ~Mesh();

        void* m_vertexPool;
        void* m_trianglePool;
        Vertex* m_firstVertex;
        Vertex* m_lastVertex;
        Triangle* m_firstTriangle;
        Triangle* m_lastTriangle;
        int m_numVertices;
        int m_numTriangles;
    };

    struct PositionAsTransform
    {
        static __forceinline hkVector4f get(
            const hkIntVector& coordinates, const hkVector4f& scale, const hkVector4f& origin)
        {
            hkVector4f position;
            coordinates.convertS32ToF32(position);
            position.zeroComponent<3>();
            position.setAddMul(origin, position, scale);
            return position;
        }
    };

    template <class Position>
    void getFarthestVertex(const hkVector4f& point, hkVector4f& vertexOut) const;

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

// src: PC_PDB_2019 0x141821590
template <>
void hkgpConvexHullImpl::getFarthestVertex<hkgpConvexHullImpl::PositionAsTransform>(
    const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 bestDistance;
    bestDistance.setZero();
    vertexOut = point;
    for (const Vertex* vertex = m_mesh.m_firstVertex; vertex; vertex = vertex->m_next)
    {
        hkIntVector coordinates;
        coordinates.set(vertex->m_x, vertex->m_y, vertex->m_z, 0);
        const hkVector4f scale = m_scaleInv;
        const hkVector4f origin = m_origin;
        const hkVector4f position = PositionAsTransform::get(coordinates, scale, origin);
        const hkSimdFloat32 distance = point.distanceToSquared(position);
        if (distance > bestDistance)
        {
            bestDistance = distance;
            hkUint32 packedCoordinates[4];
            coordinates.storeNotAligned<4>(packedCoordinates);
            hkIntVector nearestCoordinates;
            nearestCoordinates.loadNotAligned<4>(packedCoordinates);
            vertexOut = PositionAsTransform::get(nearestCoordinates, scale, origin);
        }
    }
}
}   // namespace f4m_141821590

// @f4 0x141821740
// hkgpConvexHullImpl::getNearestVertex<hkgpConvexHullImpl::PositionAsTransform>   hkgpconvexhullinternals.h:877
namespace f4m_141821750 {
class hkFourTransposedPointsf;

// src: PC_PDB_2019 for the hull and config types. Config members describe the build options.
class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        float m_minCosFaceAngle;
        float m_minCosEdgeAngle;
        float m_scale;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
    };
};

// src: PC_PDB_2019 for the hull layout and nested types. Vertex and mesh members are inferred from their use.
class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x;
        int m_y;
        int m_z;
        int m_index;
    };

    struct Triangle;

    class Mesh
    {
    public:
        virtual ~Mesh();

        void* m_vertexPool;
        void* m_trianglePool;
        Vertex* m_firstVertex;
        Vertex* m_lastVertex;
        Triangle* m_firstTriangle;
        Triangle* m_lastTriangle;
        int m_numVertices;
        int m_numTriangles;
    };

    struct PositionAsTransform
    {
        static __forceinline hkVector4f get(
            const hkIntVector& coordinates, const hkVector4f& scale, const hkVector4f& origin)
        {
            hkVector4f position;
            coordinates.convertS32ToF32(position);
            position.zeroComponent<3>();
            position.setAddMul(origin, position, scale);
            return position;
        }
    };

    template <class Position>
    void getNearestVertex(const hkVector4f& point, hkVector4f& vertexOut) const;

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

// src: PC_PDB_2019 0x141821750
template <>
void hkgpConvexHullImpl::getNearestVertex<hkgpConvexHullImpl::PositionAsTransform>(
    const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 bestDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    vertexOut = point;
    for (const Vertex* vertex = m_mesh.m_firstVertex; vertex; vertex = vertex->m_next)
    {
        hkIntVector coordinates;
        coordinates.set(vertex->m_x, vertex->m_y, vertex->m_z, 0);
        const hkVector4f scale = m_scaleInv;
        const hkVector4f origin = m_origin;
        const hkVector4f position = PositionAsTransform::get(coordinates, scale, origin);
        const hkSimdFloat32 distance = point.distanceToSquared(position);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            hkUint32 packedCoordinates[4];
            coordinates.storeNotAligned<4>(packedCoordinates);
            hkIntVector nearestCoordinates;
            nearestCoordinates.loadNotAligned<4>(packedCoordinates);
            vertexOut = PositionAsTransform::get(nearestCoordinates, scale, origin);
        }
    }
}
}   // namespace f4m_141821750

// @f4 0x141821850
// hkAllocateStack<`anonymous namespace'::VertexInfo>   hkmemoryrouter.h:370
namespace f4m_141821860 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkcdStaticTree
{
    class DynamicStorage5;

    template <class Storage>
    class Tree
    {
    public:
        struct Slot;
    };
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot StackSlot;

StackSlot* hkAllocateStack_f(int count, char const* name);

struct hkLifoAllocator
{
    uint8_t unknown000[0x10];
    int32_t unknown010;
    uint8_t unknown014[4];
    uint64_t unknown018;
    uint64_t unknown020;

protected:
    void* allocateFromNewSlab(int size);

    friend StackSlot* hkAllocateStack_f(int count, char const* name);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

StackSlot* hkAllocateStack_f(int count, char const* name)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = (count * 3) * 16;
    size = (size + 0x7f) & 0xffffff80;
    uint64_t oldPointer = allocator->unknown018;
    uint64_t newPointer = oldPointer + size;
    if ((size > allocator->unknown010) || (newPointer > allocator->unknown020))
        return (StackSlot*)allocator->allocateFromNewSlab(size);
    allocator->unknown018 = newPointer;
    return (StackSlot*)oldPointer;
}
}   // namespace f4m_141821860

// @f4 0x1418218a0
// hkAllocateStack<hkMxVector<4> >   hkmemoryrouter.h:370
namespace f4m_1418218b0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1418218b0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_2(int count)
{
    hkLifoAllocator_1418218b0* stack = (hkLifoAllocator_1418218b0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 64);
}
}   // namespace f4m_1418218b0

// @f4 0x1418218f0
// hkDeallocateStack<`anonymous namespace'::VertexInfo>   hkmemoryrouter.h:383
namespace f4m_141821900 {
struct hkLifoAllocator_141821900;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141821900* self, void* p, int numBytes);

struct hkLifoAllocator_141821900 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator_141821900;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141821900* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput_141821900 { char d[48]; };

// src: PC_PDB_2019 0x141821900
void hkDeallocateStack_f(hkbGeneratorOutput_141821900* ptr, int n) {
    int bytes = (n * 48 + 127) & ~127;
    hkLifoAllocator_141821900* stack = (hkLifoAllocator_141821900*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141821900

// @f4 0x141821960
// hkDeallocateStack<hkMxVector<4> >   hkmemoryrouter.h:383
namespace f4m_141821970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element_141821970 {
    char bytes[0x40];
};

// src: PC_PDB_2019 0x141821970 (hkDeallocateStack<hkMxVector<4> >)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_2(Element_141821970* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_141821970) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_141821970

// @f4 0x141821c70
// hkgpConvexHullImpl::planeFromTriangle<hkgpConvexHullImpl::PositionAsTransform>   hkgpconvexhullinternals.h:466
namespace f4m_141821c80 {
class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct PositionAsTransform {};
  template <class Transform>
  hkVector4f planeFromTriangle(const Triangle* triangle, bool normalize) const;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>((const unsigned *)v.m_x);
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};

// src: PC_PDB_2019 0x141821c80
template <>
hkVector4f hkgpConvexHullImpl::planeFromTriangle<hkgpConvexHullImpl::PositionAsTransform>(
    const Triangle* triangle, bool normalize) const {
    hkVector4f c = worldPosition(*triangle->m_vertices[2]);
    hkVector4f b = worldPosition(*triangle->m_vertices[1]);
    hkVector4f a = worldPosition(*triangle->m_vertices[0]);
    hkVector4f ab, ac, plane;
    ab.setSub(b, a);
    ac.setSub(c, a);
    plane.setCross(ab, ac);
    if (normalize)
        plane.normalizeIfNotZero<3>();
    plane.setPlaneConstant(a);
    return plane;
}
}   // namespace f4m_141821c80

// @f4 0x141821e20
// hkAlgorithm::quickSort<hkgpConvexHullImpl::Triangle *,hkgpConvexHullImpl::Triangle::SortByPlaneId>   hksort.inl:143
namespace f4m_141821e30 {
// src: PC_PDB_2019 0x141821e30

// The element the sort orders.
struct SortData;

// The comparison functor the sort carries along.
struct Less
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive(SortData* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort(SortData* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_141821e30

// @f4 0x141821e60
// hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedEdge,hkAlgorithm::less<hkgpConvexHullImpl::SortedEdge> >   hksort.inl:143
namespace f4m_141821e70 {
// src: PC_PDB_2019 0x141821e70

namespace hkgpConvexHullImpl
{

struct SortedEdge
{
};

}   // namespace hkgpConvexHullImpl

namespace hkAlgorithm
{

template<class T>
class less
{
};

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<hkgpConvexHullImpl::SortedEdge, less<hkgpConvexHullImpl::SortedEdge> >(
    hkgpConvexHullImpl::SortedEdge *pArr, int iSize, less<hkgpConvexHullImpl::SortedEdge> cmpLess);

}   // namespace hkAlgorithm
}   // namespace f4m_141821e70

// @f4 0x141821ea0
// hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle,hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle> >   hksort.inl:143
namespace f4m_141821eb0 {
// src: PC_PDB_2019 0x141821eb0
// hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkgpConvexHullImpl
{
public:
	struct SortedTriangle
	{
	};
};

template void hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>>(hkgpConvexHullImpl::SortedTriangle* pArr, int iSize, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle> cmpLess);
}   // namespace f4m_141821eb0

// @f4 0x141821ec0
// hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::Triangle *,hkgpConvexHullImpl::Triangle::SortByPlaneId>   hksort.inl:92
namespace f4m_141821ed0 {
// src: PDB 1.10.155

struct Triangle_141821ed0 {
    uint8_t unk00[0x58];
    int32_t planeId;
};

struct SortByPlaneId_141821ed0 {
    __forceinline bool operator()(const Triangle_141821ed0* a, const Triangle_141821ed0* b) const {
        return a->planeId < b->planeId;
    }
};

void quickSortRecursive_141821ed0(
    Triangle_141821ed0** pArr,
    int d,
    int h,
    SortByPlaneId_141821ed0 cmpLess)
{
    int i, j;
    Triangle_141821ed0* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Triangle_141821ed0* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141821ed0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141821ed0

// @f4 0x141821fa0
// hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::SortedEdge,hkAlgorithm::less<hkgpConvexHullImpl::SortedEdge> >   hksort.inl:92
namespace f4m_141821fb0 {
// src: PDB 1.10.155

struct SortedEdge_141821fb0 {
    uint64_t a;
    uint64_t b;
    float score;
    uint32_t pad;
};
struct LessSE_141821fb0 {
    __forceinline bool operator()(const SortedEdge_141821fb0& a, const SortedEdge_141821fb0& b) const {
        return ((a.score - b.score) * -1.0f) > 0.0f;
    }
};

void quickSortRecursive_141821fb0(
    SortedEdge_141821fb0* pArr,
    int d,
    int h,
    LessSE_141821fb0 cmpLess)
{
    int i, j;
    __declspec(align(16)) SortedEdge_141821fb0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                SortedEdge_141821fb0& a = pArr[i];
                SortedEdge_141821fb0& b = pArr[j];
                __declspec(align(16)) SortedEdge_141821fb0 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141821fb0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141821fb0

// @f4 0x141822130
// hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::SortedTriangle,hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle> >   hksort.inl:92
namespace f4m_141822140 {
// src: PDB 1.10.155

struct SortedTriangle_141822140 {
    void* tri;
    float score;
    uint32_t pad;
};
struct LessST_141822140 {
    __forceinline bool operator()(const SortedTriangle_141822140& a, const SortedTriangle_141822140& b) const {
        return (a.score - b.score) > 0.0f;
    }
};

void quickSortRecursive_141822140(
    SortedTriangle_141822140* pArr,
    int d,
    int h,
    LessST_141822140 cmpLess)
{
    int i, j;
    __declspec(align(16)) SortedTriangle_141822140 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                SortedTriangle_141822140& a = pArr[i];
                SortedTriangle_141822140& b = pArr[j];
                __declspec(align(16)) SortedTriangle_141822140 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141822140(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141822140

// @f4 0x1418232e0
// `anonymous namespace'::VertexInfo::tryMaximizeDeterminant<1>   hkgpconvexhull.cpp:1332
namespace f4m_1418232f0 {
// src: PC_PDB_2019 0x1418232f0

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    const hkVector4f& getPlane(int planeIndex) const;
};

struct VertexInfo
{
    int m_vertex;                // 0x00
    int m_planeIndex[3];         // 0x04
    __m128 m_value;              // 0x10
    __m128 m_determinant;        // 0x20
};

void VertexInfo_tryMaximizeDeterminant(VertexInfo* self, const hkgpConvexHull* hull, int planeIndex)
{
    VertexInfo variantInfo = *self;

    const int index0 = variantInfo.m_planeIndex[0];
    const int index2 = variantInfo.m_planeIndex[2];

    const hkVector4f& planeNew = hull->getPlane(planeIndex);
    const hkVector4f& planeA = hull->getPlane(index0);

    const __m128 cross = _mm_sub_ps(
        _mm_mul_ps(_mm_shuffle_ps(planeNew.m_quad, planeNew.m_quad, _MM_SHUFFLE(3, 0, 2, 1)), planeA.m_quad),
        _mm_mul_ps(planeNew.m_quad, _mm_shuffle_ps(planeA.m_quad, planeA.m_quad, _MM_SHUFFLE(3, 0, 2, 1))));

    const hkVector4f& planeB = hull->getPlane(index2);

    const __m128 product = _mm_mul_ps(
        _mm_shuffle_ps(cross, cross, _MM_SHUFFLE(3, 0, 2, 1)), planeB.m_quad);
    const __m128 sum = _mm_add_ps(
        _mm_add_ps(_mm_shuffle_ps(product, product, _MM_SHUFFLE(0, 0, 0, 0)),
                   _mm_shuffle_ps(product, product, _MM_SHUFFLE(1, 1, 1, 1))),
        _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2)));
    const __m128 absSum = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(sum), 1), 1));

    if (_mm_ucomigt_ss(absSum, self->m_determinant))
    {
        self->m_vertex = variantInfo.m_vertex;
        self->m_planeIndex[0] = variantInfo.m_planeIndex[0];
        self->m_planeIndex[1] = planeIndex;
        self->m_planeIndex[2] = variantInfo.m_planeIndex[2];
        self->m_value = sum;
        self->m_determinant = absSum;
    }
}
}   // namespace f4m_1418232f0

// @f4 0x1418233f0
// `anonymous namespace'::VertexInfo::tryMaximizeDeterminant<2>   hkgpconvexhull.cpp:1332
namespace f4m_141823400 {
__declspec(align(16)) struct Vector4_141823400
{
    float components[4];              
};

struct VertexInfo_141823400
{
    uint32_t planes[4];               
    __m128 determinant;               
    __m128 best;                      
};

extern const Vector4_141823400* hkgpConvexHull_getPlane(void* hull, int planeIndex);



// src: PC_PDB_2019 0x141823400
void VertexInfo_tryMaximizeDeterminant_2(VertexInfo_141823400* info, void* hull, int planeIndex)
{
    VertexInfo_141823400 variantInfo = *info;

    __m128i planeBits = _mm_castps_si128(_mm_load_ps(reinterpret_cast<const float*>(variantInfo.planes)));
    __m128i shifted = _mm_srli_si128(planeBits, 8);
    int secondPlane = _mm_cvtsi128_si32(shifted);
    const Vector4_141823400* planeA = hkgpConvexHull_getPlane(hull, secondPlane);

    planeBits = _mm_srli_si128(planeBits, 4);
    int firstPlane = _mm_cvtsi128_si32(planeBits);
    const Vector4_141823400* planeB = hkgpConvexHull_getPlane(hull, firstPlane);

    __m128 a = _mm_load_ps(planeA->components);
    __m128 first = a;
    __m128 b = _mm_load_ps(planeB->components);
    first = _mm_shuffle_ps(first, a, 0xc9);
    first = _mm_mul_ps(first, b);
    b = _mm_shuffle_ps(b, b, 0xc9);
    b = _mm_mul_ps(b, a);
    __m128 cross = _mm_sub_ps(first, b);

    const Vector4_141823400* planeC = hkgpConvexHull_getPlane(hull, planeIndex);
    cross = _mm_shuffle_ps(cross, cross, 0xc9);
    cross = _mm_mul_ps(cross, _mm_load_ps(planeC->components));

    __m128 lane0 = _mm_shuffle_ps(cross, cross, 0x00);
    __m128 lane1 = _mm_shuffle_ps(cross, cross, 0x55);
    __m128 lane2 = _mm_shuffle_ps(cross, cross, 0xaa);
    __m128 determinant = _mm_add_ps(_mm_add_ps(lane1, lane0), lane2);

    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(determinant), 1), 1));

    if (_mm_ucomigt_ss(absolute, info->best)) {
        ((uint32_t*)info)[0] = variantInfo.planes[0];
        (&info->planes[0])[1] = (uint32_t)firstPlane;
        (&info->planes[0])[2] = (uint32_t)secondPlane;
        (&info->planes[0])[3] = (uint32_t)planeIndex;
        _mm_store_ps((float *)(&info->determinant), determinant);
        _mm_store_ps((float *)(&info->best), absolute);
    }
}
}   // namespace f4m_141823400

// @f4 0x1418234f0
// `anonymous namespace'::VertexInfo::tryMaximizeDeterminant<0>   hkgpconvexhull.cpp:1332
namespace f4m_141823500 {
struct VertexInfo_141823500
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    __m128 accumulated;
    __m128 checked;
};

extern "C" __m128* hkgpConvexHull_getPlane(void* hull, int planeIndex);

// src: PC_PDB_2019 0x141823500
void VertexInfo_tryMaximizeDeterminant_3(VertexInfo_141823500* self, void* hull, int planeIndex)
{
    VertexInfo_141823500 variantInfo = *self;
    __m128 initial = _mm_load_ps((const float*)&variantInfo);
    uint32_t third = variantInfo.third;
    __m128* firstPlane = hkgpConvexHull_getPlane(hull, (int)third);
    __m128* secondPlane = hkgpConvexHull_getPlane(hull, planeIndex);
    hkVector4f cross;
    cross.setCross(*(const hkVector4f*)secondPlane, *(const hkVector4f*)firstPlane);
    uint32_t fourth = (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(_mm_castps_si128(initial), 12));
    __m128* thirdPlane = hkgpConvexHull_getPlane(hull, (int)fourth);
    __m128 summed = cross.dot<3>(*(const hkVector4f*)thirdPlane).m_real;
    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(summed), 1), 1));
    if (_mm_ucomigt_ss(absolute, self->checked))
    {
        (&self->first)[0] = variantInfo.first;
        self->second = (uint32_t)planeIndex;
        self->third = third;
        (&self->fourth)[0] = fourth;
        self->accumulated = summed;
        self->checked = absolute;
    }
}
}   // namespace f4m_141823500

// @f4 0x141823720
// hkArray<int,hkContainerTempAllocator>::hkArray<int,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_141823730 {
// The heap every buffer's block comes from.
class Allocator;

extern void* hkContainerTempAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141823730 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141823730 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141823730& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141823730* hkArray_ctor(ItemArray_141823730* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141823730::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141823730::Allocate(*reinterpret_cast<BufferHeap_141823730*>(reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141823730::kNotOwned);
    return array;
}
}   // namespace f4m_141823730

// @f4 0x1418238d0
// hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>::hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_1418238e0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_1418238e0()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element_1418238e0 {
    char bytes[0x20];
};

struct Array_1418238e0 {
    Element_1418238e0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1418238e0 (hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>::hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_1418238e0* hkArray_ctor_2(Array_1418238e0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_1418238e0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_1418238e0);
        data = (Element_1418238e0*)getAllocator_1418238e0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_1418238e0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_1418238e0

// @f4 0x141823a10
// hkArray<hkArray<hkVector4f,hkContainerHeapAllocator>,hkContainerHeapAllocator>::hkArray<hkArray<hkVector4f,hkContainerHeapAllocator>,hkContainerHeapAllocator>   hkarray.inl:540
namespace f4m_141823a20 {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy);
    }

    static __forceinline void constructWithCopyPod(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    // Array of n default-constructed elements.
    // src: PC_PDB_2019 0x141823a20
    explicit hkArray(int n)
    {
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::construct(p, size);
    }
};

template hkArray<hkArray<hkVector4f, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int n);
}   // namespace f4m_141823a20

// @f4 0x141823ac0
// hkArray<hkAabb,hkContainerTempAllocator>::hkArray<hkAabb,hkContainerTempAllocator>   hkarray.inl:552
namespace f4m_141823ad0 {
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class T> T* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(T);
		int n = reqNumInOut * SIZE_ELEM;
		void* p = bufAlloc(n);
		reqNumInOut = n / SIZE_ELEM;
		return static_cast<T*>(p);
	}
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

struct hkArrayUtil
{
	template <class T> static void construct(T* t, int n, const T& tcopy)
	{
		for (int i = 0; i < n; ++i)
			::new (t + i) T(tcopy);
	}
};

template <class T, class Allocator> class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
	hkArray(int n, const T& t);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141823ad0
template <>
hkArray<hkAabb, hkContainerTempAllocator>::hkArray(int n, const hkAabb& t)
{
	m_data = 0;
	m_size = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	const int size = n;
	hkAabb* p = 0;
	if (n)
		p = hkContainerTempAllocator::get()._bufAlloc<hkAabb>(n);
	m_data = p;
	m_size = size;
	m_capacityAndFlags = n ? n : DONT_DEALLOCATE_FLAG;
	hkArrayUtil::construct(m_data, size, t);
}
}   // namespace f4m_141823ad0

// @f4 0x141823b90
// hkArray<hkSphere,hkContainerTempAllocator>::hkArray<hkSphere,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_141823ba0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_141823ba0()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element_141823ba0 {
    char bytes[0x10];
};

struct Array_141823ba0 {
    Element_141823ba0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141823ba0 (hkArray<hkSphere,hkContainerTempAllocator>::hkArray<hkSphere,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_141823ba0* hkArray_ctor_3(Array_141823ba0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_141823ba0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_141823ba0);
        data = (Element_141823ba0*)getAllocator_141823ba0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_141823ba0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_141823ba0

// @f4 0x141823e00
// hkLocalArray<`anonymous namespace'::VertexInfo>::hkLocalArray<`anonymous namespace'::VertexInfo>   hklocalarray.h:35
namespace f4m_141823e10 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator_14156f700
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_14156f700* allocator, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkLocalArray_14156f700
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
    void* localMemory;          // 0x10
    int initialCapacity;        // 0x18

    hkLocalArray_14156f700* hkLocalArray_ctor(int n);
};

hkLocalArray_14156f700* hkLocalArray_14156f700::hkLocalArray_ctor(int n)
{
    capacityAndFlags = DONT_DEALLOCATE_FLAG;
    initialCapacity = n;
    data = 0;
    size = 0;
    void* mem = 0;
    if (n != 0)
    {
        hkLifoAllocator_14156f700* a = (hkLifoAllocator_14156f700*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (n * 48 + 127) & ~127;
        char* p = a->cur;
        char* next = p + bytes;
        if (bytes > a->slabSize || next > a->end)
            p = (char*)hkLifoAllocator_allocateFromNewSlab(a, bytes);
        else
            a->cur = next;
        mem = p;
    }
    data = mem;
    localMemory = mem;
    capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return this;
}
}   // namespace f4m_141823e10

// @f4 0x141823e80
// hkLocalBuffer<hkMxVector<4> >::hkLocalBuffer<hkMxVector<4> >   hklocalbuffer.h:69
namespace f4m_141823e90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

template <int M>
class hkMxVector {
    __m128 m_vec[M];
};

class hkLifoAllocator {
public:
    void* blockAlloc(int numBytes) {
        char* current = m_cur;
        const int alignedSize = (numBytes + 127) & ~127;
        char* next = current + alignedSize;
        if (alignedSize > m_slabSize || next > m_end) {
            return allocateFromNewSlab(alignedSize);
        }
        m_cur = next;
        return current;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char allocatorPrefix[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
};

template <class T>
class hkFixedArray {
protected:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x141823e90
template <>
hkLocalBuffer<hkMxVector<4> >::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    m_data = static_cast<hkMxVector<4>*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMxVector<4>))));
    m_size = capacity;
}
}   // namespace f4m_141823e90

// @f4 0x141824050
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkContainerHeapAllocator>::EdgeIterator::EdgeIterator   hkgpabstractmesh.h:192
namespace f4m_141824060 {
struct hkgpConvexHullImpl
{
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpConvexHullImpl::Vertex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t m_coords[3];
};

struct hkgpConvexHullImpl::Triangle
{
    uint64_t unk00;
    uint64_t unk08;
    Vertex* m_vertices[3];
    uint64_t m_links[3];
};

struct hkgpConvexHullImpl::Edge
{
    Triangle* m_triangle;
    int32_t m_index;
    uint32_t m_pad;

    bool isValid() const { return m_triangle != 0; }
    bool isBound() const { return (m_triangle->m_links[m_index] & ~3ULL) != 0; }

    bool isMaster() const
    {
        const Vertex* v0 = m_triangle->m_vertices[m_index];
        const int32_t nextIdx = static_cast<int32_t>((9LL >> (m_index + m_index)) & 3);
        const Vertex* v1 = m_triangle->m_vertices[nextIdx];
        for (int i = 0; i < 3; ++i)
        {
            if (v0->m_coords[i] < v1->m_coords[i])
            {
                return true;
            }
            if (v0->m_coords[i] > v1->m_coords[i])
            {
                return !isBound();
            }
        }
        return true;
    }
};

template <class EDGE, class VERTEX, class TRIANGLE, class ALLOCATOR>
struct hkgpAbstractMesh
{
    struct EdgeIterator
    {
    private:
        EDGE m_edge;

        EdgeIterator(EDGE first);
        void next();
    };
};

// src: PC_PDB_2019 0x141824060
template <>
hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::EdgeIterator(hkgpConvexHullImpl::Edge first)
    : m_edge(first)
{
    if (m_edge.isValid())
    {
        const hkgpConvexHullImpl::Triangle* tri = m_edge.m_triangle;
        const int32_t idx = m_edge.m_index;
        const int32_t nextIdx = static_cast<int32_t>((9LL >> (idx + idx)) & 3);
        const hkgpConvexHullImpl::Vertex* v1 = tri->m_vertices[nextIdx];
        const hkgpConvexHullImpl::Vertex* v0 = tri->m_vertices[idx];
        for (int i = 0; i < 3; ++i)
        {
            if (v0->m_coords[i] < v1->m_coords[i])
            {
                return;
            }
            if (v0->m_coords[i] > v1->m_coords[i])
            {
                if ((tri->m_links[idx] & ~3ULL) != 0)
                {
                    next();
                }
                return;
            }
        }
    }
}
}   // namespace f4m_141824060

// @f4 0x1418242c0
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImp   hkgpabstractmesh.inl:11
namespace f4m_1418242d0 {
void hkGeometryProcessing_PoolAllocator_dtor(void*);
void hkgpAbstractMeshDefinitions_List_reset(void*);

void hkgpAbstractMeshDefinitions_List_dtor(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor(apArg1);
}
}   // namespace f4m_1418242d0

// @f4 0x1418242e0
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl:   hkgpabstractmesh.inl:11
namespace f4m_1418242f0 {
void hkGeometryProcessing_PoolAllocator_dtor_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_2(void*);

void hkgpAbstractMeshDefinitions_List_dtor_2(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_2(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_2(apArg1);
}
}   // namespace f4m_1418242f0

// @f4 0x141824300
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>::~PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>   hkgeometryprocessing.inl:101
namespace f4m_141824310 {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* block, int numBytes) throw();   // 0x10
};

class hkMemoryAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocatorImpl hkContainerHeapAllocator_s_alloc;

struct hkgpConvexHullImpl
{
    struct Triangle { char data[0x80]; };
};

namespace hkGeometryProcessing {

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char data[0x1008];
        Pool* m_prev;       // 0x1008
        Pool* m_next;       // 0x1010
        char pad[8];
    };

    ~PoolAllocator();
    Pool* m_firstPool;
};

struct hkContainerHeapAllocator {};

}

using namespace hkGeometryProcessing;

// src: PC_PDB_2019 0x141824310
template <>
PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::~PoolAllocator()
{
    while (m_firstPool)
    {
        Pool* pool = m_firstPool;
        if (pool->m_prev)
            pool->m_prev->m_next = pool->m_next;
        else
            m_firstPool = pool->m_next;
        if (pool->m_next)
            pool->m_next->m_prev = pool->m_prev;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(pool, sizeof(Pool));
    }
}
}   // namespace f4m_141824310

// @f4 0x141824370
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>::~PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>   hkgeometryprocessing.inl:101
namespace f4m_141824380 {
// src: PC_PDB_2019 0x141824380
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xa08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD2_141824380
{
public:
	PoolBlock* m_pFreeList;

	~PoolD2_141824380();
};

PoolD2_141824380::~PoolD2_141824380()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace f4m_141824380

// @f4 0x1418243e0
// hkArray<hkgpConvexHullImpl::Triangle *,hkContainerHeapAllocator>::~hkArray<hkgpConvexHullImpl::Triangle *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418243f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418243f0)

struct hkMemoryAllocator_1418243f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418243f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418243f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418243f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418243f0<Elem_1418243f0>;
}   // namespace f4m_1418243f0

// @f4 0x141824440
// hkArray<hkgpConvexHullImpl::Vertex *,hkContainerHeapAllocator>::~hkArray<hkgpConvexHullImpl::Vertex *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141824450 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824450)

struct hkMemoryAllocator_141824450 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141824450 {
    uint64_t f;
};

template <typename T>
struct hkArray_141824450 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824450*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824450<Elem_141824450>;
}   // namespace f4m_141824450

// @f4 0x1418244a0
// hkArray<hkgpConvexHullImpl::Edge,hkContainerHeapAllocator>::~hkArray<hkgpConvexHullImpl::Edge,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418244b0 {
// src: PC_PDB_2019 0x1418244b0

struct hkContainerHeapAllocator
{
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqSize);
    virtual void bufFree(void* buf, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkgpConvexHullImpl
{
public:
    struct Edge
    {
        int m_vertexA;
        int m_vertexB;
        int m_triangleA;
        int m_triangleB;
    };
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(this->m_data, (capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000u;
}

template class hkArray<hkgpConvexHullImpl::Edge, hkContainerHeapAllocator>;
}   // namespace f4m_1418244b0

// @f4 0x141824500
// hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>::~hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141824510 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824510)

struct hkMemoryAllocator_141824510 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141824510 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141824510 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824510*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824510<Elem_141824510>;
}   // namespace f4m_141824510

// @f4 0x141824560
// hkArray<`anonymous namespace'::EdgeData,hkContainerTempAllocator>::~hkArray<`anonymous namespace'::EdgeData,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141824570 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824570)

struct hkMemoryAllocator_141824570 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141824570 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141824570 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824570*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824570<Elem_141824570>;
}   // namespace f4m_141824570

// @f4 0x1418245c0
// hkArray<hkgpConvexHullImpl::SortedEdge,hkContainerHeapAllocator>::~hkArray<hkgpConvexHullImpl::SortedEdge,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418245d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418245d0)

struct hkMemoryAllocator_1418245d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418245d0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418245d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418245d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418245d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418245d0<Elem_1418245d0>;
}   // namespace f4m_1418245d0

// @f4 0x141824620
// hkArray<hkgpConvexHullImpl::SortedTriangle,hkContainerHeapAllocator>::~hkArray<hkgpConvexHullImpl::SortedTriangle,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141824630 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824630)

struct hkMemoryAllocator_141824630 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141824630 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141824630 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824630*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824630<Elem_141824630>;
}   // namespace f4m_141824630

// @f4 0x141824680
// hkArray<hkgpConvexHullImpl::Vertex,hkContainerHeapAllocator>::~hkArray<hkgpConvexHullImpl::Vertex,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141824690 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824690)

struct hkMemoryAllocator_141824690 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141824690 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141824690 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824690*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824690<Elem_141824690>;
}   // namespace f4m_141824690

// @f4 0x1418246e0
// hkArray<`anonymous namespace'::VertexInfo,hkContainerHeapAllocator>::~hkArray<`anonymous namespace'::VertexInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418246f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418246f0)

struct hkMemoryAllocator_1418246f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418246f0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1418246f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418246f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418246f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418246f0<Elem_1418246f0>;
}   // namespace f4m_1418246f0

// @f4 0x141824740
// hkArray<hkArray<int,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<int,hkContainerHeapAllocator>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141824750 {
// src: PC_PDB_2019 0x141572400 (twin 0x141824750)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141824750 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141824750 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141824750() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824750*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141824750 {
    InnerArr_141824750* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141824750();
};

hkArray_141824750::~hkArray_141824750() {
    InnerArr_141824750* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141824750();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141824750*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141824750)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141824750

// @f4 0x141824800
// hkArray<hkArray<hkVector4f,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkVector4f,hkContainerHeapAllocator>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141824810 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141824810 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141824810 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141824810 {
    ItemList_141824810* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141824810* Allocator_141824810()
{
    return reinterpret_cast<MemoryAllocator_141824810*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor(ListArray_141824810* array)
{
    ItemList_141824810* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141824810& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141824810()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141824810()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141824810

// @f4 0x1418248c0
// hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator>::~hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418248d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418248d0)

struct hkMemoryAllocator_1418248d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418248d0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1418248d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418248d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418248d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418248d0<Elem_1418248d0>;
}   // namespace f4m_1418248d0

// @f4 0x141824920
// hkArray<hkSphere,hkContainerTempAllocator>::~hkArray<hkSphere,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141824930 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824930)

struct hkMemoryAllocator_141824930 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141824930 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141824930 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141824930*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141824930<Elem_141824930>;
}   // namespace f4m_141824930

// @f4 0x141824a50
// hkInplaceArray<unsigned short,32,hkContainerHeapAllocator>::~hkInplaceArray<unsigned short,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141824a60 {
// src: PC_PDB_2019 0x141824a60
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed_141824a60;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141824a60
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141824a60
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed_141824a60, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141824a60

// @f4 0x141824ab0
// hkLocalArray<`anonymous namespace'::VertexInfo>::~hkLocalArray<`anonymous namespace'::VertexInfo>   hklocalarray.h:54
namespace f4m_141824ac0 {
// src: placeholder name for hkLocalArray destructor hkLocalArray_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141824ac0 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141824ac0();
};
hkLocalArrayStub_141824ac0::~hkLocalArrayStub_141824ac0()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141824ac0

// @f4 0x141824b70
// hkLocalBuffer<hkMxVector<4> >::~hkLocalBuffer<hkMxVector<4> >   hklocalbuffer.h:76
namespace f4m_141824b80 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

template <int M>
class hkMxVector {
    __m128 m_vec[M];
};

// src: PC_PDB_2019 0x141824b80
template <>
hkLocalBuffer<hkMxVector<4>>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMxVector<4>)) + 127) & ~127;
    hkMxVector<4>* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_141824b80

// @f4 0x141824be0
// hkPointerMap<hkgpConvexHullImpl::Triangle *,int,hkContainerHeapAllocator>::~hkPointerMap<hkgpConvexHullImpl::Triangle *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141824bf0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141824bf0

// @f4 0x141824c10
// hkPointerMap<hkgpConvexHullImpl::Vertex *,int,hkContainerHeapAllocator>::~hkPointerMap<hkgpConvexHullImpl::Vertex *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141824c20 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141824c20

// @f4 0x141824c40
// hkPointerMap<hkgpConvexHullImpl::Vertex *,hkgpConvexHullImpl::Vertex *,hkContainerHeapAllocator>::~hkPointerMap<hkgpConvexHullImpl::Vertex *,hkgpConvexHullImpl::Vertex *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141824c50 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_3(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141824c50

// @f4 0x141824c70
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkContainerHeapAllocator>::~hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpC   hkgpabstractmesh.inl:118
namespace f4m_141824c80 {
extern void* DAT_142dcb170;
extern void* DAT_142c4a7c0;

struct MeshPartA_141824c80
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
};

struct MeshPartB_141824c80
{
    uint64_t unk00;      
};

struct MeshObject_141824c80
{
    void** vtable;                   
    uint64_t unk08;                  
    MeshPartA_141824c80 partA;       
    MeshPartB_141824c80 partB;       
};

void hkgpAbstractMeshDefinitions_List_reset(MeshPartB_141824c80* part);
void hkGeometryProcessing_PoolAllocator_dtor(MeshPartB_141824c80* part);
void hkgpAbstractMeshDefinitions_List_reset_2(MeshPartA_141824c80* part);
void hkGeometryProcessing_PoolAllocator_dtor_2(MeshPartA_141824c80* part);

void hkgpAbstractMesh_dtor(MeshObject_141824c80* self)
{
    self->vtable = &DAT_142dcb170;
    hkgpAbstractMeshDefinitions_List_reset(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_2(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_2(&self->partA);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141824c80

// @f4 0x141824cd0
// hkgpConvexHullImpl::~hkgpConvexHullImpl   hkgpconvexhullinternals.h:241
namespace f4m_141824ce0 {
// src: PC_PDB_2019 0x141824ce0

// The hull keeps its state in a small mesh of lists, three growable arrays and a
// cached build configuration; the destructor clears the hull and releases the arrays.

extern "C" void hkgpConvexHullImpl_reset(void* self, bool clear);   // hkgpConvexHullImpl::reset
extern "C" void hkgpAbstractMeshDefinitions_List_reset(void* list);               // List<Triangle>::reset
extern "C" void hkgpAbstractMeshDefinitions_List_reset_2(void* list);               // List<Vertex>::reset
extern "C" void hkGeometryProcessing_PoolAllocator_dtor(void* allocator);          // ~PoolAllocator<Triangle>
extern "C" void hkGeometryProcessing_PoolAllocator_dtor_2(void* allocator);          // ~PoolAllocator<Vertex>

extern "C" unsigned char DAT_142dcb170[];   // hkgpAbstractMesh vftable
extern "C" unsigned char DAT_142c4a7c0[];   // hkBaseObject vftable

// The Havok heap allocator interface; the block release entry is vtable slot 4.
class hkMemoryAllocator
{
public:
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void blockFree(void* memory, int numBytes);
};

// The heap allocator the hull arrays release their storage to.
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

// A growable Havok array: the top bit of the capacity word marks storage the array
// does not own and must not release.
template <typename T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() throw()
    {
        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& alloc = *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
            alloc.blockFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkVector4f
{
    float m_quad[4];
};

// Three transposed points held as three 16-byte vectors.
struct hkFourTransposedPointsf
{
    hkVector4f m_planes[3];
};

// A pool-backed list of the mesh: the pool allocator object sits at its start.
struct hkgpMeshList
{
    void* m_pool00;
    void* m_pool08;
    void* m_pool10;
};

// One vertex of the mesh.
struct hkgpMeshVertex
{
    unsigned char m_bytes[64];
};

// The working mesh of the hull: a referenced object of vertices and triangles.
struct hkgpConvexHullMesh
{
    void* m_vfptr;                          // 0x00
    unsigned int m_referenceCount;          // 0x08
    unsigned short m_memSize;               // 0x0c
    unsigned short m_memFlags;              // 0x0e
    hkgpMeshList m_vertices;                // 0x10
    hkgpMeshList m_triangles;               // 0x28

    ~hkgpConvexHullMesh() throw()
    {
        m_vfptr = DAT_142dcb170;

        hkgpAbstractMeshDefinitions_List_reset(&m_triangles);
        hkGeometryProcessing_PoolAllocator_dtor(&m_triangles);
        hkgpAbstractMeshDefinitions_List_reset_2(&m_vertices);
        hkGeometryProcessing_PoolAllocator_dtor_2(&m_vertices);

        m_vfptr = DAT_142c4a7c0;
    }
};

// Cached settings the hull was built with.
struct hkgpConvexHullBuildConfig
{
    unsigned char m_bytes[16];
};

class hkgpConvexHullImpl
{
public:
    ~hkgpConvexHullImpl();

    hkgpConvexHullBuildConfig m_config;             // 0x00
    void* m_hull;                                   // 0x10
    hkgpConvexHullMesh m_mesh;                      // 0x18
    hkArray<hkgpMeshVertex> m_pendings;             // 0x58
    hkArray<hkVector4f> m_planes;                   // 0x68
    hkArray<hkFourTransposedPointsf> m_supportCache; // 0x78
};

// src: PC_PDB_2019 0x141824ce0
hkgpConvexHullImpl::~hkgpConvexHullImpl()
{
    hkgpConvexHullImpl_reset(this, false);
}
}   // namespace f4m_141824ce0

// @f4 0x141824e20
// hkgpConvexHull::operator new   hkgpconvexhull.h:154
namespace f4m_141824e30 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkgpConvexHull_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141824e30

// @f4 0x141824e50
// hkgpConvexHullImpl::operator new   hkgpconvexhullinternals.h:36
namespace f4m_141824e60 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpConvexHullImpl_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x1f0));
  return;
}
}   // namespace f4m_141824e60

// @f4 0x141824e80
// hkArrayBase<hkVector4f>::operator delete   hkarray.h:74
namespace f4m_141824e90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141824e90

// @f4 0x141824ec0
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkContainerHeapAllocator>::operator delete   hkgpabstractmesh.h:147
namespace f4m_141824ed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkgpAbstractMesh_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141824ed0

// @f4 0x141824f10
// hkgpConvexHull::operator delete   hkgpconvexhull.h:154
namespace f4m_141824f20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkgpConvexHull_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141824f20

// @f4 0x141824f60
// hkgpConvexHullImpl::operator delete   hkgpconvexhullinternals.h:36
namespace f4m_141824f70 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Dispatcher_141824f70
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t value);
};

struct ThreadState_141824f70
{
    uint8_t unk00[0x58];
    Dispatcher_141824f70* unk58;
};

void hkgpConvexHullImpl_op_delete(void* object)
{
    if (object == 0)
        return;

    ThreadState_141824f70* state = (ThreadState_141824f70*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    state->unk58->unk10(object, 0x1f0);
}
}   // namespace f4m_141824f70

// @f4 0x141825190
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkContainerHeapAllocator>::EdgeIterator::operator++   hkgpabstractmesh.h:196
namespace f4m_1418251a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkgpAbstractMesh_EdgeIterator_next(Object*);

Object* hkgpAbstractMesh_EdgeIterator_op_increment(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkgpAbstractMesh_EdgeIterator_next(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1418251a0

// @f4 0x141825230
// hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform>::operator()   hkgpconvexhullinternals.h:141
namespace f4m_141825240 {
class hkFourTransposedPointsf;

class hkGeometryProcessing {
public:
    static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b,
                                                          const hkVector4f& c, const hkVector4f& d) {
        hkMatrix3f m;
        m.getColumn<0>().setSub(b, a);
        m.getColumn<1>().setSub(c, a);
        m.getColumn<2>().setSub(d, a);
        return m.getDeterminant();
    }
};

namespace hkgpTopology {
template<class Derived, class Vertex, class Triangle, class VertexRef> struct Edge {
    Triangle* m_triangle;
    unsigned m_index;
    int index() const { return static_cast<int>(m_index); }
    VertexRef start() const { return m_triangle->m_vertices[index()]; }
    VertexRef end() const { return m_triangle->m_vertices[(hkLong(9) >> (2 * index())) & 3]; }
    VertexRef apex() const { return m_triangle->m_vertices[(hkLong(18) >> (2 * index())) & 3]; }
    Derived across() const {
        hkUlong link = m_triangle->m_links[index()];
        Derived other;
        other.m_index = static_cast<unsigned>(link) & 3;
        other.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        return other;
    }
};
}

class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> {};
  struct PositionAsTransform {};
  template <class Transform> struct FanVolume;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  __forceinline hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>(reinterpret_cast<const unsigned*>(v.m_x));
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};


template<class Transform>
struct hkgpConvexHullImpl::FanVolume {
  hkgpConvexHullImpl* m_hull;
  float m_volume;

  bool operator()(Edge edge);
};

// src: PC_PDB_2019 0x141825240
template<> bool hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform>::operator()(Edge edge) {
    const hkVector4f origin = m_hull->worldPosition(*edge.end());
    const hkVector4f start = m_hull->worldPosition(*edge.start());
    const hkVector4f apex = m_hull->worldPosition(*edge.apex());
    const hkVector4f oppositeApex = m_hull->worldPosition(*edge.across().apex());
    const hkSimdFloat32 volume = hkGeometryProcessing::tetrahedronVolume6(origin, start, apex, oppositeApex);
    m_volume += volume.getReal();
    return true;
}
}   // namespace f4m_141825240

// @f4 0x1418254a0
// hkArray<hkVector4f,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_1418254b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_1418254b0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_1418254b0

// @f4 0x141825520
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_141825530 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dcb170[];
void hkGeometryProcessing_PoolAllocator_dtor(void*);
void hkGeometryProcessing_PoolAllocator_dtor_2(void*);
void hkgpAbstractMeshDefinitions_List_reset(void*, int);
void hkgpAbstractMeshDefinitions_List_reset_2(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkgpAbstractMesh_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dcb170;
    hkgpAbstractMeshDefinitions_List_reset(&apArg1->m28, apArg2);
    hkGeometryProcessing_PoolAllocator_dtor(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_2(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_2(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value5 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value5 = apArg1->ma;
        }
        Object2* result5 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->vf2(apArg1, value5);
    }
    return apArg1;
}
}   // namespace f4m_141825530

// @f4 0x1418255c0
// hkgpConvexHull::`scalar deleting destructor'
namespace f4m_1418255d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// Thread-local slot that holds the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    // Upper half: allocation size (0xffff = use the static size); lower half: reference count.
    uint32_t m_memSizeAndRefCount;  // 08

    int GetAllocatedSize(int staticSize) const {
        uint16_t memSize = static_cast<uint16_t>(m_memSizeAndRefCount >> 16);
        return memSize == 0xffff ? staticSize : memSize;
    }
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject {
public:
    class IUserObject;

    virtual ~hkgpConvexHull();
    void* hkgpConvexHull_scalar_deleting_destructor(unsigned int flags);

    hkgpConvexHullImpl* m_data;   // 10
    void* m_userData;             // 18
    IUserObject* m_userObject;    // 20
};

// hkgpConvexHull::`scalar deleting destructor' (src: PC_PDB_2019 0x1418255d0)
void* hkgpConvexHull::hkgpConvexHull_scalar_deleting_destructor(unsigned int flags)
{
    this->hkgpConvexHull::~hkgpConvexHull();
    if (flags & 1) {
        int size = GetAllocatedSize(sizeof(hkgpConvexHull));
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_1418255d0

// @f4 0x141825620
// hkgpConvexHullImpl::`scalar deleting destructor'
namespace f4m_141825630 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkgpConvexHullImpl_dtor(void* object, uint32_t flag);

struct VirtualTarget_141825630
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData_141825630
{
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
    VirtualTarget_141825630* target;       
};

void* hkgpConvexHullImpl_scalar_deleting_destructor(void* object, uint32_t flag)
{
    hkgpConvexHullImpl_dtor(object, flag);
    if ((flag & 1) != 0 && object != 0)
    {
        TlsData_141825630* tls = (TlsData_141825630*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->target->unk10(object, 0x1f0);
    }
    return object;
}
}   // namespace f4m_141825630

// @f4 0x1418256a0
// hkArrayBase<int>::_append   hkarray.inl:406
namespace f4m_1418256b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(alloc, this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1418256b0
template <>
void hkArrayBase<int>::_append(hkMemoryAllocator& alloc, const int* a, int numtoinsert) {
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
        _reserve(alloc, newsize);
    copy(m_data + m_size, a, numtoinsert);
    m_size = newsize;
}
}   // namespace f4m_1418256b0

// @f4 0x141825740
// hkArrayBase<hkgpConvexHullImpl::Triangle *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825750 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141825750

// @f4 0x1418257a0
// hkArrayBase<hkgpConvexHullImpl::Vertex *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418257b0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418257b0

// @f4 0x141825800
// hkArrayBase<hkgpConvexHullImpl::Edge>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825810 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825810)

struct hkMemoryAllocator_141825810 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825810 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141825810 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825810& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825810<Elem_141825810>;
}   // namespace f4m_141825810

// @f4 0x141825860
// hkArrayBase<`anonymous namespace'::EdgeCollapseData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825870 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825870)

struct hkMemoryAllocator_141825870 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825870 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141825870 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825870& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825870<Elem_141825870>;
}   // namespace f4m_141825870

// @f4 0x1418258c0
// hkArrayBase<`anonymous namespace'::EdgeData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418258d0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1418258d0)

struct hkMemoryAllocator_1418258d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1418258d0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_1418258d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1418258d0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1418258d0<Elem_1418258d0>;
}   // namespace f4m_1418258d0

// @f4 0x141825920
// hkArrayBase<hkgpConvexHullImpl::SortedEdge>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825930 {
// src: PC_PDB_2019 0x141825930

struct hkMemoryAllocator_141825930 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141825930 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141825930(hkArrayBase_141825930* self, hkMemoryAllocator_141825930* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141825930

// @f4 0x141825970
// hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825980 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825980)

struct hkMemoryAllocator_141825980 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825980 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141825980 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825980& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825980<Elem_141825980>;
}   // namespace f4m_141825980

// @f4 0x1418259d0
// hkArrayBase<hkgpConvexHullImpl::Vertex>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418259e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkgpConvexHullImpl {
    struct Vertex {
        uint8_t pad[0x40];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418259e0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        int cap = m_capacityAndFlags & CAPACITY_MASK;
        alloc.bufFree(m_data, cap * static_cast<int>(sizeof(T)));
    }
    m_data = nullptr;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkgpConvexHullImpl::Vertex>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1418259e0

// @f4 0x141825a30
// hkArrayBase<`anonymous namespace'::VertexInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825a40 {
// src: PC_PDB_2019 0x141825a40

struct hkMemoryAllocator_141825a40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141825a40 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141825a40(hkArrayBase_141825a40* self, hkMemoryAllocator_141825a40* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141825a40

// @f4 0x141825a80
// hkArrayBase<hkArray<int,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825a90 {
// src: PC_PDB_2019 0x141571400 (twin 0x141825a90)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141825a90 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825a90 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_141825a90() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141825a90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141825a90 {
    Elem_141825a90* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator_141825a90& alloc) {
        Elem_141825a90* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141825a90();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141825a90)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141825a90(hkArrayBase_141825a90* a, hkMemoryAllocator_141825a90& alloc) {
    a->hkArrayBase_clearAndDeallocate_3(alloc);
}
}   // namespace f4m_141825a90

// @f4 0x141825b50
// hkArrayBase<hkArray<hkVector4f,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825b60 {
class Allocator_141825b60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141825b60 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_141825b60 {
    Item_141825b60* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141825b60 {
    ItemList_141825b60* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator_141825b60* GlobalAllocator_141825b60()
{
    return reinterpret_cast<Allocator_141825b60*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_4(ListArray_141825b60* array, Allocator_141825b60* allocator)
{
    ItemList_141825b60* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141825b60& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141825b60()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141825b60

// @f4 0x141825c20
// hkArrayBase<hkFourTransposedPointsf>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825c30 {
// src: PC_PDB_2019 0x141825c30

struct hkMemoryAllocator_141825c30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141825c30 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141825c30(hkArrayBase_141825c30* self, hkMemoryAllocator_141825c30* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141825c30

// @f4 0x141825c70
// hkArrayBase<hkSphere>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141825c80 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825c80)

struct hkMemoryAllocator_141825c80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825c80 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141825c80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825c80& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825c80<Elem_141825c80>;
}   // namespace f4m_141825c80

// @f4 0x141825cd0
// hkArrayBase<`anonymous namespace'::EdgeData>::_expandOne   hkarray.inl:361
namespace f4m_141825ce0 {
struct Object_141825ce0
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_141825ce0
{
    Object_141825ce0* data;
    int32_t size;
    uint32_t flags;
};

extern __m128 DAT_143828670;
void hkArrayUtil_reserveMore(void*,void*,int);

Object_141825ce0* hkArrayBase_expandOne(EntryArray_141825ce0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (void*)array, 0x20);

    Object_141825ce0* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = DAT_143828670;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141825ce0

// @f4 0x141825d40
// hkArrayBase<hkgpConvexHullImpl::SortedEdge>::_expandOne   hkarray.inl:361
namespace f4m_141825d50 {
// src: PC_PDB_2019 0x141825d50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkgpConvexHullImpl
{
	struct SortedEdge
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141825d50
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkgpConvexHullImpl::SortedEdge>;
}   // namespace f4m_141825d50

// @f4 0x141825d90
// hkArrayBase<hkSphere>::_expandOne   hkarray.inl:361
namespace f4m_141825da0 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& hkArrayBase_expandOne_2(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_141825da0

// @f4 0x141825de0
// hkArrayBase<hkVector4f>::_optimizeCapacity   hkarray.inl:192
namespace f4m_141825df0 {
struct ArrayHeader_141825df0
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void hkArrayUtil_reduce(void* allocator, ArrayHeader_141825df0* array, uint32_t newCapacity, uint32_t itemSize, int32_t shift);

void hkArrayBase_optimizeCapacity(ArrayHeader_141825df0* array, void* allocator, uint32_t count, int32_t shift)
{
    uint32_t newCapacity;

    if (shift != 0)
    {
        newCapacity = count + array->size;
    }
    else
    {
        uint32_t v = (count - 1) + array->size;
        v |= v >> 0x10;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(array->capacityBits & 0x3fffffff))
    {
        uint32_t local = newCapacity;
        hkArrayUtil_reduce(allocator, array, 0x10, 0, (int32_t)local);
    }
}
}   // namespace f4m_141825df0

// @f4 0x141825e50
// hkArrayBase<hkgpConvexHullImpl::Vertex *>::_pushBack   hkarray.inl:274
namespace f4m_141825e60 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpConvexHullImpl { struct Vertex; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141825e60
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHullImpl::Vertex*>::_pushBack(hkMemoryAllocator& alloc, hkgpConvexHullImpl::Vertex* const& t);
}   // namespace f4m_141825e60

// @f4 0x141825ea0
// hkArrayBase<hkgpConvexHull *>::_pushBack   hkarray.inl:274
namespace f4m_141825eb0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkgpConvexHull;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141825eb0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHull*>::_pushBack(hkMemoryAllocator& alloc, hkgpConvexHull* const& t);
}   // namespace f4m_141825eb0

// @f4 0x141825ef0
// hkArrayBase<hkgpConvexHullImpl::Edge>::_pushBack   hkarray.inl:274
namespace f4m_141825f00 {
struct TwoQwordEntry_141825f00
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_141825f00
{
    TwoQwordEntry_141825f00* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_pushBack(TwoQwordEntryArray_141825f00* array, void* lock, const TwoQwordEntry_141825f00* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    TwoQwordEntry_141825f00* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141825f00

// @f4 0x141825f50
// hkArrayBase<hkgpConvexHullImpl::Triangle *>::_reserve   hkarray.inl:76
namespace f4m_141825f60 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141825f60
{
    uint32_t value;
};

struct HashTable_141825f60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141825f60* hkArrayBase_reserve(HashTable_141825f60* table, HashSlot_141825f60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141825f60

// @f4 0x141825fa0
// hkArrayBase<hkgpConvexHullImpl::Vertex *>::_reserve   hkarray.inl:76
namespace f4m_141825fb0 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141825fb0
{
    uint32_t value;
};

struct HashTable_141825fb0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141825fb0* hkArrayBase_reserve_2(HashTable_141825fb0* table, HashSlot_141825fb0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141825fb0

// @f4 0x141825ff0
// hkArrayBase<`anonymous namespace'::EdgeData>::_reserve   hkarray.inl:76
namespace f4m_141826000 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141826000
{
    uint32_t value;
};

struct HashTable_141826000
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141826000* hkArrayBase_reserve_3(HashTable_141826000* table, HashSlot_141826000* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141826000

// @f4 0x141826040
// hkArrayBase<hkgpConvexHullImpl::Vertex>::_reserve   hkarray.inl:76
namespace f4m_141826050 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141826050 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141826050
template <>
hkResult hkArrayBase<Elem_141826050>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141826050)));
    }
    return hkResult(0);
}
}   // namespace f4m_141826050

// @f4 0x141826090
// hkArrayBase<`anonymous namespace'::VertexInfo>::_reserve   hkarray.inl:76
namespace f4m_1418260a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418260a0 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418260a0
template <>
hkResult hkArrayBase<Elem_1418260a0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418260a0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418260a0

// @f4 0x1418260e0
// hkArrayBase<hkArray<int,hkContainerHeapAllocator> >::_reserve   hkarray.inl:76
namespace f4m_1418260f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418260f0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418260f0
template <>
hkResult hkArrayBase<Elem_1418260f0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418260f0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418260f0

// @f4 0x141826130
// hkArrayBase<hkSphere>::_reserve   hkarray.inl:76
namespace f4m_141826140 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkSphere { public: __m128 m_pos; };

// src: PC_PDB_2019 0x141826140
template <>
hkResult hkArrayBase<hkSphere>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSphere));
    }
    return hkResult(0);
}
}   // namespace f4m_141826140

// @f4 0x141826180
// hkArrayBase<hkgpConvexHullImpl::SortedEdge>::_reserveExactly   hkarray.inl:65
namespace f4m_141826190 {
struct HashSlot_141826190
{
    uint32_t value;
};

struct HashTable_141826190
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141826190* slot, void* key, HashTable_141826190* table, int capacity, int mode);

HashSlot_141826190* hkArrayBase_reserveExactly(HashTable_141826190* table, HashSlot_141826190* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141826190

// @f4 0x1418261d0
// hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::_reserveExactly   hkarray.inl:65
namespace f4m_1418261e0 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_1418261e0
{
    uint32_t value;
};

struct HashTable_1418261e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_1418261e0* hkArrayBase_reserveExactly_2(HashTable_1418261e0* table, HashSlot_1418261e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        hkArrayUtil_reserve((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_1418261e0

// @f4 0x1418262e0
// hkArrayBase<`anonymous namespace'::VertexInfo>::_setSize   hkarray.inl:310
namespace f4m_1418262f0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkResult
{
    int m_value;
};

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

extern __m128 DAT_143828470;

namespace
{
    struct VertexInfo
    {
        int index;
        int pad04;
        int pad08;
        int pad0c;
        __m128 value;
        unsigned __int64 pad20;
        unsigned __int64 pad28;
    };
}

class hkArrayBaseVertexInfo
{
public:
    void _setSize(hkMemoryAllocator& alloc, int n);

    VertexInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418262f0
void hkArrayBaseVertexInfo::_setSize(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, this, n < doubled ? doubled : n, 0x30);
    }

    int count = n - m_size;
    VertexInfo* dst = m_data + m_size;
    __int64 remaining = count;
    if (count > 0)
    {
        do
        {
            if (dst)
            {
                dst->index = 0;
                dst->value = DAT_143828470;
            }
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = n;
}
}   // namespace f4m_1418262f0

// @f4 0x141826370
// hkArrayBase<hkArray<int,hkContainerHeapAllocator> >::_setSize   hkarray.inl:310
namespace f4m_141826380 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141826380)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141826380 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_141826380 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_141826380() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_141826380() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141826380*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_141826380 {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult_141826380* out, hkMemoryAllocator_141826380& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_141826380 {
    CellData_141826380* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize(hkMemoryAllocator_141826380& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_141826380 res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_141826380));
        }
        int numDestruct = m_size - n;
        CellData_141826380* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_141826380();
        }
        int numConstruct = n - m_size;
        CellData_141826380* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_141826380();
        }
        m_size = n;
    }
};

void call_141826380(hkArrayBase_141826380* a, hkMemoryAllocator_141826380& alloc, int n) {
    a->hkArrayBase_setSize(alloc, n);
}
}   // namespace f4m_141826380

// @f4 0x1418264e0
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImp   hkgpabstractmesh.inl:34
namespace f4m_1418264f0 {
// src: PC_PDB_2019 0x1418264f0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1000) == (uint64_t)0)) {
            r1 = hkGeometryProcessing_PoolAllocator_allocateNewPool(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = hkGeometryProcessing_PoolAllocator_allocateNewPool(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0x1000);
        *(uint64_t*)(v1 + 0x1000) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x70) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0x1018) = (*(uint32_t*)(v1 + 0x1018) + 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10) = *(uint64_t*)(a1 + 0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x18) = *(uint64_t*)(a1 + 0x18);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = *(uint64_t*)(a1 + 0x20);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x28) = *(uint64_t*)(a1 + 0x28);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = *(uint64_t*)(a1 + 0x30);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x38) = *(uint64_t*)(a1 + 0x38);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40) = *(uint64_t*)(a1 + 0x40);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x48) = *(uint64_t*)(a1 + 0x48);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x50) = *(uint64_t*)(a1 + 0x50);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = *(uint64_t*)(a1 + 0x58);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x60) = *(uint32_t*)(a1 + 0x60);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x64) = *(uint32_t*)(a1 + 0x64);
        ((uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8))[0] = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace f4m_1418264f0

// @f4 0x1418265d0
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl:   hkgpabstractmesh.inl:34
namespace f4m_1418265e0 {
// src: PC_PDB_2019 0x1418265e0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_2(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_2(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xa00) == (uint64_t)0)) {
            r1 = hkGeometryProcessing_PoolAllocator_allocateNewPool_2(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_2(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0xa00);
        *(uint64_t*)(v1 + 0xa00) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0xa18) = (*(uint32_t*)(v1 + 0xa18) + 1);
        _mm_storeu_ps((float*)((uint8_t*)(uint8_t*)t3 + 0x10), *(__m128*)(a1 + 0x10));
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = *(uint32_t*)(a1 + 0x20);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x24) = *(uint32_t*)(a1 + 0x24);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x28) = *(uint32_t*)(a1 + 0x28);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x2c) = *(uint32_t*)(a1 + 0x2c);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = *(uint32_t*)(a1 + 0x30);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x34) = *(uint32_t*)(a1 + 0x34);
        ((uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8))[0] = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace f4m_1418265e0

// @f4 0x141826680
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:179
namespace f4m_141826690 {
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(const Triangle& value)
// src: PC_PDB_2019 0x141826690 (Havok/Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.cpp)
// Takes a free item from the first pool (or a new pool) and copy-constructs the value into it.

struct hkContainerHeapAllocator;

namespace hkgpConvexHull
{
    struct Triangle;
}

namespace hkgpAbstractMeshDefinitions
{
    // src: Havok (intrusive list links of mesh elements; copies keep their own links)
    template <typename T>
    struct Links
    {
        Links() {}
        Links(const Links&) {}

        T* m_next;      // 00
        T* m_prev;      // 08
    };

    // src: PC_PDB_2019 (base of hkgpConvexHullImpl::Triangle)
    template <typename T, typename BASE, typename VERTEX>
    struct Triangle : public Links<T>
    {
        VERTEX m_vertices[3];       // 10
        unsigned __int64 m_links[3];// 28
    };
}

namespace hkgpConvexHullImpl
{
    struct Vertex;

    // src: PC_PDB_2019 (32 bytes, exact integer plane)
    struct Plane
    {
        __int64 m_n[3];
        __int64 m_d;
    };

    // src: PC_PDB_2019
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;      // 40
        int m_pid;          // 60
        int m_index;        // 64
    };
}

namespace hkGeometryProcessing
{
    // src: PC_PDB_2019
    template <typename T, int N, typename ALLOCATOR>
    struct PoolAllocator
    {
        struct Pool;

        struct Item : public T
        {
            __declspec(align(16)) Pool* m_pool;     // 70
        };

        struct Pool
        {
            Item m_items[N];        // 0000
            Item* m_free;           // 1000
            Pool* m_prev;           // 1008
            Pool* m_next;           // 1010
            int m_used;             // 1018
        };

        T* allocate(const T& value);

    private:
        Pool* allocateNewPool();

    public:
        Pool* m_firstPool;
    };

    template <typename T, int N, typename ALLOCATOR>
    T* PoolAllocator<T, N, ALLOCATOR>::allocate(const T& value)
    {
        Pool* pool = m_firstPool;
        if (!pool || !pool->m_free)
            pool = allocateNewPool();
        if (pool)
        {
            Item* item = pool->m_free;
            pool->m_free = static_cast<Item*>(item->m_next);
            item->m_pool = pool;
            pool->m_used++;
            return new (static_cast<T*>(item)) T(value);
        }
        return 0;
    }

    template hkgpConvexHullImpl::Triangle* PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(
        const hkgpConvexHullImpl::Triangle& value);
}
}   // namespace f4m_141826690

// @f4 0x141826730
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>::allocate   hkgeometryprocessing.h:179
namespace f4m_141826740 {
struct Pool_141826810;

struct Node_141826740;

struct Source_141826740 {
    __m128 unk00;                       
    __m128 unk10;                       
    uint32_t unk20;                     
    uint32_t unk24;                     
    uint32_t unk28;                     
    uint32_t unk2c;                     
    uint32_t unk30;                     
    uint32_t unk34;                     
};

struct Node_141826740 {
    Node_141826740* next;               
    uint64_t unk08;                     
    __m128 unk10;                       
    uint32_t unk20;                     
    uint32_t unk24;                     
    uint32_t unk28;                     
    uint32_t unk2c;                     
    uint32_t unk30;                     
    uint32_t unk34;                     
    uint64_t unk38;                     
    void* arena;                        
};

struct Arena_141826740 {
    uint8_t unk000[0xa00];              
    Node_141826740* freeList;           
    uint8_t unka08[0x10];               
    uint32_t count;                     
};

struct Context_141826740 {
    Arena_141826740* arena;             
};
Pool_141826810* hkGeometryProcessing_PoolAllocator_allocateNewPool_2(Pool_141826810**);

Node_141826740* hkGeometryProcessing_PoolAllocator_allocate(Context_141826740* context, Source_141826740* source)
{
    Arena_141826740* arena = context->arena;
    if (arena == 0 || arena->freeList == 0)
        arena = reinterpret_cast<Arena_141826740*>(hkGeometryProcessing_PoolAllocator_allocateNewPool_2(reinterpret_cast<Pool_141826810**>(context)));
    if (arena != 0) {
        Node_141826740* node = arena->freeList;
        arena->freeList = node->next;
        node->arena = arena;
        ++arena->count;

        _mm_storeu_ps((float*)&node->unk10, source->unk10);
        node->unk20 = source->unk20;
        node->unk24 = source->unk24;
        node->unk28 = source->unk28;
        node->unk2c = source->unk2c;
        node->unk30 = source->unk30;
        node->unk34 = source->unk34;
        return node;
    }
    return 0;
}
}   // namespace f4m_141826740

// @f4 0x1418267b0
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>::allocateItem   hkgeometryprocessing.inl:108
namespace f4m_1418267c0 {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool();

Link* hkGeometryProcessing_PoolAllocator_allocateItem(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace f4m_1418267c0

// @f4 0x141826800
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>::allocateItem   hkgeometryprocessing.inl:108
namespace f4m_141826810 {
struct Pool_141826810;

struct Node_141826810
{
    Node_141826810* next;            
    uint8_t unk08[0x38];             
    Pool_141826810* owner;           
};

struct Pool_141826810
{
    uint8_t unk00[0xa00];            
    Node_141826810* freeList;        
    uint8_t unkA08[0x10];            
    uint32_t count;                  
};

Pool_141826810* hkGeometryProcessing_PoolAllocator_allocateNewPool_2(Pool_141826810** handle);

Node_141826810* hkGeometryProcessing_PoolAllocator_allocateItem_2(Pool_141826810** handle)
{
    Pool_141826810* pool = *handle;
    if (!pool || !pool->freeList)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_2(handle);
    if (pool)
    {
        Node_141826810* node = pool->freeList;
        pool->freeList = node->next;
        node->owner = pool;
        ++pool->count;
        return node;
    }
    return 0;
}
}   // namespace f4m_141826810

// @f4 0x141826850
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>::allocateNewPool   hkgeometryprocessing.inl:127
namespace f4m_141826860 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Triangle_141826860
{
	Triangle_141826860* m_nextFree;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
};

struct Pool_141826860
{
	Triangle_141826860 m_items[32];
	Triangle_141826860* m_free;
	Pool_141826860* m_next;
	Pool_141826860* m_prev;
	int m_used;
};

struct PoolAllocator_141826860
{
	Pool_141826860* m_pools;
	Pool_141826860* hkGeometryProcessing_PoolAllocator_allocateNewPool();
};

// src: PC_PDB_2019 0x141826860
Pool_141826860* PoolAllocator_141826860::hkGeometryProcessing_PoolAllocator_allocateNewPool()
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	Triangle_141826860* head = 0;
	Pool_141826860* pool = static_cast<Pool_141826860*>(allocator.blockAlloc(sizeof(Pool_141826860)));
	if (pool) {
		for (__int64 i = 31; i >= 0; --i) {
			Triangle_141826860* tri = &pool->m_items[i];
			tri->m_nextFree = head;
			head = tri;
		}
		pool->m_used = 0;
		pool->m_free = head;
		pool->m_next = 0;
		pool->m_prev = m_pools;
		m_pools = pool;
		if (pool->m_prev)
			pool->m_prev->m_next = pool;
	}
	return pool;
}
}   // namespace f4m_141826860

// @f4 0x1418268f0
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>::allocateNewPool   hkgeometryprocessing.inl:127
namespace f4m_141826900 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkgpConvexHullImpl {
    struct Vertex {
        char m_data[0x50];
    };
};

namespace hkGeometryProcessing {

// A pool allocator handing out items from fixed-size pools linked in a list.
template <class T, int N, class ALLOCATOR>
struct PoolAllocator {
    union Item {
        Item* m_next;
        char m_data[sizeof(T)];
    };
    struct Pool {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };

private:
    Pool* allocateNewPool();

public:
    Pool* m_firstPool;
};

// src: PC_PDB_2019 0x141826900
// Allocates a pool, threads its items into a free list and pushes it in front of the pool list.
template <class T, int N, class ALLOCATOR>
typename PoolAllocator<T, N, ALLOCATOR>::Pool* PoolAllocator<T, N, ALLOCATOR>::allocateNewPool()
{
    Item* f = 0;
    Pool* p = (Pool*)ALLOCATOR::get().blockAlloc(sizeof(Pool));
    if (p) {
        for (__int64 i = N - 1; i >= 0; --i) {
            Item* it = &p->m_items[i];
            it->m_next = f;
            f = it;
        }
        p->m_used = 0;
        p->m_free = f;
        p->m_links[0] = 0;
        p->m_links[1] = m_firstPool;
        m_firstPool = p;
        if (p->m_links[1]) p->m_links[1]->m_links[0] = p;
    }
    return p;
}

template struct PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>;

}
}   // namespace f4m_141826900

// @f4 0x141826e30
// hkgpConvexHullImpl::buildMassProperties   hkgpconvexhullinternals.h:1857
namespace f4m_141826e40 {
void hkgpConvexHullImpl_buildMassProperties(void*, void*);

void* hkgpConvexHullImpl_buildMassProperties_2(void* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_buildMassProperties(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141826e40

// @f4 0x141826e50
// `anonymous namespace'::VertexInfo::calculateDeterminant   hkgpconvexhull.cpp:1324
namespace f4m_141826e60 {
// `anonymous namespace'::VertexInfo::calculateDeterminant
// src: PC_PDB_2019 0x141826e60
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    const hkVector4f& getPlane(int index) const;
};

namespace {

struct VertexInfo
{
    int m_vertex;
    int m_planes[3];      // +0x04
    hkSimdFloat32 m_det;  // +0x10
    hkSimdFloat32 m_absDet; // +0x20
    void calculateDeterminant(const hkgpConvexHull* hull);
};

void VertexInfo::calculateDeterminant(const hkgpConvexHull* hull)
{
    const hkVector4f& a = hull->getPlane(m_planes[1]);
    const hkVector4f& b = hull->getPlane(m_planes[0]);
    __m128 diff = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9), b.m_quad),
                             _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9), a.m_quad));
    __m128 cross = _mm_shuffle_ps(diff, diff, 0xc9);
    const hkVector4f& c = hull->getPlane(m_planes[2]);
    __m128 x2 = _mm_mul_ps(cross, c.m_quad);
    __m128 xy = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0x00));
    __m128 det = _mm_add_ps(xy, _mm_shuffle_ps(x2, x2, 0xaa));
    m_det.m_real = det;
    m_absDet.m_real = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(m_det.m_real), 1), 1));
}

}
}   // namespace f4m_141826e60

// @f4 0x141826f00
// `anonymous namespace'::EdgeCollapseData::checkMatrixInversion   hkgpconvexhull.cpp:523
#pragma push_macro("g_vectorfConstants")
namespace f4m_141826f10 {
#define g_vectorfConstants g_vectorfConstants_f


class EdgeCollapseData {
public:
    static bool checkMatrixInversion(const hkMatrix4f &m, const hkMatrix4f &mInv, const hkSimdFloat32 &epsilon);
};
// src: PC_PDB_2019 0x141826f10
bool EdgeCollapseData::checkMatrixInversion(const hkMatrix4f &m, const hkMatrix4f &mInv, const hkSimdFloat32 &epsilon) {
    hkMatrix4f check1, check2, id;
    check1.setMul(m, mInv);
    check2.setMul(mInv, m);
    id.setIdentity();
    check1.sub(id);
    check2.sub(id);
    hkMxVectorf<4> first, second, maximum;
    first.moveLoad(&check1.getColumn(0));
    second.moveLoad(&check2.getColumn(0));
    first.setAbs(first);
    second.setAbs(second);
    maximum.setMax(first, second);
    hkVector4f columns;
    maximum.horizontalMax<4>(columns);
    return columns.horizontalMax<4>().isLess(epsilon);
}
}   // namespace f4m_141826f10
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141827270
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>::clear   hkgeometryprocessing.inl:185
namespace f4m_141827280 {
// Havok's memory allocator interface; the shared headers do not carry it yet.
class hkMemoryAllocator
{
public:
    virtual void vf0() = 0;
    virtual void* vf1(int size) = 0;
    virtual void deallocate(void* p, int size) = 0;   // vtable slot 2
};

// One block of the pool: the free-list links sit at the end of the block.
struct hkgpTriangleNode
{
    uint8_t m_data[0x1008];    // 0x0000
    hkgpTriangleNode* m_prev;  // 0x1008
    hkgpTriangleNode* m_next;  // 0x1010
};

// The pool a convex hull's triangles come from.
class hkgpTrianglePool
{
public:
    void clear();

    hkgpTriangleNode* m_freeList;   // 0x0000
};

// The global allocator the pools use.
extern "C" char hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141827280
void hkgpTrianglePool::clear()
{
    while (m_freeList != 0)
    {
        hkgpTriangleNode* const p = m_freeList;
        if (p->m_prev != 0)
            p->m_prev->m_next = p->m_next;
        else
            m_freeList = p->m_next;
        if (p->m_next != 0)
            p->m_next->m_prev = p->m_prev;
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->deallocate(p, 0x1020);
    }
}
}   // namespace f4m_141827280

// @f4 0x1418272e0
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>::clear   hkgeometryprocessing.inl:185
namespace f4m_1418272f0 {
// src: PC_PDB_2019 0x1418272f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xa08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD2_1418272f0
{
public:
	PoolBlock* m_pFreeList;

	~PoolD2_1418272f0();
};

PoolD2_1418272f0::~PoolD2_1418272f0()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace f4m_1418272f0

// @f4 0x1418273f0
// hkArrayBase<hkArray<int,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_141827400 {
// src: PC_PDB_2019 0x141827400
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
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_141827400
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141827400
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike_141827400>;
}   // namespace f4m_141827400

// @f4 0x141827490
// hkArrayBase<hkArray<hkVector4f,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_1418274a0 {
// src: PC_PDB_2019 0x1418274a0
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
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Edge_1418274a0
{
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1418274a0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<Edge_1418274a0, hkContainerHeapAllocator> >;
}   // namespace f4m_1418274a0

// @f4 0x141827550
// hkArray<hkgpConvexHullImpl::Triangle *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827560 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827560)

struct hkMemoryAllocator_141827560 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141827560 {
    uint64_t f;
};

template <typename T>
struct hkArray_141827560 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827560*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827560<Elem_141827560>;
}   // namespace f4m_141827560

// @f4 0x1418275b0
// hkArray<hkgpConvexHullImpl::Vertex *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418275c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

class hkgpConvexHullImpl {
public:
    struct Vertex;
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418275c0
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate() {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        Allocator::get(this).bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}

template void hkArray<hkgpConvexHullImpl::Vertex*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1418275c0

// @f4 0x141827610
// hkArray<hkgpConvexHullImpl::Edge,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827620 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827620)

struct hkMemoryAllocator_141827620 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141827620 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141827620 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827620*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827620<Elem_141827620>;
}   // namespace f4m_141827620

// @f4 0x141827670
// hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827680 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827680)

struct hkMemoryAllocator_141827680 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141827680 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141827680 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827680*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827680<Elem_141827680>;
}   // namespace f4m_141827680

// @f4 0x1418276d0
// hkArray<`anonymous namespace'::EdgeData,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418276e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418276e0)

struct hkMemoryAllocator_1418276e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1418276e0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1418276e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418276e0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418276e0<Elem_1418276e0>;
}   // namespace f4m_1418276e0

// @f4 0x141827730
// hkArray<hkgpConvexHullImpl::SortedEdge,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827740 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827740)

struct hkMemoryAllocator_141827740 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141827740 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141827740 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141827740() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827740*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827740<Elem_141827740>;
}   // namespace f4m_141827740

// @f4 0x141827790
// hkArray<hkgpConvexHullImpl::SortedTriangle,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418277a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418277a0)

struct hkMemoryAllocator_1418277a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418277a0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1418277a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418277a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418277a0<Elem_1418277a0>;
}   // namespace f4m_1418277a0

// @f4 0x1418277f0
// hkArray<hkgpConvexHullImpl::Vertex,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827800 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827800)

struct hkMemoryAllocator_141827800 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141827800 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141827800 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827800*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827800<Elem_141827800>;
}   // namespace f4m_141827800

// @f4 0x141827850
// hkArray<`anonymous namespace'::VertexInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827860 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827860)

struct hkMemoryAllocator_141827860 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141827860 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141827860 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141827860() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827860*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827860<Elem_141827860>;
}   // namespace f4m_141827860

// @f4 0x1418278b0
// hkArray<hkArray<int,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418278c0 {
// src: PC_PDB_2019 0x141572400 (twin 0x1418278c0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_1418278c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_1418278c0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_1418278c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418278c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_1418278c0 {
    InnerArr_1418278c0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418278c0();
};

hkArray_1418278c0::~hkArray_1418278c0() {
    InnerArr_1418278c0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_1418278c0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_1418278c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_1418278c0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1418278c0

// @f4 0x141827970
// hkArray<hkArray<hkVector4f,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827980 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141827980 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141827980 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141827980 {
    ItemList_141827980* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141827980* Allocator_141827980()
{
    return reinterpret_cast<MemoryAllocator_141827980*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate(ListArray_141827980* array)
{
    ItemList_141827980* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141827980& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141827980()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141827980()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141827980

// @f4 0x141827a30
// hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827a40 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141827a40)

struct hkMemoryAllocator_141827a40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141827a40 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141827a40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141827a40() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827a40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827a40<Elem_141827a40>;
}   // namespace f4m_141827a40

// @f4 0x141827a90
// hkArray<hkSphere,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141827aa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141827aa0)

struct hkMemoryAllocator_141827aa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141827aa0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141827aa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141827aa0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141827aa0<Elem_141827aa0>;
}   // namespace f4m_141827aa0

// @f4 0x141829c60
// hkArray<`anonymous namespace'::EdgeData,hkContainerTempAllocator>::expandOne   hkarray.h:351
namespace f4m_141829c70 {
struct Object_141829c70
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_141829c70
{
    Object_141829c70* data;
    int32_t size;
    uint32_t flags;
};

extern void* hkContainerTempAllocator_s_alloc;
extern __m128 DAT_143828670;
void hkArrayUtil_reserveMore(void*,void*,int);

Object_141829c70* hkArray_expandOne(EntryArray_141829c70* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, (void*)array, 0x20);

    Object_141829c70* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = DAT_143828670;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141829c70

// @f4 0x141829cd0
// hkArray<hkgpConvexHullImpl::SortedEdge,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141829ce0 {
// src: PC_PDB_2019 0x141829ce0

class hkMemoryAllocator;

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int numElem);
};

struct hkgpConvexHullImpl {
    struct SortedEdge {
        char data[0x18];
    };
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T> {
    T& expandOne() {
        if (this->m_size == (this->m_capacityAndFlags & 0x3FFFFFFF)) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, static_cast<int>(sizeof(T)));
        }
        return this->m_data[this->m_size++];
    }
};

template hkgpConvexHullImpl::SortedEdge&
hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_141829ce0

// @f4 0x141829d20
// hkArray<hkSphere,hkContainerTempAllocator>::expandOne   hkarray.h:351
namespace f4m_141829d30 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSphere
{
    hkVector4f m_pos;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141829d30
template <>
hkSphere& hkArray<hkSphere, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkSphere));
    return m_data[m_size++];
}
}   // namespace f4m_141829d30

// @f4 0x141829d70
// hkArray<hkVector4f,hkContainerTempAllocator>::expandOne   hkarray.h:351
namespace f4m_141829d80 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141829d80
template <>
hkVector4f& hkArray<hkVector4f, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkVector4f));
    return m_data[m_size++];
}
}   // namespace f4m_141829d80

// @f4 0x14182a710
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkContainerHeapAllocator>::getEdgeIterator   hkgpabstractmesh.h:263
namespace f4m_14182a720 {
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge, Vertex, Triangle>::getEdgeIterator() const
// src: PC_PDB_2019 0x14182a720 (function name)
// src: PDB 1.10.155 (hkgpConvexHullImpl with its Edge, Vertex and Triangle: the members and layouts; Vertex::compare)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };

    struct Triangle
    {
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Triangle;

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        // lexicographic order of the three integer coordinates
        int compare(const Vertex& other) const
        {
            for (int i = 0; i < 3; ++i)
            {
                if (m_x[i] < other.m_x[i]) return -1;
                if (m_x[i] > other.m_x[i]) return +1;
            }
            return 0;
        }

        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        hkUint8 m_plane[32];
        int m_pid;
        int m_index;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle> ConvexHullMeshBase;

template <>
ConvexHullMeshBase::EdgeIterator ConvexHullMeshBase::getEdgeIterator() const
{
    return (EdgeIterator(Edge(m_triangles.getFirst(), 0)));
}
}   // namespace f4m_14182a720

// @f4 0x14182bdc0
// hkgpConvexHullImpl::makePlane   hkgpconvexhullinternals.h:407
namespace f4m_14182bdd0 {
// src: PC_PDB_2019 0x14182bdd0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and method names and layouts of the stand-in types below); the class is in
// a source file the Havok 2014.1.0 SDK does not ship

// src: PDB 1.10.155 (class with its nested Vertex and Plane, makePlane)
class hkgpConvexHullImpl
{
public:
    // an integer point of the hull
    struct Vertex
    {
        unsigned char unknown000[0x20];
        int m_x[3];
        unsigned char unknown02c[0x14];
    };

    // an integer plane: the normal and the offset
    struct Plane
    {
        int m_c[3];
        unsigned char unknown00c[4];
        hkInt64 m_d;
        unsigned char unknown018[8];
    };

    static bool makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p);
};

// the plane through three points; false when they are on one line
bool hkgpConvexHullImpl::makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p)
{
    const int ab[3] = { b.m_x[0] - a.m_x[0], b.m_x[1] - a.m_x[1], b.m_x[2] - a.m_x[2] };
    const int ac[3] = { c.m_x[0] - a.m_x[0], c.m_x[1] - a.m_x[1], c.m_x[2] - a.m_x[2] };

    p.m_c[0] = ab[1] * ac[2] - ab[2] * ac[1];
    p.m_c[1] = ab[2] * ac[0] - ab[0] * ac[2];
    p.m_c[2] = ab[0] * ac[1] - ab[1] * ac[0];
    p.m_d = 0;

    if ((p.m_c[0] | p.m_c[1] | p.m_c[2]) != 0)
    {
        p.m_d = -(static_cast<hkInt64>(a.m_x[0]) * p.m_c[0] + static_cast<hkInt64>(a.m_x[1]) * p.m_c[1] +
                  static_cast<hkInt64>(a.m_x[2]) * p.m_c[2]);
        return true;
    }
    return false;
}
}   // namespace f4m_14182bdd0

// @f4 0x14182bea0
// hkgpConvexHullImpl::maxDistance   hkgpconvexhullinternals.h:1405
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14182beb0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
  };
  struct TriangleIterator {
    const HullTriangle *triangle;
    TriangleIterator(const HullTriangle *t) : triangle(t) {}
    operator const void *() const { return triangle ? this : 0; }
    void operator++() { triangle = triangle->m_next; }
    const HullTriangle *operator->() const { return triangle; }
  };
  hkSimdFloat32 maxDistance(const hkArray<hkVector4f> &points,
                            hkVector4f &planeOut) const;
  char m_config[16];
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions;
};

// src: PC_PDB_2019 0x14182beb0
hkSimdFloat32 hkgpConvexHullImpl::maxDistance(const hkArray<hkVector4f> &points,
                                              hkVector4f &planeOut) const {
  hkSimdFloat32 distance;
  distance = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
  switch (m_dimensions) {
  case 2: {
    const HullVertex *last = m_mesh.vertices.first;
    if (!last)
      return distance;
    while (last->m_next)
      last = last->m_next;
    for (const HullVertex *current = m_mesh.vertices.first; current;
         current = current->m_next) {
      hkVector4f edge, plane;
      edge.setSub(current->m_source, last->m_source);
      plane.setCross(m_projectionPlane, edge);
      if (plane.normalizeIfNotZero<3>()) {
        plane.setW(-plane.dot<3>(last->m_source));
        for (int i = 0; i < points.getSize(); ++i) {
          hkSimdFloat32 d = plane.dot4xyz1(points[i]);
          hkVector4fComparison further = distance.less(d);
          distance.setSelect(further, d, distance);
          planeOut.setSelect(further, plane, planeOut);
        }
      }
      last = current;
    }
    break;
  }
  case 3: {
    for (TriangleIterator tri = m_mesh.triangles.first; tri; ++tri) {
      const hkVector4f &a = tri->m_vertices[0]->m_source;
      hkVector4f ab, ac, plane;
      ab.setSub(tri->m_vertices[1]->m_source, a);
      ac.setSub(tri->m_vertices[2]->m_source, a);
      plane.setCross(ab, ac);
      hkVector4f normal = plane;
      plane.setMul(normal, normal.lengthInverse<3>());
      plane.setW(-plane.dot<3>(a));
      for (int i = 0; i < points.getSize(); ++i) {
        hkSimdFloat32 d = plane.dot4xyz1(points[i]);
        hkVector4fComparison further = distance.less(d);
        distance.setSelect(further, d, distance);
        planeOut.setSelect(further, plane, planeOut);
      }
    }
    break;
  }
  }
  return distance;
}
}   // namespace f4m_14182beb0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182c250
// hkgpConvexHullImpl::mustHaveIndex   hkgpconvexhullinternals.h:355
namespace f4m_14182c260 {
extern char DAT_142dcb198;
extern char DAT_142dcb1b0;
extern char DAT_142dcb200;
void hkErrStream_ctor(void*,char*,uint32_t);
void* hkOstream_op_shift_left(void* stream, const char* text);
void* hkOstream_op_shift_left_2(void*,int32_t);
int hkError_messageError(uint32_t,char*,const char*,uint32_t);
void hkErrStream_dtor(void* buffer);

struct IndexedObject_14182c260 {
    uint8_t unk00[0x1e8];
    int index;
    uint8_t unk1ec;
    uint8_t unk1ed;
    uint8_t hasIndex;
};

void hkgpConvexHullImpl_mustHaveIndex(IndexedObject_14182c260* object)
{
    if (object->hasIndex == 0) {
        uint8_t buffer[0x200];
        uint8_t stream[0x20];
        hkErrStream_ctor(stream, (char*)buffer, 0x200);
        void* s = hkOstream_op_shift_left(stream, &DAT_142dcb198);
        s = hkOstream_op_shift_left_2(s, object->index);
        hkOstream_op_shift_left(s, &DAT_142dcb1b0);
        if (hkError_messageError(0x79f9d886, (char*)buffer, &DAT_142dcb200, 0x166)) {
            __debugbreak();
        }
        hkErrStream_dtor(stream);
    }
}
}   // namespace f4m_14182c260

// @f4 0x14182c2e0
// hkgpConvexHullImpl::mustHaveMassProperties   hkgpconvexhullinternals.h:363
namespace f4m_14182c2f0 {
struct MassProperties_14182c2f0 {
    uint8_t unk00[0x1e8];
    int32_t massIndex;
    uint8_t hasData;
};

struct MessageBuilder_14182c2f0 {
    uint8_t unk00[0x20];
    char buffer[0x200];
};

extern char DAT_142dcb200;
extern char DAT_142dcb290;

void hkErrStream_ctor(void* builder, char* buffer, uint32_t size);
void* hkOstream_op_shift_left(void* cursor, const char* text);
void* hkOstream_op_shift_left_2(void* cursor, int32_t value);
int hkError_messageError(uint32_t code, char* message, const char* file, uint32_t line);
void hkErrStream_dtor(void* builder);

void hkgpConvexHullImpl_mustHaveMassProperties(MassProperties_14182c2f0* holder)
{
    if (holder->hasData == 0) {
        MessageBuilder_14182c2f0 builder;
        hkErrStream_ctor(builder.unk00, builder.buffer, 0x200);
        void* cursor = hkOstream_op_shift_left(builder.unk00, "No mass properties available (");
        cursor = hkOstream_op_shift_left_2(cursor, holder->massIndex);
        hkOstream_op_shift_left(cursor, &DAT_142dcb290);
        if (hkError_messageError(0x79f9d887, builder.buffer, &DAT_142dcb200, 0x16e)) {
            __debugbreak();
        }
        hkErrStream_dtor(builder.unk00);
    }
}
}   // namespace f4m_14182c2f0

// @f4 0x14182c3e0
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkContainerHeapAllocator>::EdgeIterator::next   hkgpabstractmesh.inl:100
namespace f4m_14182c3f0 {
namespace hkgpConvexHullImpl
{
    struct __declspec(align(16)) Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        float m_source[4];
        int m_x[3];

        int compare(const Vertex& other) const
        {
            for (int coordinate = 0; coordinate < 3; ++coordinate)
            {
                if (m_x[coordinate] < other.m_x[coordinate])
                    return -1;
                if (m_x[coordinate] > other.m_x[coordinate])
                    return 1;
            }
            return 0;
        }

        static bool isOrdered(const Vertex* a, const Vertex* b)
        {
            const int comparison = a->compare(*b);
            if (comparison < 0)
                return true;
            if (comparison > 0)
                return false;
            return true;
        }
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        unsigned __int64 m_links[3];

        Triangle* next() const { return m_next; }
        Vertex* vertex(int index) const { return m_vertices[index]; }
        Vertex*& vertex(int index) { return m_vertices[index]; }
        unsigned __int64 link(int index) const { return m_links[index]; }
        unsigned __int64& link(int index) { return m_links[index]; }
    };
}

class hkgpTopology
{
public:
    typedef unsigned __int64 Uid;

    template <class TEdge, class TVertex, class TTriangle, class TVertexMember = TVertex*>
    struct Edge
    {
        typedef TVertex tVertex;
        typedef TVertexMember tMVertex;
        typedef TTriangle tTriangle;

    protected:
        static unsigned int ip1mod3(unsigned int index)
        {
            return (9 >> (index << 1)) & 3;
        }

    public:
        Edge() {}
        Edge(tTriangle* triangle, unsigned int index) : m_triangle(triangle), m_index(index) {}
        Edge(const Uid& uid) : m_triangle(reinterpret_cast<tTriangle*>(uid & ~Uid(3))), m_index(static_cast<unsigned int>(uid & 3)) {}
        TEdge next() const { return TEdge(m_triangle, ip1mod3(m_index)); }
        tTriangle* triangle() const { return m_triangle; }
        int index() const { return static_cast<int>(m_index); }
        tMVertex& start() const { return m_triangle->vertex(m_index); }
        tMVertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        bool isValid() const { return triangle() != 0; }
        bool isMaster() const { return tVertex::isOrdered(start(), end()) || isNaked(); }
        bool isNaked() const { return !link().isValid(); }
        TEdge link() const { return TEdge(m_triangle->link(m_index)); }

    protected:
        tTriangle* m_triangle;
        unsigned int m_index;
    };
};

namespace hkgpConvexHullImpl
{
    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> Base;

        Edge() {}
        Edge(Triangle* triangle, unsigned int index) : Base(triangle, index) {}
        Edge(const hkgpTopology::Uid& uid) : Base(uid) {}
    };
}

template <class TEdge, class TVertex, class TTriangle, class TAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TEdge Edge;

    struct EdgeIterator
    {
    private:
        TEdge m_edge;

    public:
        void next();
    };
};

// src: PC_PDB_2019 0x14182c3f0
void hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = Edge(m_edge.triangle()->next(), 0);
            if (m_edge.isValid() && m_edge.isMaster())
                break;
        }
        else
            break;
    }
}
}   // namespace f4m_14182c3f0

// @f4 0x14182c600
// hkArray<hkVector4f,hkContainerHeapAllocator>::optimizeCapacity   hkarray.h:344
namespace f4m_14182c610 {
struct ArrayHeader_141825df0;

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reduce(void*, ArrayHeader_141825df0*, uint32_t, uint32_t, int32_t);

struct Container_14182c610
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void hkArray_optimizeCapacity(Container_14182c610* container, uint32_t count, uint32_t isAppend)
{
    uint32_t newCapacity;
    if (isAppend != 0)
    {
        newCapacity = count + container->size;
    }
    else
    {
        uint32_t v = (count - 1) + container->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(container->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(reinterpret_cast<void**>(hkContainerHeapAllocator_s_alloc), reinterpret_cast<ArrayHeader_141825df0*>(container), 0x10, 0, newCapacity);
    }
}
}   // namespace f4m_14182c610

// @f4 0x14182c680
// hkgpConvexHullImpl::planeFromTriangle   hkgpconvexhullinternals.h:451
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14182c690 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf  hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

// src: PC_PDB_2019 0x14182c690
// hkgpConvexHullImpl::planeFromTriangle
class hkgpConvexHullImpl
{
public:
    static hkVector4f planeFromTriangle(
        hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, bool normalize);
};

hkVector4f hkgpConvexHullImpl::planeFromTriangle(
    hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, bool normalize)
{
    __m128 first = _mm_sub_ps(c.m_quad, a.m_quad);
    __m128 second = _mm_sub_ps(b.m_quad, a.m_quad);
    hkVector4f ac, ab;
    ac.m_quad = second; ab.m_quad = first;
    hkVector4f plane; plane.setCross(ac, ab);
    if (normalize)
        plane.normalizeIfNotZero<3>();

    hkSimdFloat32 negDist; negDist.setSub(hkSimdFloat32::convert(_mm_setzero_ps()), plane.dot<3>(a));
    plane.setW(negDist);
    return plane;
}
}   // namespace f4m_14182c690
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182c7c0
// hkArray<int,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_14182c7d0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerTempAllocator {
    struct Allocator : public hkMemoryAllocator {};
    static hkMemoryAllocator& get(const void* array);
};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

class hkArrayUtil {
public:
    template <class T> static void constructWithCopy(T* items, int count, const T& value) {
        for (int i = 0; i < count; ++i) {
            items[i] = value;
        }
    }
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T> class hkArrayBase {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C
};

template <class T, class Allocator> class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// Appends e, growing the buffer from the temporary allocator when it is full.
template <> void hkArray<int, hkContainerTempAllocator>::pushBack(const int& e) // src: PC_PDB_2019 0x14182c7d0
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(hkContainerTempAllocator::get(this), this, sizeof(int));
    }
    hkArrayUtil::constructWithCopy<int>(m_data + m_size, 1, e);
    m_size++;
}
}   // namespace f4m_14182c7d0

// @f4 0x14182c810
// hkArray<hkgpConvexHullImpl::Vertex *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14182c820 {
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
}   // namespace f4m_14182c820

// @f4 0x14182c870
// hkArray<hkgpConvexHull *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14182c880 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_14182c880

// @f4 0x14182c8d0
// hkArray<hkgpConvexHullImpl::Edge,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14182c8e0 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_pushBack_3(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_14182c8e0

// @f4 0x14182c930
// hkArray<hkVector4f,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_14182c940 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

class hkContainerHeapAllocator;
class hkContainerTempAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x14182c940
template <>
void hkArray<hkVector4f, hkContainerTempAllocator>::pushBack(const hkVector4f& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkVector4f));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_quad);
    ++m_size;
}
}   // namespace f4m_14182c940

// @f4 0x14182ce20
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl:   hkgpabstractmesh.inl:66
namespace f4m_14182ce30 {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0xa20-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct FUN_14182ce30_Block
{
    char cStorage[0xa08];                // 000
    FUN_14182ce30_Block* pPrev;          // a08
    FUN_14182ce30_Block* pNext;          // a10
    int iUseCount;                       // a18
    int iPadA1C;                         // a1C
};

struct FUN_14182ce30_Element
{
    FUN_14182ce30_Element* pNext;        // 00
    FUN_14182ce30_Element* pPrev;        // 08
    char cData[0x30];                    // 10
    FUN_14182ce30_Block* pBlock;         // 40
};

struct FUN_14182ce30_Owner
{
    FUN_14182ce30_Block* pBlocks;        // 00
    FUN_14182ce30_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release(FUN_14182ce30_Element* apElement);
};

void FUN_14182ce30_Owner::hkgpAbstractMeshDefinitions_List_release(FUN_14182ce30_Element* apElement)
{
    FUN_14182ce30_Element* pNext = apElement->pNext;
    FUN_14182ce30_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    FUN_14182ce30_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(FUN_14182ce30_Block));
    }
}
}   // namespace f4m_14182ce30

// @f4 0x14182cea0
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>::release   hkgeometryprocessing.inl:169
namespace f4m_14182ceb0 {
// Releases one element's hold on the 0x1020-byte block it was carved from. When the block's use count reaches zero
// the block is unlinked from the owner's block list and returned to the Havok container heap. Name unknown.
struct FUN_14182ceb0_Block
{
    char cStorage[0x1008];               // 0000
    FUN_14182ceb0_Block* pPrev;          // 1008
    FUN_14182ceb0_Block* pNext;          // 1010
    int iUseCount;                       // 1018
    int iPad101C;                        // 101C
};

struct FUN_14182ceb0_Element
{
    char cData[0x70];                    // 00
    FUN_14182ceb0_Block* pBlock;         // 70
};

struct FUN_14182ceb0_Owner
{
    FUN_14182ceb0_Block* pBlocks;        // 00

    void hkGeometryProcessing_PoolAllocator_release(FUN_14182ceb0_Element* apElement);
};

void FUN_14182ceb0_Owner::hkGeometryProcessing_PoolAllocator_release(FUN_14182ceb0_Element* apElement)
{
    if (apElement)
    {
        FUN_14182ceb0_Block* pBlock = apElement->pBlock;
        if (--pBlock->iUseCount == 0)
        {
            if (pBlock->pPrev)
            {
                pBlock->pPrev->pNext = pBlock->pNext;
            }
            else
            {
                pBlocks = pBlock->pNext;
            }
            if (pBlock->pNext)
            {
                pBlock->pNext->pPrev = pBlock->pPrev;
            }
            hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(FUN_14182ceb0_Block));
        }
    }
}
}   // namespace f4m_14182ceb0

// @f4 0x14182cf10
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>::release   hkgeometryprocessing.inl:169
namespace f4m_14182cf20 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkgpConvexHullImpl { struct Vertex { uint8_t m_data[0x40]; }; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block;
    struct Item { T m_data; Block* m_block; };
    struct Block {
        uint8_t m_storage[0xa08];
        Block* m_prev;     // a08
        Block* m_next;     // a10
        int m_numUsed;     // a18
        int m_pad;
    };
    void release(T* item);
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator> HullVertexPool;

// src: PC_PDB_2019 0x14182cf20
template <>
void HullVertexPool::release(hkgpConvexHullImpl::Vertex* item) {
    if (item) {
        Block* b = reinterpret_cast<Item*>(item)->m_block;
        if (--b->m_numUsed == 0)
            releaseBlock(b);
    }
}
}   // namespace f4m_14182cf20

// @f4 0x14182cf80
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle,32,hkContainerHeapAllocator>::releasePool   hkgeometryprocessing.inl:157
namespace f4m_14182cf90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x1008];
    Object2* m1008; // +0x1008
    Object4* m1010; // +0x1010
};

struct Object2
{
    uint8_t pad0[0x1010];
    void* m1010; // +0x1010
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x1008];
    void* m1008; // +0x1008
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkGeometryProcessing_PoolAllocator_releasePool(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m1008 != 0)
    {
        apArg2->m1008->m1010 = apArg2->m1010;
    }
    else
    {
        apArg1->m0 = apArg2->m1010;
    }
    if (apArg2->m1010 != 0)
    {
        apArg2->m1010->m1008 = apArg2->m1008;
    }
    ((Object5*)hkContainerHeapAllocator_s_alloc)->vf2(apArg2, 0x1020);
}
}   // namespace f4m_14182cf90

// @f4 0x14182cfe0
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex,32,hkContainerHeapAllocator>::releasePool   hkgeometryprocessing.inl:157
namespace f4m_14182cff0 {
struct Node_14182cff0
{
    uint64_t unk000; 
    uint64_t unk008; 
    uint64_t unk010; 
    uint64_t unk018; 
    uint64_t unk020; 
    uint64_t unk028; 
    uint64_t unk030; 
    uint64_t unk038; 
    uint64_t unk040; 
    uint64_t unk048; 
    uint64_t unk050; 
    uint64_t unk058; 
    uint64_t unk060; 
    uint64_t unk068; 
    uint64_t unk070; 
    uint64_t unk078; 
    uint64_t unk080; 
    uint64_t unk088; 
    uint64_t unk090; 
    uint64_t unk098; 
    uint64_t unk0a0; 
    uint64_t unk0a8; 
    uint64_t unk0b0; 
    uint64_t unk0b8; 
    uint64_t unk0c0; 
    uint64_t unk0c8; 
    uint64_t unk0d0; 
    uint64_t unk0d8; 
    uint64_t unk0e0; 
    uint64_t unk0e8; 
    uint64_t unk0f0; 
    uint64_t unk0f8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    uint64_t unk1c0; 
    uint64_t unk1c8; 
    uint64_t unk1d0; 
    uint64_t unk1d8; 
    uint64_t unk1e0; 
    uint64_t unk1e8; 
    uint64_t unk1f0; 
    uint64_t unk1f8; 
    uint64_t unk200; 
    uint64_t unk208; 
    uint64_t unk210; 
    uint64_t unk218; 
    uint64_t unk220; 
    uint64_t unk228; 
    uint64_t unk230; 
    uint64_t unk238; 
    uint64_t unk240; 
    uint64_t unk248; 
    uint64_t unk250; 
    uint64_t unk258; 
    uint64_t unk260; 
    uint64_t unk268; 
    uint64_t unk270; 
    uint64_t unk278; 
    uint64_t unk280; 
    uint64_t unk288; 
    uint64_t unk290; 
    uint64_t unk298; 
    uint64_t unk2a0; 
    uint64_t unk2a8; 
    uint64_t unk2b0; 
    uint64_t unk2b8; 
    uint64_t unk2c0; 
    uint64_t unk2c8; 
    uint64_t unk2d0; 
    uint64_t unk2d8; 
    uint64_t unk2e0; 
    uint64_t unk2e8; 
    uint64_t unk2f0; 
    uint64_t unk2f8; 
    uint64_t unk300; 
    uint64_t unk308; 
    uint64_t unk310; 
    uint64_t unk318; 
    uint64_t unk320; 
    uint64_t unk328; 
    uint64_t unk330; 
    uint64_t unk338; 
    uint64_t unk340; 
    uint64_t unk348; 
    uint64_t unk350; 
    uint64_t unk358; 
    uint64_t unk360; 
    uint64_t unk368; 
    uint64_t unk370; 
    uint64_t unk378; 
    uint64_t unk380; 
    uint64_t unk388; 
    uint64_t unk390; 
    uint64_t unk398; 
    uint64_t unk3a0; 
    uint64_t unk3a8; 
    uint64_t unk3b0; 
    uint64_t unk3b8; 
    uint64_t unk3c0; 
    uint64_t unk3c8; 
    uint64_t unk3d0; 
    uint64_t unk3d8; 
    uint64_t unk3e0; 
    uint64_t unk3e8; 
    uint64_t unk3f0; 
    uint64_t unk3f8; 
    uint64_t unk400; 
    uint64_t unk408; 
    uint64_t unk410; 
    uint64_t unk418; 
    uint64_t unk420; 
    uint64_t unk428; 
    uint64_t unk430; 
    uint64_t unk438; 
    uint64_t unk440; 
    uint64_t unk448; 
    uint64_t unk450; 
    uint64_t unk458; 
    uint64_t unk460; 
    uint64_t unk468; 
    uint64_t unk470; 
    uint64_t unk478; 
    uint64_t unk480; 
    uint64_t unk488; 
    uint64_t unk490; 
    uint64_t unk498; 
    uint64_t unk4a0; 
    uint64_t unk4a8; 
    uint64_t unk4b0; 
    uint64_t unk4b8; 
    uint64_t unk4c0; 
    uint64_t unk4c8; 
    uint64_t unk4d0; 
    uint64_t unk4d8; 
    uint64_t unk4e0; 
    uint64_t unk4e8; 
    uint64_t unk4f0; 
    uint64_t unk4f8; 
    uint64_t unk500; 
    uint64_t unk508; 
    uint64_t unk510; 
    uint64_t unk518; 
    uint64_t unk520; 
    uint64_t unk528; 
    uint64_t unk530; 
    uint64_t unk538; 
    uint64_t unk540; 
    uint64_t unk548; 
    uint64_t unk550; 
    uint64_t unk558; 
    uint64_t unk560; 
    uint64_t unk568; 
    uint64_t unk570; 
    uint64_t unk578; 
    uint64_t unk580; 
    uint64_t unk588; 
    uint64_t unk590; 
    uint64_t unk598; 
    uint64_t unk5a0; 
    uint64_t unk5a8; 
    uint64_t unk5b0; 
    uint64_t unk5b8; 
    uint64_t unk5c0; 
    uint64_t unk5c8; 
    uint64_t unk5d0; 
    uint64_t unk5d8; 
    uint64_t unk5e0; 
    uint64_t unk5e8; 
    uint64_t unk5f0; 
    uint64_t unk5f8; 
    uint64_t unk600; 
    uint64_t unk608; 
    uint64_t unk610; 
    uint64_t unk618; 
    uint64_t unk620; 
    uint64_t unk628; 
    uint64_t unk630; 
    uint64_t unk638; 
    uint64_t unk640; 
    uint64_t unk648; 
    uint64_t unk650; 
    uint64_t unk658; 
    uint64_t unk660; 
    uint64_t unk668; 
    uint64_t unk670; 
    uint64_t unk678; 
    uint64_t unk680; 
    uint64_t unk688; 
    uint64_t unk690; 
    uint64_t unk698; 
    uint64_t unk6a0; 
    uint64_t unk6a8; 
    uint64_t unk6b0; 
    uint64_t unk6b8; 
    uint64_t unk6c0; 
    uint64_t unk6c8; 
    uint64_t unk6d0; 
    uint64_t unk6d8; 
    uint64_t unk6e0; 
    uint64_t unk6e8; 
    uint64_t unk6f0; 
    uint64_t unk6f8; 
    uint64_t unk700; 
    uint64_t unk708; 
    uint64_t unk710; 
    uint64_t unk718; 
    uint64_t unk720; 
    uint64_t unk728; 
    uint64_t unk730; 
    uint64_t unk738; 
    uint64_t unk740; 
    uint64_t unk748; 
    uint64_t unk750; 
    uint64_t unk758; 
    uint64_t unk760; 
    uint64_t unk768; 
    uint64_t unk770; 
    uint64_t unk778; 
    uint64_t unk780; 
    uint64_t unk788; 
    uint64_t unk790; 
    uint64_t unk798; 
    uint64_t unk7a0; 
    uint64_t unk7a8; 
    uint64_t unk7b0; 
    uint64_t unk7b8; 
    uint64_t unk7c0; 
    uint64_t unk7c8; 
    uint64_t unk7d0; 
    uint64_t unk7d8; 
    uint64_t unk7e0; 
    uint64_t unk7e8; 
    uint64_t unk7f0; 
    uint64_t unk7f8; 
    uint64_t unk800; 
    uint64_t unk808; 
    uint64_t unk810; 
    uint64_t unk818; 
    uint64_t unk820; 
    uint64_t unk828; 
    uint64_t unk830; 
    uint64_t unk838; 
    uint64_t unk840; 
    uint64_t unk848; 
    uint64_t unk850; 
    uint64_t unk858; 
    uint64_t unk860; 
    uint64_t unk868; 
    uint64_t unk870; 
    uint64_t unk878; 
    uint64_t unk880; 
    uint64_t unk888; 
    uint64_t unk890; 
    uint64_t unk898; 
    uint64_t unk8a0; 
    uint64_t unk8a8; 
    uint64_t unk8b0; 
    uint64_t unk8b8; 
    uint64_t unk8c0; 
    uint64_t unk8c8; 
    uint64_t unk8d0; 
    uint64_t unk8d8; 
    uint64_t unk8e0; 
    uint64_t unk8e8; 
    uint64_t unk8f0; 
    uint64_t unk8f8; 
    uint64_t unk900; 
    uint64_t unk908; 
    uint64_t unk910; 
    uint64_t unk918; 
    uint64_t unk920; 
    uint64_t unk928; 
    uint64_t unk930; 
    uint64_t unk938; 
    uint64_t unk940; 
    uint64_t unk948; 
    uint64_t unk950; 
    uint64_t unk958; 
    uint64_t unk960; 
    uint64_t unk968; 
    uint64_t unk970; 
    uint64_t unk978; 
    uint64_t unk980; 
    uint64_t unk988; 
    uint64_t unk990; 
    uint64_t unk998; 
    uint64_t unk9a0; 
    uint64_t unk9a8; 
    uint64_t unk9b0; 
    uint64_t unk9b8; 
    uint64_t unk9c0; 
    uint64_t unk9c8; 
    uint64_t unk9d0; 
    uint64_t unk9d8; 
    uint64_t unk9e0; 
    uint64_t unk9e8; 
    uint64_t unk9f0; 
    uint64_t unk9f8; 
    uint64_t unka00; 
    Node_14182cff0* previous; 
    Node_14182cff0* next; 
};

struct AllocatorView_14182cff0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void deallocate(void* ptr, uint32_t size) = 0;
};

struct AllocatorObject_14182cff0
{
    void* vtable; 
};

extern AllocatorObject_14182cff0 hkContainerHeapAllocator_s_alloc;

void hkGeometryProcessing_PoolAllocator_releasePool_2(Node_14182cff0** head, Node_14182cff0* node)
{
    Node_14182cff0* previous = node->previous;
    Node_14182cff0* next = node->next;
    if (previous != 0)
        previous->next = next;
    else
        *head = next;

    Node_14182cff0* following = node->next;
    if (following != 0)
        following->previous = node->previous;

    reinterpret_cast<AllocatorView_14182cff0*>(&hkContainerHeapAllocator_s_alloc)->deallocate(node, 0xa20);
}
}   // namespace f4m_14182cff0

// @f4 0x14182d040
// hkPointerMap<unsigned __int64,unsigned __int64,hkContainerHeapAllocator>::remove   hkpointermap.h:209
namespace f4m_14182d050 {
void hkMapBase_remove(void*, void*);

void* hkPointerMap_remove(void* apArg1, void* apArg2)
{
    hkMapBase_remove(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14182d050

// @f4 0x14182d130
// hkArray<unsigned char,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14182d140 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14182d140 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_14182d140 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d140
template <>
hkResult hkArray<Elem_14182d140, Alloc_14182d140>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d140::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d140)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d140

// @f4 0x14182d190
// hkArray<unsigned int,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_14182d1a0 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141826190*)slot, &hkContainerTempAllocator_s_alloc, (HashTable_141826190*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14182d1a0

// @f4 0x14182d1f0
// hkArray<hkgpConvexHullImpl::Triangle *,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14182d200 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14182d200 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_14182d200 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d200
template <>
hkResult hkArray<Elem_14182d200, Alloc_14182d200>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d200::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d200)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d200

// @f4 0x14182d250
// hkArray<hkgpConvexHullImpl::Vertex *,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14182d260 {
struct HashSlot_141826190;
struct HashTable_141826190;
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_14182d260
{
    uint32_t value;
};

struct HashTable_14182d260
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(HashSlot_141826190*, void*, HashTable_141826190*, int, int);

HashSlot_14182d260* hkArray_reserve_2(HashTable_14182d260* table, HashSlot_14182d260* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141826190*>((HashSlot_1414b1e40*)slot), reinterpret_cast<char*>(hkContainerHeapAllocator_s_alloc), reinterpret_cast<HashTable_141826190*>((HashTable_1414b1e40*)table), capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14182d260

// @f4 0x14182d2b0
// hkArray<`anonymous namespace'::EdgeData,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_14182d2c0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14182d2c0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_14182d2c0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d2c0
template <>
hkResult hkArray<Elem_14182d2c0, Alloc_14182d2c0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d2c0::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d2c0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d2c0

// @f4 0x14182d310
// hkArray<hkSphere,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_14182d320 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14182d320 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_14182d320 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d320
template <>
hkResult hkArray<Elem_14182d320, Alloc_14182d320>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d320::get(), this, newCap, static_cast<int>(sizeof(Elem_14182d320)));
    }
    return hkResult(0);
}
}   // namespace f4m_14182d320

// @f4 0x14182d3a0
// hkArray<hkgpConvexHullImpl::SortedEdge,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_14182d3b0 {
struct HashSlot_141826190;
struct HashTable_141826190;

extern uint8_t hkContainerHeapAllocator_s_alloc[];

struct SourceObject_14182d3b0 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    int length;      
};
void hkArrayUtil_reserve(HashSlot_141826190*, void*, HashTable_141826190*, int, int);

int* hkArray_reserveExactly(SourceObject_14182d3b0* source, int* out, int limit)
{
    int length = source->length & 0x3fffffff;
    if (length < limit) {
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141826190*>(out), reinterpret_cast<int*>(hkContainerHeapAllocator_s_alloc), reinterpret_cast<HashTable_141826190*>(source), limit, 0x18);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_14182d3b0

// @f4 0x14182d3f0
// hkArray<hkgpConvexHullImpl::SortedTriangle,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_14182d400 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkgpConvexHullImpl { public: struct SortedTriangle; };
// src: PC_PDB_2019 0x14182d400
template <>
hkResult hkArray<hkgpConvexHullImpl::SortedTriangle, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, 16);
    return HK_SUCCESS;
}
}   // namespace f4m_14182d400

// @f4 0x14182d440
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImp   hkgpabstractmesh.inl:18
namespace f4m_14182d450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int hkgpAbstractMeshDefinitions_List_reset();
};

struct Object2
{
    uint8_t pad0[0x1008];
    Object3* m1008; // +0x1008
    void* m1010; // +0x1010
};

struct Object3
{
    int8_t pad0[0x1010];
    void* m1010; // +0x1010
};

struct Object4
{
    uint8_t pad0[0x1008];
    void* m1008; // +0x1008
    Object5* m1010; // +0x1010
};

struct Object5
{
    bool pad0[0x1008];
    void* m1008; // +0x1008
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

unsigned int Object::hkgpAbstractMeshDefinitions_List_reset()
{
    if ((&this->m0)[0] != 0)
    {
        do
        {
            Object4* value6;
            if (this->m0->m1008)
            {
                void* value = this->m0;
                this->m0->m1008->m1010 = this->m0->m1010;
                value6 = (Object4*)value;
            }
            else
            {
                void* value3 = this->m0;
                value6 = (Object4*)value3;
                this->m0 = (Object2*)this->m0->m1010;
            }
            if (value6->m1010 != 0)
            {
                value6->m1010->m1008 = value6->m1008;
            }
            ((Object6*)hkContainerHeapAllocator_s_alloc)->vf2(value6, 4128);
        } while (this->m0);
        this->m8 = 0;
        this->m10 = 0;
        return 0;
    }
    this->m8 = 0;
    this->m10 = 0;
    return 0;
}
}   // namespace f4m_14182d450

// @f4 0x14182d4d0
// hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex,hkgpConvexHull::Vertex,hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl:   hkgpabstractmesh.inl:18
namespace f4m_14182d4e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
    void* m8;
    int m10;
    int hkgpAbstractMeshDefinitions_List_reset_2();
};

struct Object2
{
    uint8_t pad0[0xa08];
    Object3* ma08;
    void* ma10;
};

struct Object3
{
    uint8_t pad0[0xa10];
    void* ma10;
};

struct Object4
{
    uint8_t pad0[0xa08];
    void* ma08;
    Object5* ma10;
};

struct Object5
{
    uint8_t pad0[0xa08];
    void* ma08;
};

struct Object6
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2(void*, int32_t);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

int Object::hkgpAbstractMeshDefinitions_List_reset_2()
{
    if (this->m0)
    {
        do
        {
            Object4* value6;
            if (this->m0->ma08 != 0) {
                void* value = this->m0;
                value6 = (Object4*)value;
                this->m0->ma08->ma10 = this->m0->ma10;
            } else {
                void* value3 = this->m0;
                this->m0 = (Object2*)this->m0->ma10;
                value6 = (Object4*)value3;
            }
            if (0 != value6->ma10)
            {
                value6->ma10->ma08 = value6->ma08;
            }
            Object6* t1 = (Object6*)hkContainerHeapAllocator_s_alloc;
            t1->vf2(value6, 0xa20);
        } while ((&this->m0)[0]);
        (&this->m8)[0] = 0;
        this->m10 = 0;
        return 0;
    }
    this->m8 = 0;
    this->m10 = 0;
    return 0;
}
}   // namespace f4m_14182d4e0

// @f4 0x14182d560
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::Triangle,hkContainerHeapAllocator>::reset   hkgpabstractmesh.inl:127
namespace f4m_14182d570 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset(void*);
void hkgpAbstractMeshDefinitions_List_reset_2(void*);

void hkgpAbstractMesh_reset(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_2(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset(&apArg1->m28);
}
}   // namespace f4m_14182d570

// @f4 0x14182df10
// hkMatrix4f::setMul   hkmatrix4f.inl:412
namespace f4m_14182df20 {
// src: PC_PDB_2019 0x14182df20

void hkMatrix4f_setMul( hkMatrix4f* self, const hkMatrix4f& a, const hkMatrix4f& b )
{
	hkVector4f col0, col1, col2, col3;

	col0.setMul( b.getColumn<0>().getComponent<0>(), a.getColumn<0>() );
	col1.setMul( b.getColumn<1>().getComponent<0>(), a.getColumn<0>() );
	col2.setMul( b.getColumn<2>().getComponent<0>(), a.getColumn<0>() );
	col3.setMul( b.getColumn<3>().getComponent<0>(), a.getColumn<0>() );

	col0.addMul( b.getColumn<0>().getComponent<1>(), a.getColumn<1>() );
	col1.addMul( b.getColumn<1>().getComponent<1>(), a.getColumn<1>() );
	col2.addMul( b.getColumn<2>().getComponent<1>(), a.getColumn<1>() );
	col3.addMul( b.getColumn<3>().getComponent<1>(), a.getColumn<1>() );

	col0.addMul( b.getColumn<0>().getComponent<2>(), a.getColumn<2>() );
	col1.addMul( b.getColumn<1>().getComponent<2>(), a.getColumn<2>() );
	col2.addMul( b.getColumn<2>().getComponent<2>(), a.getColumn<2>() );
	col3.addMul( b.getColumn<3>().getComponent<2>(), a.getColumn<2>() );

	col0.addMul( b.getColumn<0>().getComponent<3>(), a.getColumn<3>() );
	col1.addMul( b.getColumn<1>().getComponent<3>(), a.getColumn<3>() );
	col2.addMul( b.getColumn<2>().getComponent<3>(), a.getColumn<3>() );
	col3.addMul( b.getColumn<3>().getComponent<3>(), a.getColumn<3>() );

	self->setColumn<0>( col0 );
	self->setColumn<1>( col1 );
	self->setColumn<2>( col2 );
	self->setColumn<3>( col3 );
}
}   // namespace f4m_14182df20

// @f4 0x14182e100
// hkArray<`anonymous namespace'::VertexInfo,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14182e110 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern __m128 DAT_143828470;

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

namespace
{
    struct VertexInfo
    {
        int field00;
        uint8_t field04[0x2c];
    };
}

template <class T, class A>
class hkArray
{
public:
    void setSize(int size);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14182e110
template <>
void hkArray<VertexInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, size < doubled ? doubled : size, 0x30);
    }
    int count = size - m_size;
    __int64 remaining = count;
    VertexInfo* dst = m_data + m_size;
    if (count > 0)
    {
        do
        {
            if (dst)
            {
                dst->field00 = 0;
                *(__m128*)((uint8_t*)dst + 0x10) = DAT_143828470;
            }
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = size;
}
}   // namespace f4m_14182e110

// @f4 0x14182e190
// hkArray<hkArray<int,hkContainerHeapAllocator>,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14182e1a0 {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }

    // hkContainerTempAllocator::s_alloc
    static Allocator hkContainerTempAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};



template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        destruct(m_data + n, m_size - n);
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void releaseMemory()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n: destroys the dropped elements, default-constructs the new ones.
    // src: PC_PDB_2019 0x14182e1a0
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }
};

template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_14182e1a0

// @f4 0x14182ec00
// hkGeometryProcessing::tetrahedronVolume6   hkgeometryprocessing.inl:309
namespace f4m_14182ec10 {
void hkMatrix3f_getDeterminant(__m128* diffs, void* object);

void* hkGeometryProcessing_tetrahedronVolume6(void* object, __m128* base, __m128* a, __m128* b, __m128* d)
{
    __m128 diffs[3];
    diffs[0] = _mm_sub_ps(*a, *base);
    diffs[1] = _mm_sub_ps(*b, *base);
    diffs[2] = _mm_sub_ps(*d, *base);
    hkMatrix3f_getDeterminant(diffs, object);
    return object;
}
}   // namespace f4m_14182ec10

// @f4 0x14182ee00
// hkgpConvexHullImpl::translateInertia   hkgpconvexhullinternals.h:1824
namespace f4m_14182ee10 {
class hkVector4f { public: __m128 m_quad; };
class hkSimdFloat32 { public: __m128 m_real; };

struct PackedVector314169cd60;
void AccumulateScaledPackedVector3_14169cd60(PackedVector314169cd60* apOut, const __m128* apScale, const PackedVector314169cd60* apIn);

class hkMatrix3f
{
public:
	void setCrossSkewSymmetric(const hkVector4f& r);
	void setMul(const hkMatrix3f& a, const hkMatrix3f& b);
	void transpose();
	void hkMatrix3f_sub(const hkMatrix3f& m);  // subtract
	hkVector4f m_col0, m_col1, m_col2;
};

class hkgpConvexHullImpl
{
public:
	static void translateInertia(const hkSimdFloat32& mass, const hkVector4f& oldcom, const hkVector4f& newcom, hkMatrix3f& inertia);
};

// src: PC_PDB_2019 0x14182ee10
void hkgpConvexHullImpl::translateInertia(const hkSimdFloat32& mass, const hkVector4f& oldcom, const hkVector4f& newcom, hkMatrix3f& inertia)
{
	hkMatrix3f b, q, a, w;
	a.setCrossSkewSymmetric(oldcom);
	b.setCrossSkewSymmetric(newcom);
	q.setMul(a, a);
	w.setMul(b, b);
	w.transpose();
	q.hkMatrix3f_sub(w);
	AccumulateScaledPackedVector3_14169cd60(reinterpret_cast<PackedVector314169cd60*>(&inertia), &mass.m_real, reinterpret_cast<const PackedVector314169cd60*>(&q));
}
}   // namespace f4m_14182ee10
