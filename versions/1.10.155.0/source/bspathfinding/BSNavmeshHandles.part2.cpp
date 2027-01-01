#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1425552e0
// BSNavmeshVertHandle::BSNavmeshVertHandle   bsnavmeshhandles.cpp:61
namespace f4m_1425552f0 {
extern "C" uint64_t BSNavmesh_QNavmeshInfo(uint64_t value);

struct Src_1425552f0 {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" Src_1425552f0* BSNavmeshVertHandle_ctor(Src_1425552f0* out, Src_1425552f0* in)
{
    out->unk00 = BSNavmesh_QNavmeshInfo(in->unk00);
    out->unk08 = in->unk08;
    return out;
}
}   // namespace f4m_1425552f0

// @f4 0x142555320
// BSNavmeshVertHandle::Print   bsnavmeshhandles.cpp:28
namespace f4m_142555330 {
extern "C" int BSsprintf_f(char* buffer, uint64_t size, const char* format, ...);
extern "C" const char DAT_143035ef0[];

struct FUN_142555330_Struct {
    uint32_t* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

extern "C" int BSNavmeshVertHandle_Print(FUN_142555330_Struct* self, char* buffer, uint32_t value)
{
    uint32_t* p = self->unk00;
    uint32_t nav;
    if (p != nullptr) {
        nav = *p;
    } else {
        nav = 0;
    }
    uint32_t vert = self->unk08;
    return BSsprintf_f(buffer, value, DAT_143035ef0, nav, vert);
}
}   // namespace f4m_142555330

// @f4 0x142555360
// BSNavmeshTriHandle::BSNavmeshTriHandle   bsnavmeshhandles.cpp:68
namespace f4m_142555370 {
extern "C" uint64_t BSNavmesh_QNavmeshInfo(uint64_t value);

struct Src_1425552f0 {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" Src_1425552f0* BSNavmeshTriHandle_ctor(Src_1425552f0* out, Src_1425552f0* in)
{
    out->unk00 = BSNavmesh_QNavmeshInfo(in->unk00);
    out->unk08 = in->unk08;
    return out;
}
}   // namespace f4m_142555370

// @f4 0x1425553a0
// BSNavmeshTriHandle::Print   bsnavmeshhandles.cpp:34
namespace f4m_1425553b0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct Location_1425553b0 {
    const uint32_t* navmesh;
    uint16_t triangle;
};

// Prints a navmesh triangle location as "(Nav <id>, Tri <index>)" into the buffer.
int BSNavmeshTriHandle_Print(const Location_1425553b0* location, char* buffer, uint32_t size)
{
    return FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u)", location->navmesh ? *location->navmesh : 0, location->triangle);
}
}   // namespace f4m_1425553b0

// @f4 0x1425553e0
// BSNavmeshEdgeHandle::BSNavmeshEdgeHandle   bsnavmeshhandles.cpp:75
namespace f4m_1425553f0 {
void* BSNavmesh_QNavmeshInfo(void* navmesh);

// Copies a navmesh location: the navmesh through BSNavmesh_QNavmeshInfo, the 16-bit index at +0x8 and the 32-bit value at +0x10.
char* BSNavmeshEdgeHandle_ctor(char* target, const char* source)
{
    *reinterpret_cast<void**>(target) = BSNavmesh_QNavmeshInfo(*reinterpret_cast<void* const*>(source));
    *reinterpret_cast<uint16_t*>(target + 8) = *reinterpret_cast<const uint16_t*>(source + 8);
    *reinterpret_cast<uint32_t*>(target + 0x10) = *reinterpret_cast<const uint32_t*>(source + 0x10);
    return target;
}
}   // namespace f4m_1425553f0

// @f4 0x142555420
// BSNavmeshEdgeHandle::Print   bsnavmeshhandles.cpp:40
namespace f4m_142555430 {
extern const char DAT_143035f20[];  // "(Nav 0x%08x, Tri %u, Edge %d)"

int BSsprintf_f(char* apBuffer, unsigned __int64 aiSize, char* apFormat, ...);  // BSsprintf(char*,unsigned __int64,char*,...)  // src: F4SE address library

struct BSNavmeshInfo {  // src: PDB 1.10.155
    unsigned int NavMeshID;
};

struct BSNavmeshTriHandle {  // src: PDB 1.10.155
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {  // src: PDB 1.10.155
    int iEdgeIndex;
    void BSNavmeshEdgeHandle_Print(char* apBuffer, unsigned int aiSize);  // BSNavmeshEdgeHandle::Print  // src: PDB 1.10.155
};

// BSNavmeshEdgeHandle::Print  // src: PDB 1.10.155
void BSNavmeshEdgeHandle::BSNavmeshEdgeHandle_Print(char* apBuffer, unsigned int aiSize)
{
    unsigned int navMeshID = pNavMeshInfo != nullptr ? pNavMeshInfo->NavMeshID : 0;
    char* buffer = apBuffer;
    unsigned int bufferSize = aiSize;
    BSsprintf_f(buffer, bufferSize, (char*)DAT_143035f20, navMeshID, usTriangle, iEdgeIndex);
}
}   // namespace f4m_142555430

// @f4 0x142555470
// BSNavmeshTriLocation::BSNavmeshTriLocation   bsnavmeshhandles.cpp:84
namespace f4m_142555480 {
extern "C" void* BSNavmesh_QNavmeshInfo(void* self);

struct Src_142555480 {
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Dst_142555480 {
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Dst_142555480* BSNavmeshTriLocation_ctor(Dst_142555480* dst, Src_142555480* src)
{
    dst->unk00 = BSNavmesh_QNavmeshInfo(src->unk00);
    dst->unk08 = src->unk08;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk18 = src->unk18;
    return dst;
}
}   // namespace f4m_142555480

// @f4 0x1425554c0
// BSNavmeshTriLocation::Print   bsnavmeshhandles.cpp:46
namespace f4m_1425554d0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct NavForm_1425554d0 { uint32_t formID; };

struct NavLoc_1425554d0
{
    NavForm_1425554d0* nav;  // 0x00
    uint16_t tri;            // 0x08
    char pad[6];
    float x;                 // 0x10
    float y;                 // 0x14
    float z;                 // 0x18

