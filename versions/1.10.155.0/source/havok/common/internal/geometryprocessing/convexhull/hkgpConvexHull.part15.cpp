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