    void BSNavmeshTriLocation_Print(char* buffer, uint32_t size);
};

void NavLoc_1425554d0::BSNavmeshTriLocation_Print(char* buffer, uint32_t size)
{
    uint32_t id = nav ? nav->formID : 0;
    FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u, (%g, %g, %g)", id, tri, x, y, z);
}
}   // namespace f4m_1425554d0

// @f4 0x142555530
// BSNavmeshEdgeLocation::BSNavmeshEdgeLocation   bsnavmeshhandles.cpp:91
namespace f4m_142555540 {
void* BSNavmesh_QNavmeshInfo(void* source); // copies the shared data

// src: reasoned
struct Record_142555540
{
    Record_142555540(const Record_142555540& other);

    void*    shared; // 0x00
    uint16_t flags;  // 0x08
    uint8_t  unk0A[6];
    uint32_t a;      // 0x10
    uint32_t unk14;
    uint32_t b;      // 0x18
    uint32_t c;      // 0x1C
    uint32_t d;      // 0x20
};

// Copy constructor.
Record_142555540::Record_142555540(const Record_142555540& other)
{
    shared = BSNavmesh_QNavmeshInfo(other.shared);
    flags = other.flags;
    a = other.a;
    b = other.b;
    c = other.c;
    d = other.d;
}
}   // namespace f4m_142555540

// @f4 0x142555580
// BSNavmeshEdgeLocation::Print   bsnavmeshhandles.cpp:52
namespace f4m_142555590 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct NavMeshInfo {
    uint32_t formID;
};

struct NavMeshEdge {
    void BSNavmeshEdgeLocation_Print(char* buffer, uint32_t size);

    NavMeshInfo* navMesh;
    uint16_t triangle;
    uint8_t unk0a[6];
    int32_t edge;
    uint32_t unk14;
    float x;
    float y;
    float z;
};

// Formats the edge for debug output.
void NavMeshEdge::BSNavmeshEdgeLocation_Print(char* buffer, uint32_t size) {
    uint32_t navID = navMesh ? navMesh->formID : 0;
    FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u, Edge %d, (%g, %g, %g))", navID, triangle, edge, x, y, z);
}
}   // namespace f4m_142555590
