#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142510180
// BSNavmeshBounds::~BSNavmeshBounds   bsnavmeshbounds.cpp:57
namespace f4m_142510190 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_142510190 {
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
};

extern "C" void BSNavmeshBounds_dtor(Cls_142510190* self)
{
    if (self->unk18 != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, self->unk18);
    }
    if (self->unk20 != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, self->unk20);
    }
}
}   // namespace f4m_142510190

// @f4 0x142510210
// BSNavmeshBounds::Read   bsnavmeshbounds.cpp:370
namespace f4m_142510220 {
class ScrapHeap {
public:
  void *Allocate(size_t, size_t);
  void Deallocate(void *);
};
class MemoryManager {
public:
  ScrapHeap *GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
inline MemoryManager &GetManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  return DAT_1438cc980;
}

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadFloat(float &) = 0;
  virtual void ReadDouble(double &) = 0;
  virtual void ReadSigned(int &) = 0;
  virtual void ReadUnsigned(unsigned &) = 0;
  virtual void ReadShort(short &) = 0;
  virtual void ReadUnsignedShort(unsigned short &) = 0;
};
class NiPoint3 {
public:
  float x, y, z;
  void Read(BSPathingStreamRead &stream) {
    stream.ReadFloat(x);
    stream.ReadFloat(y);
    stream.ReadFloat(z);
  }
};
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
    void Read(BSPathingStreamRead &stream) {
      stream.ReadUnsignedShort(indices[0]);
      stream.ReadUnsignedShort(indices[1]);
      stream.ReadUnsignedShort(indices[2]);
    }
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  void Read(BSPathingStreamRead &);
};

// src: PC_PDB_2019 0x142510220
void BSNavmeshBounds::Read(BSPathingStreamRead &arStream) {
  BoundingBoxMin.Read(arStream);
  BoundingBoxMax.Read(arStream);
  if (pTriangles) {
    GetManager().GetThreadScrapHeap()->Deallocate(pTriangles);
    pTriangles = 0;
  }
  if (pVertices) {
    GetManager().GetThreadScrapHeap()->Deallocate(pVertices);
    pVertices = 0;
  }
  unsigned uisize = 0;
  arStream.ReadUnsigned(uisize);
  uiNumTriangles = static_cast<unsigned short>(uisize);
  if (uiNumTriangles) {
    unsigned bytes = uiNumTriangles * unsigned(sizeof(*pTriangles));
    pTriangles = static_cast<NavMeshBoundsTriangle *>(
        GetManager().GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned short i = 0; i < uiNumTriangles; ++i)
      pTriangles[i].Read(arStream);
  }
  arStream.ReadUnsigned(uisize);
  uiNumVertices = static_cast<unsigned short>(uisize);
  if (uiNumVertices) {
    unsigned bytes = uiNumVertices * unsigned(sizeof(*pVertices));
    pVertices = static_cast<NiPoint3 *>(
        GetManager().GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned short i = 0; i < uiNumVertices; ++i)
      pVertices[i].Read(arStream);
  }
}
}   // namespace f4m_142510220

// @f4 0x142510480
// BSNavmeshBounds::Write   bsnavmeshbounds.cpp:415
namespace f4m_142510490 {
struct UInt16Triple_142510490 {
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
};

struct FloatTriple_142510490 {
    float unk00;
    float unk04;
    float unk08;
};

struct Source_142510490 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    UInt16Triple_142510490* entries16;
    FloatTriple_142510490* entriesFloat;
    uint16_t count16;
    uint16_t countFloat;
};

template <class T> struct Ref_142510490 { T* p; };

struct Writer_142510490 {
    virtual void unk00();
    virtual void WriteFloat(float value);
    virtual void unk10();
    virtual void unk18();
    virtual void WriteCount(uint16_t count);
    virtual void unk28();
    virtual void WriteUInt16(uint16_t value);
};

void BSNavmeshBounds_Write(const Source_142510490* source, Writer_142510490* writer)
{
    writer->WriteFloat(source->unk00);
    writer->WriteFloat(source->unk04);
    writer->WriteFloat(source->unk08);
    writer->WriteFloat(source->unk0c);
    writer->WriteFloat(source->unk10);
    writer->WriteFloat(source->unk14);

    writer->WriteCount(source->count16);
    for (uint16_t index = 0; index < source->count16; ++index) {
        Ref_142510490<const UInt16Triple_142510490> triples = { source->entries16 };
        writer->WriteUInt16(triples.p[index].unk00);
        writer->WriteUInt16(triples.p[index].unk02);
        writer->WriteUInt16(triples.p[index].unk04);
    }

    writer->WriteCount(source->countFloat);
    for (uint16_t index = 0; index < source->countFloat; ++index) {
        Ref_142510490<const FloatTriple_142510490> triples = { source->entriesFloat };
        writer->WriteFloat(triples.p[index].unk00);
        writer->WriteFloat(triples.p[index].unk04);
        writer->WriteFloat(triples.p[index].unk08);
    }
}
}   // namespace f4m_142510490

// @f4 0x1425105d0
// BSNavmeshBounds::Clear   bsnavmeshbounds.cpp:67
namespace f4m_1425105e0 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    unsigned int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned short m28; // +0x28
    unsigned short m2a; // +0x2a
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Deallocate(void*, void*);

void BSNavmeshBounds_Clear(Object* apArg1)
{
    apArg1->m0 = 0xff7fffff;
    apArg1->m4 = 0xff7fffff;
    (&apArg1->m8)[0] = 0xff7fffff;
    apArg1->mc = 0x7f7fffff;
    apArg1->m10 = 0x7f7fffff;
    (&apArg1->m14)[0] = 0x7f7fffff;
    if (apArg1->m18 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result2 = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
        ScrapHeap_Deallocate(result2, apArg1->m18);
        apArg1->m18 = 0;
    }
    apArg1->m28 = 0;
    if (apArg1->m20 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result5 = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
        ScrapHeap_Deallocate(result5, apArg1->m20);
        apArg1->m20 = 0;
    }
    apArg1->m2a = 0;
}
}   // namespace f4m_1425105e0

// @f4 0x142510be0
// BSNavmeshBounds::CopyTo   bsnavmeshbounds.cpp:223
namespace f4m_142510bf0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);
void* ScrapHeap_Allocate(ScrapHeap* heap, uint64_t size, uint32_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

struct ScrapBuffers_142510bf0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* firstData;
    void* secondData;
    uint16_t count;
    uint16_t secondCount;
};

static inline ScrapHeap* GetScrapHeap()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.GetThreadScrapHeap();
}

void BSNavmeshBounds_CopyTo(const ScrapBuffers_142510bf0* source, ScrapBuffers_142510bf0* dest)
{
    dest->unk00 = source->unk00;
    dest->unk04 = source->unk04;
    dest->unk08 = source->unk08;
    dest->unk0C = source->unk0C;
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;

    if (dest->secondData) {
        ScrapHeap_Deallocate(GetScrapHeap(), dest->secondData);
        dest->secondData = 0;
    }
    if (dest->firstData) {
        ScrapHeap_Deallocate(GetScrapHeap(), dest->firstData);
        dest->firstData = 0;
    }

    dest->count = source->count;
    if (source->count) {
        uint32_t size = source->count * 6;
        dest->firstData = ScrapHeap_Allocate(GetScrapHeap(), size, 8);
        memcpy_s(dest->firstData, size, source->firstData, size);
    }

    dest->secondCount = source->secondCount;
    if (source->secondCount) {
        uint32_t size = source->count * 12;
        dest->secondData = ScrapHeap_Allocate(GetScrapHeap(), size, 8);
        memcpy_s(dest->secondData, size, source->secondData, size);
    }
}
}   // namespace f4m_142510bf0

// @f4 0x142510d80
// BSNavmeshBounds::NavMeshBoundsTriangle::Read   bsnavmeshbounds.cpp:352
namespace f4m_142510d90 {
struct Stream_142510d90 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Transfer(void* value);
};

// Passes the record's three 16-bit values through the stream's seventh virtual function, one after the other.
void BSNavmeshBounds_NavMeshBoundsTriangle_Read(uint16_t* values, Stream_142510d90* stream)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
}
}   // namespace f4m_142510d90

// @f4 0x142510dd0
// BSNavmeshBounds::NavMeshBoundsTriangle::Write   bsnavmeshbounds.cpp:361
namespace f4m_142510de0 {
struct VTable_142510de0 {
    uint64_t unk_field_1[6];
    void (*func30)(void* self, uint16_t value);
};

struct Object_142510de0 {
    VTable_142510de0* vtable;
};

struct Source_142510de0 {
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
};

extern "C" void BSNavmeshBounds_NavMeshBoundsTriangle_Write(Source_142510de0* src, Object_142510de0* obj)
{
    VTable_142510de0* vt = obj->vtable;
    vt->func30(obj, src->unk00);
    vt = obj->vtable;
    vt->func30(obj, src->unk02);
    vt = obj->vtable;
    vt->func30(obj, src->unk04);
}
}   // namespace f4m_142510de0

// @f4 0x142510e20
// BSCompressedNavmeshBounds::BSCompressedNavmeshBounds   bsnavmeshbounds.cpp:1040
namespace f4m_142510e30 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vec3_142510e30
{
    float x, y, z;

    void Reset()
    {
        x = NiPoint3_ZERO;
        y = DAT_145c08da4;
        z = DAT_145c08da8;
    }
};

struct Bounds_142510e30
{
    Vec3_142510e30 min;     // 0x00
    Vec3_142510e30 max;     // 0x0c
    uint64_t a;             // 0x18
    uint64_t b;             // 0x20
    uint16_t flags;         // 0x28

    Bounds_142510e30* Init()
    {
        min.Reset();
        max.Reset();
        a = 0;
        b = 0;
        flags = 0;
        return this;
    }
};

Bounds_142510e30* BSCompressedNavmeshBounds_ctor(Bounds_142510e30* self)
{
    return self->Init();
}
}   // namespace f4m_142510e30

// @f4 0x142510e90
// BSCompressedNavmeshBounds::~BSCompressedNavmeshBounds   bsnavmeshbounds.cpp:1046
namespace f4m_142510ea0 {
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x18];
    void* m_pField18;  // 0x18
    void* m_pField20;  // 0x20
};

// src: reasoned name — frees the two owned blocks.
void BSCompressedNavmeshBounds_dtor(Self* self)
{
    MemoryManager* manager = (MemoryManager*)DAT_1438cc980;

    void* block = self->m_pField18;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    manager->Deallocate(block, false);

    void* second = self->m_pField20;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    manager->Deallocate(second, false);
}
}   // namespace f4m_142510ea0

// @f4 0x142510f20
// BSCompressedNavmeshBounds::FromBSNavmeshBounds   bsnavmeshbounds.cpp:1055
namespace f4m_142510f30 {
// src: PC_PDB_2019 0x142510f30 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and constant names, the constant's value, layouts)
// Private stand-ins until include/ has these types.

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// The main heap's instance buffer and init fence are the placeholders of Instance's statics.
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// The game's global array new over the memory manager.
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPoint) : x(kPoint.x), y(kPoint.y), z(kPoint.z) {}

    NiPoint3 operator-(const NiPoint3& kPoint) const
    {
        NiPoint3 kDifference(*this);
        kDifference -= kPoint;
        return kDifference;
    }

    NiPoint3& operator-=(const NiPoint3& kPoint)
    {
        x -= kPoint.x;
        y -= kPoint.y;
        z -= kPoint.z;
        return *this;
    }

    NiPoint3& operator=(const NiPoint3& kPoint)
    {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSNavmeshBounds
{
public:
    struct NavMeshBoundsTriangle
    {
        unsigned short Vertices[3];
    };

    NiPoint3 BoundingBoxMin;
    NiPoint3 BoundingBoxMax;
    NavMeshBoundsTriangle* pTriangles;
    NiPoint3* pVertices;
    unsigned short uiNumTriangles;
    unsigned short uiNumVertices;
};

class BSCompressedNavmeshBounds
{
public:
    struct NavMeshBoundsTriangle
    {
        unsigned char Vertices[3];
    };

    struct NavMeshBoundsVertex
    {
        unsigned char Coords[3];
    };

    void FromBSNavmeshBounds(const BSNavmeshBounds& arBounds);

    static const float fMaxCoordSC;

    NiPoint3 BoundingBoxMin;
    NiPoint3 BoundingBoxMax;
    NavMeshBoundsTriangle* pTriangles;
    NavMeshBoundsVertex* pVertices;
    unsigned char uiNumTriangles;
    unsigned char uiNumVertices;
};

const float BSCompressedNavmeshBounds::fMaxCoordSC = 250.0f;

// Packs navmesh bounds into bytes: the same box, at most 255 triangles with byte vertex indices, and at most 255
// vertices, each coordinate scaled from the box's minimum to 0..250 (fMaxCoordSC) along its axis.
void BSCompressedNavmeshBounds::FromBSNavmeshBounds(const BSNavmeshBounds& arBounds)
{
    BoundingBoxMin = arBounds.BoundingBoxMin;
    BoundingBoxMax = arBounds.BoundingBoxMax;

    if (arBounds.uiNumTriangles)
    {
        uiNumTriangles = (unsigned char)((255 < arBounds.uiNumTriangles) ? 255 : arBounds.uiNumTriangles);
        pTriangles = new NavMeshBoundsTriangle[uiNumTriangles];
        for (unsigned short i = 0; i < uiNumTriangles; ++i)
        {
            pTriangles[i].Vertices[0] = (unsigned char)arBounds.pTriangles[i].Vertices[0];
            pTriangles[i].Vertices[1] = (unsigned char)arBounds.pTriangles[i].Vertices[1];
            pTriangles[i].Vertices[2] = (unsigned char)arBounds.pTriangles[i].Vertices[2];
        }
    }

    if (arBounds.uiNumVertices)
    {
        uiNumVertices = (unsigned char)((255 < arBounds.uiNumVertices) ? 255 : arBounds.uiNumVertices);
        pVertices = new NavMeshBoundsVertex[uiNumVertices];

        NiPoint3 kSize = BoundingBoxMax - BoundingBoxMin;
        float fScaleX = (kSize.x >= 1.0f) ? fMaxCoordSC / kSize.x : fMaxCoordSC;
        float fScaleY = (kSize.y >= 1.0f) ? fMaxCoordSC / kSize.y : fMaxCoordSC;
        float fScaleZ = (kSize.z >= 1.0f) ? fMaxCoordSC / kSize.z : fMaxCoordSC;

        for (unsigned short i = 0; i < uiNumVertices; ++i)
        {
            const NiPoint3& kVertex = arBounds.pVertices[i];
            NavMeshBoundsVertex& kPacked = pVertices[i];
            kPacked.Coords[0] = (unsigned char)((kVertex.x - BoundingBoxMin.x) * fScaleX);
            kPacked.Coords[1] = (unsigned char)((kVertex.y - BoundingBoxMin.y) * fScaleY);
            kPacked.Coords[2] = (unsigned char)((kVertex.z - BoundingBoxMin.z) * fScaleZ);
        }
    }
}
}   // namespace f4m_142510f30

// @f4 0x142511170
// BSCompressedNavmeshBounds::ToBSNavmeshBounds   bsnavmeshbounds.cpp:1124
namespace f4m_142511180 {
struct Point3 {
  float x, y, z;
  Point3 &operator=(const Point3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct ByteTriple {
  unsigned char x, y, z;
};
struct Triangle {
  unsigned short a, b, c;
};
struct PackedMesh {
  Point3 minimum, maximum;
  const ByteTriple *triangles, *vertices;
  unsigned char triangleCount, vertexCount;
};
struct Mesh {
  Point3 minimum, maximum;
  Triangle *triangles;
  Point3 *vertices;
  unsigned short triangleCount, vertexCount;
};
struct Heap;
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern float BSCompressedNavmeshBounds_fInvMaxCoordSC;
extern void MemoryManager_UpdateInitState(HeapManager *, unsigned *);
extern Heap *MemoryManager_GetThreadScrapHeap(HeapManager *);
extern void *ScrapHeap_Allocate(Heap *, unsigned __int64, unsigned);

void BSCompressedNavmeshBounds_ToBSNavmeshBounds(const PackedMesh *packed, Mesh *mesh) {
  mesh->minimum = packed->minimum;
  mesh->maximum = packed->maximum;
  mesh->triangleCount = packed->triangleCount;
  if (packed->triangleCount > 0) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    mesh->triangles = static_cast<Triangle *>(
        ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980),
                      packed->triangleCount * sizeof(Triangle), 8));
    for (unsigned short i = 0; i < packed->triangleCount; ++i) {
      mesh->triangles[i].a = packed->triangles[i].x;
      mesh->triangles[i].b = packed->triangles[i].y;
      mesh->triangles[i].c = packed->triangles[i].z;
    }
  }
  mesh->vertexCount = packed->vertexCount;
  if (packed->vertexCount > 0) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    mesh->vertices = static_cast<Point3 *>(
        ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980),
                      packed->vertexCount * sizeof(Point3), 8));
    float width = packed->maximum.x - packed->minimum.x;
    float height = packed->maximum.y - packed->minimum.y;
    float depth = packed->maximum.z - packed->minimum.z;
    float xScale = width >= 1.f ? width * BSCompressedNavmeshBounds_fInvMaxCoordSC : BSCompressedNavmeshBounds_fInvMaxCoordSC;
    float yScale = height >= 1.f ? height * BSCompressedNavmeshBounds_fInvMaxCoordSC : BSCompressedNavmeshBounds_fInvMaxCoordSC;
    float zScale = depth >= 1.f ? depth * BSCompressedNavmeshBounds_fInvMaxCoordSC : BSCompressedNavmeshBounds_fInvMaxCoordSC;
    for (unsigned short i = 0; i < packed->vertexCount; ++i) {
      const ByteTriple &source = packed->vertices[i];
      Point3 &dest = mesh->vertices[i];
      dest.x = source.x * xScale + packed->minimum.x;
      dest.y = source.y * yScale + packed->minimum.y;
      dest.z = source.z * zScale + packed->minimum.z;
    }
  }
}
}   // namespace f4m_142511180

// @f4 0x1425113b0
// BSCompressedNavmeshBounds::CopyTo   bsnavmeshbounds.cpp:1191
namespace f4m_1425113c0 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t*, int*);

static inline void* AllocateArray_1425113c0(uint64_t size)
{
    if ((*reinterpret_cast<uint32_t*>(&DAT_1438cce00)) != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<uint64_t*>(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)), reinterpret_cast<int*>(reinterpret_cast<uint32_t*>(&DAT_1438cce00)));
    return (*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(size, 0, false);
}

struct Element_1425113c0 {
    uint8_t unk00; 
    uint8_t unk01; 
    uint8_t unk02; 

    static void* operator new[](size_t size) { return AllocateArray_1425113c0(size); }
};

struct CopyData_1425113c0 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint32_t unk10; 
    uint32_t unk14; 
    void* firstData; 
    void* secondData; 
    uint8_t firstCount; 
    uint8_t secondCount; 
};

void BSCompressedNavmeshBounds_CopyTo(CopyData_1425113c0* source, CopyData_1425113c0* dest)
{
    dest->unk00 = source->unk00;
    dest->unk04 = source->unk04;
    dest->unk08 = source->unk08;
    dest->unk0c = source->unk0c;
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;

    dest->firstCount = source->firstCount;
    if (source->firstCount != 0) {
        Element_1425113c0* first = new Element_1425113c0[source->firstCount];
        dest->firstData = first;
        memcpy_s(first, source->firstCount * sizeof(Element_1425113c0), source->firstData, source->firstCount * sizeof(Element_1425113c0));
    }

    dest->secondCount = source->secondCount;
    if (source->secondCount != 0) {
        Element_1425113c0* second = new Element_1425113c0[source->secondCount];
        dest->secondData = second;
        memcpy_s(second, source->secondCount * sizeof(Element_1425113c0), source->secondData, source->secondCount * sizeof(Element_1425113c0));
    }
}
}   // namespace f4m_1425113c0

// @f4 0x1425114f0
// EditorNavMeshBounds::EditorNavMeshBounds   bsnavmeshbounds.cpp:440
namespace f4m_142511500 {
extern "C" void BSTArrayBase_ctor(void* self);

struct FUN_142498a70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" FUN_142498a70_Struct* EditorNavMeshBounds_ctor(FUN_142498a70_Struct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x38);
    return self;
}
}   // namespace f4m_142511500

// @f4 0x1425115b0
// EditorNavMeshBounds::Clear   bsnavmeshbounds.cpp:452
namespace f4m_1425115c0 {
extern "C" {
    extern char DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    void BSTArrayBase_dtor(BSTArrayBase* base);
}

class ScrapHeap {
public:
    void Deallocate(void* ptr);
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        Clear();
        BSTArrayBase_dtor(this);
    }

    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }
};

struct EditorNavMeshBoundsVertex {
    uint64_t unk00[2];
    BSScrapArray<void*> unk10;
};

struct EditorNavMeshBoundsTriangle {
    uint64_t unk00;
};

class EditorNavMeshBounds {
public:
    void Clear();

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// src: PC_PDB_2019 0x1425115c0
void EditorNavMeshBounds::Clear() {
    const uint32_t vertexCount = Vertices.size;
    for (uint32_t i = 0; i < vertexCount; ++i) {
        EditorNavMeshBoundsVertex* vertex = Vertices[i];
        vertex->~EditorNavMeshBoundsVertex();
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(vertex);
    }
    Vertices.Clear();

    const uint32_t triangleCount = Triangles.size;
    for (uint32_t i = 0; i < triangleCount; ++i) {
        EditorNavMeshBoundsTriangle* triangle = Triangles[i];
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(triangle);
    }
    Triangles.Clear();
}
}   // namespace f4m_1425115c0

// @f4 0x142511800
// EditorNavMeshBounds::Simplify   bsnavmeshbounds.cpp:511
namespace f4m_142511810 {
class ScrapHeap {
public:
    void Deallocate(void* apMem) throw();
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*) throw();
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap() throw();
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(0), pData(0), uiCapacity(0) {}
    void Deallocate() throw();
    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayBase_MoveItems(BSTArrayBase* self, void* apBuffer, unsigned int auiDestIndex, unsigned int auiSrcIndex, unsigned int auiCount, unsigned int auiElemSize) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSScrapArray() { BSTArrayBase_ctor(&Base); }
    ~BSScrapArray() throw() {
        if (pData) {
            BSScrapArrayAllocator::Deallocate();
            Base.size = 0;
        }
        BSTArrayBase_dtor(&Base);
    }
    T* GetData() { return static_cast<T*>(pData); }
    T& operator[](uint32_t i) { return GetData()[i]; }
    uint32_t size() const { return Base.size; }
    void RemoveFast(const T& item) {
        uint32_t index = 0xFFFFFFFF;
        for (int32_t i = 0; (uint32_t)i < Base.size && index == 0xFFFFFFFF; ++i)
            if (GetData()[i] == item) index = i;
        T* data = GetData();
        uint32_t remaining = Base.size - index - 1;
        uint32_t moved = remaining < 1 ? remaining : 1;
        BSTArrayBase_MoveItems(&Base, data, index, Base.size - moved, moved, sizeof(T));
        --Base.size;
    }
    BSTArrayBase Base;
};

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex {
    float Position[4];
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

class EditorNavMeshBounds {
public:
    void Simplify();
private:
    bool IsOutsideVert(const EditorNavMeshBoundsVertex* apVertex) throw();
    void GetConnectedVerts(const EditorNavMeshBoundsVertex* apVertex, BSScrapArray<EditorNavMeshBoundsVertex*>* apAdjancentVerts) throw();
    float ComputeVertCollapseBoundsAreaDelta(const EditorNavMeshBoundsVertex* apVertToCollapse, const EditorNavMeshBoundsVertex* apVertToCollapseTo) const throw();
    void VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo) throw();

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// src: PC_PDB_2019 0x142511810
void EditorNavMeshBounds::Simplify() {
    bool bChanged;
    do {
        bChanged = false;
        for (uint32_t i = 0; i < Vertices.size(); ++i) {
            EditorNavMeshBoundsVertex* pVert = Vertices[i];
            if (IsOutsideVert(pVert)) continue;
            BSScrapArray<EditorNavMeshBoundsVertex*> AdjacentVerts;
            GetConnectedVerts(pVert, &AdjacentVerts);
            for (uint32_t j = 0; j < AdjacentVerts.size(); ++j) {
                if (ComputeVertCollapseBoundsAreaDelta(pVert, AdjacentVerts[j]) >= -1.0f) {
                    VertCollapse(pVert, AdjacentVerts[j]);
                    Vertices.RemoveFast(pVert);
                    pVert->~EditorNavMeshBoundsVertex();
                    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(pVert);
                    bChanged = true;
                    break;
                }
            }
        }
    } while (bChanged);
}
}   // namespace f4m_142511810

// @f4 0x142511ca0
// EditorNavMeshBounds::ToNavMeshBounds   bsnavmeshbounds.cpp:745
namespace f4m_142511cb0 {
class ScrapHeap { public: void* ScrapHeap_Allocate(size_t, unsigned); };
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
void ScrapHeap_Deallocate(ScrapHeap*, void*);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

inline ScrapHeap* GetScrapHeap() { return GetMemoryManager().GetThreadScrapHeap(); }

struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct EditorNavMeshBoundsVertex {
    NiPoint3 position;
    char connectivity[36];
    unsigned short index;
};
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* vertices[3];
};
class BSNavmeshBounds {
public:
    struct NavMeshBoundsTriangle { unsigned short indices[3]; };
    NiPoint3 BoundingBoxMin, BoundingBoxMax;
    NavMeshBoundsTriangle* pTriangles;
    NiPoint3* pVertices;
    unsigned short uiNumTriangles, uiNumVertices;
};
template<class T> struct BSScrapArray {
    ScrapHeap* heap;
    T* data;
    size_t capacity;
    BSTArrayBase count;
};
class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    void ToNavMeshBounds(BSNavmeshBounds* apBounds) const;
};

// src: PC_PDB_2019 0x142511cb0
void EditorNavMeshBounds::ToNavMeshBounds(BSNavmeshBounds* apBounds) const
{
    if (apBounds->pVertices) {
        ScrapHeap_Deallocate(GetScrapHeap(), apBounds->pVertices);
        apBounds->pVertices = 0;
    }
    if (apBounds->pTriangles) {
        ScrapHeap_Deallocate(GetScrapHeap(), apBounds->pTriangles);
        apBounds->pTriangles = 0;
    }
    if (!Vertices.count.size)
        return;
    apBounds->uiNumVertices = static_cast<unsigned short>(Vertices.count.size);
    const unsigned vertexCount = Vertices.count.size;
    MemoryManager& vertexMgr = GetMemoryManager();
    apBounds->pVertices = static_cast<NiPoint3*>(vertexMgr.GetThreadScrapHeap()->ScrapHeap_Allocate(vertexCount * sizeof(NiPoint3), 8));
    for (unsigned i = 0; i < Vertices.count.size; ++i) {
        apBounds->pVertices[i] = Vertices.data[i]->position;
        Vertices.data[i]->index = static_cast<unsigned short>(i);
    }
    if (!Triangles.count.size)
        return;
    apBounds->uiNumTriangles = static_cast<unsigned short>(Triangles.count.size);
    const unsigned triangleCount = Triangles.count.size;
    MemoryManager& triangleMgr = GetMemoryManager();
    apBounds->pTriangles = static_cast<BSNavmeshBounds::NavMeshBoundsTriangle*>(
        triangleMgr.GetThreadScrapHeap()->ScrapHeap_Allocate(triangleCount * sizeof(BSNavmeshBounds::NavMeshBoundsTriangle), 8));
    for (unsigned i = 0; i < Triangles.count.size; ++i) {
        BSNavmeshBounds::NavMeshBoundsTriangle& triangle = apBounds->pTriangles[i];
        triangle.indices[0] = Triangles.data[i]->vertices[0]->index;
        triangle.indices[1] = Triangles.data[i]->vertices[1]->index;
        triangle.indices[2] = Triangles.data[i]->vertices[2]->index;
    }
}
}   // namespace f4m_142511cb0

// @f4 0x142511eb0
// EditorNavMeshBounds::FromNavMesh   bsnavmeshbounds.cpp:666
namespace f4m_142511ec0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
    void Deallocate(void* apMemory);
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142511ec0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* ScrapAlloc(size_t auiSize, size_t auiAlignment);
    static void ScrapFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::ScrapAlloc(size_t auiSize, size_t auiAlignment)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.GetThreadScrapHeap()->Allocate(auiSize, auiAlignment);
}

inline void MemoryManager::ScrapFree(void* apMemory)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    DAT_1438cc980.GetThreadScrapHeap()->Deallocate(apMemory);
}

// A point.  src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3& operator=(const NiPoint3& aPt)
    {
        x = aPt.x;
        y = aPt.y;
        z = aPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

// A BSScrapArray<T*>.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
class Unknown142511ec0Array {
public:
    Unknown142511ec0Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown142511ec0Array()
    {
        Free();
        BSTArrayBase_dtor(&base);
    }

    T** Data() const { return static_cast<T**>(allocator.data); }

    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(T* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < base.size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = base.size - index - 1;
        if (count < moved) {
            moved = count;
        }
        base.MoveItems(Data(), index, base.size - moved, moved, sizeof(T*));
        --base.size;
    }

    void Add(T* const& item)
    {
        Unknown142511ec0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T*(item);
        }
    }

    bool SetSize(uint32_t auiSize)
    {
        if (auiSize == 0) {
            Clear();
        } else if (auiSize != base.size && auiSize > allocator.capacity) {
            bool allocated;
            if (allocator.capacity == 0) {
                allocated = allocator.Allocate(auiSize, sizeof(T*));
            } else {
                allocated = allocator.Reallocate(auiSize, base.size, 0, 0, sizeof(T*));
            }
            if (!allocated) {
                return false;
            }
        }
        base.size = auiSize;
        return true;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The vertices of the bounds, whose SetSize is not inlined.
class Unknown142511ec0VertexArray : public Unknown142511ec0Array<EditorNavMeshBoundsVertex> {
public:
    // BSTArray<EditorNavMeshBoundsVertex*,BSScrapArrayAllocator>::SetSize  src: f4decomp_symbols.json
    bool BSTArray_SetSize(uint32_t auiSize);
};

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 EditorNavMeshBoundsVertex
struct EditorNavMeshBoundsVertex {
    NiPoint3 Location;
    Unknown142511ec0Array<EditorNavMeshBoundsTriangle> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 EditorNavMeshBoundsTriangle
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// A vertex of a navmesh.  src: PC_PDB_2019 BSNavmeshVertex
struct BSNavmeshVertex {
    NiPoint3 Location;
};

// A triangle of a navmesh.  src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray<T, BSTArrayHeapAllocator>.
template <class T>
class Unknown142511ec0HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// A navmesh, up to its triangles.  src: PC_PDB_2019 BSNavmesh (layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    uint32_t uiRefCount;
    Unknown142511ec0HeapArray<BSNavmeshVertex> Vertices;
    Unknown142511ec0HeapArray<BSNavmeshTriangle> Triangles;
};

// The reference counting policy of BSTSmartPointer.  src: f4decomp_symbols.json (mangled name)
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: f4decomp_symbols.json (mangled name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// The editor's navmesh bounds.  src: PC_PDB_2019 EditorNavMeshBounds
class EditorNavMeshBounds {
public:
    void FromNavMesh(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& apMesh);

    Unknown142511ec0VertexArray Vertices;
    Unknown142511ec0Array<EditorNavMeshBoundsTriangle> Triangles;
};

// Builds the bounds from the vertices and triangles of a navmesh, linking every vertex to its triangles and dropping
// the vertices no triangle uses.
// src: PC_PDB_2019 0x142511ec0
void EditorNavMeshBounds::FromNavMesh(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& apMesh)
{
    uint32_t vertexCount = apMesh->Vertices.size;
    Vertices.BSTArray_SetSize(vertexCount);
    for (uint32_t i = 0; i < vertexCount; ++i) {
        EditorNavMeshBoundsVertex* vertex = new (MemoryManager::ScrapAlloc(sizeof(EditorNavMeshBoundsVertex), 8)) EditorNavMeshBoundsVertex;
        uint16_t index = static_cast<uint16_t>(i);
        vertex->Location = apMesh->Vertices[index].Location;
        vertex->iIndex = index;
        Vertices.Data()[i] = vertex;
    }
    uint32_t triangleCount = apMesh->Triangles.size;
    Triangles.SetSize(triangleCount);
    for (uint32_t i = 0; i < triangleCount; ++i) {
        EditorNavMeshBoundsTriangle* triangle = static_cast<EditorNavMeshBoundsTriangle*>(MemoryManager::ScrapAlloc(sizeof(EditorNavMeshBoundsTriangle), 8));
        uint16_t index = static_cast<uint16_t>(i);
        for (uint32_t j = 0; j < 3; ++j) {
            EditorNavMeshBoundsVertex* vertex = Vertices.Data()[apMesh->Triangles[index].Vertices[j]];
            triangle->Vertices[j] = vertex;
            if (vertex->Triangles.GetItemIndex(triangle) == 0xffffffff) {
                vertex->Triangles.Add(triangle);
            }
        }
        Triangles.Data()[i] = triangle;
    }
    for (uint32_t i = 0; i < Vertices.base.size; ++i) {
        EditorNavMeshBoundsVertex* vertex = Vertices.Data()[i];
        if (vertex->Triangles.base.size == 0) {
            vertex->Triangles.~Unknown142511ec0Array<EditorNavMeshBoundsTriangle>();
            MemoryManager::ScrapFree(vertex);
            Vertices.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace f4m_142511ec0

// @f4 0x142512840
// EditorNavMeshBounds::IsOutsideVert   bsnavmeshbounds.cpp:811
namespace f4m_142512850 {
// src: PC_PDB_2019 0x142512850

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

template <class T>
struct BSScrapArray {
    T operator[](unsigned int auiIndex) const { return m_pData[auiIndex]; }
    unsigned int GetSize() const { return m_uiSize; }

    char m_pad0[8];
    T* m_pData;
    char m_pad1[0x18 - 0x10];
    unsigned int m_uiSize;
};

struct EditorNavMeshBoundsVertex {
    NiPoint3 m_Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> m_Triangles;
    unsigned short m_iIndex;
    char m_pad0[0x34 - 0x32];
    unsigned int m_iEdgeCounter;
};

struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* m_pVertices[3];
};

class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> m_Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> m_Triangles;
};

bool EditorNavMeshBounds_IsOutsideVert(EditorNavMeshBounds* pThis, EditorNavMeshBoundsVertex const* apVertex)
{
    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        apVertex->m_Triangles[i]->m_pVertices[0]->m_iEdgeCounter = 0;
        apVertex->m_Triangles[i]->m_pVertices[1]->m_iEdgeCounter = 0;
        apVertex->m_Triangles[i]->m_pVertices[2]->m_iEdgeCounter = 0;
    }

    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        apVertex->m_Triangles[i]->m_pVertices[0]->m_iEdgeCounter++;
        apVertex->m_Triangles[i]->m_pVertices[1]->m_iEdgeCounter++;
        apVertex->m_Triangles[i]->m_pVertices[2]->m_iEdgeCounter++;
    }

    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        for (__int64 j = 0; j < 3; ++j)
        {
            if (apVertex->m_Triangles[i]->m_pVertices[j]->m_iEdgeCounter == 1)
                return true;
        }
    }

    return false;
}
}   // namespace f4m_142512850

// @f4 0x142512940
// EditorNavMeshBounds::GetAdjacentVerts   bsnavmeshbounds.cpp:836
namespace f4m_142512950 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142512950Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void clear()
    {
        if (data) {
            size = 0;
        }
    }

    uint32_t push_back(T value)
    {
        Unknown142512950Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

struct GraphNode;

// Up to three neighbours of a node.
struct NodeLinks {
    GraphNode* nodes[3];
};

struct GraphNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArrayHeapAllocator links;
    BSTArrayBase linkCount;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t mark;
};

void EditorNavMeshBounds_GetAdjacentVerts(void* owner, GraphNode* node, ScrapArray<GraphNode*>* result)
{
    if (!node || !result) {
        return;
    }
    result->clear();
    uint32_t count = node->linkCount.size;
    NodeLinks** links;
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                if (entry->nodes[j]) {
                    entry->nodes[j]->mark = 0;
                }
            }
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                if (entry->nodes[j]) {
                    ++entry->nodes[j]->mark;
                }
            }
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                GraphNode* other = entry->nodes[j];
                if (other && other->mark == 1 && other != node) {
                    result->push_back(other);
                }
            }
        }
    }
}
}   // namespace f4m_142512950

// @f4 0x142512b10
// EditorNavMeshBounds::GetConnectedVerts   bsnavmeshbounds.cpp:892
namespace f4m_142512b20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown142512b20Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142512b20Functor {
    const void* const* vtable;
    Unknown142512b20Allocator* allocator;
};

// A BSScrapArray of pointers.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
struct Unknown142512b20Array {
    T* Data() const { return static_cast<T*>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < base.size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown142512b20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }

    Unknown142512b20Allocator allocator;
    BSTArrayBase base;
};

struct EditorNavMeshBoundsTriangle;

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 (EditorNavMeshBoundsVertex)
struct EditorNavMeshBoundsVertex {
    float Location[3];
    Unknown142512b20Array<EditorNavMeshBoundsTriangle*> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 (EditorNavMeshBoundsTriangle)
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// The editor's navmesh bounds.  src: PC_PDB_2019 (EditorNavMeshBounds)
class EditorNavMeshBounds {
public:
    void EditorNavMeshBounds_GetConnectedVerts(const EditorNavMeshBoundsVertex* apVertex, Unknown142512b20Array<EditorNavMeshBoundsVertex*>* apAdjancentVerts);

    Unknown142512b20Array<EditorNavMeshBoundsVertex*> Vertices;
    Unknown142512b20Array<EditorNavMeshBoundsTriangle*> Triangles;
};

// Fills the array with the other vertices of every triangle using the vertex, each once.  src: PC_PDB_2019 0x142512b20
void EditorNavMeshBounds::EditorNavMeshBounds_GetConnectedVerts(const EditorNavMeshBoundsVertex* apVertex, Unknown142512b20Array<EditorNavMeshBoundsVertex*>* apAdjancentVerts)
{
    apAdjancentVerts->Clear();
    for (uint32_t i = 0; i < apVertex->Triangles.base.size; ++i) {
        for (int32_t j = 0; j < 3; ++j) {
            EditorNavMeshBoundsVertex* vertex = apVertex->Triangles.Data()[i]->Vertices[j];
            if (vertex != apVertex && apAdjancentVerts->GetItemIndex(vertex) == 0xffffffff) {
                apAdjancentVerts->Add(vertex);
            }
        }
    }
}
}   // namespace f4m_142512b20

// @f4 0x142512c40
// EditorNavMeshBounds::CanMakeTriangle   bsnavmeshbounds.cpp:912
namespace f4m_142512c50 {
// src: PC_PDB_2019 0x142512c50

struct NavMeshVertex;

struct NavMeshTrianglePtr {
    NavMeshVertex* v[3];

    bool HasVertex(NavMeshVertex* p) const {
        return v[0] == p || v[1] == p || v[2] == p;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* getData() { return (T*)data; }
    uint32_t getSize() const { return size; }
    T& operator[](uint32_t i) { return getData()[i]; }
};

class EditorNavMeshBounds;
extern bool EditorNavMeshBounds_CheckEdgeAgainstTriangle(EditorNavMeshBounds*, NavMeshVertex*, NavMeshVertex*, NavMeshTrianglePtr*);

class EditorNavMeshBounds {
public:
    uint8_t unk00[8];
    BSTArray<EditorNavMeshBounds*> children;
    uint8_t unk20[8];
    BSTArray<NavMeshTrianglePtr*> triangles;

    bool CanMakeTriangle(NavMeshVertex* apV1, NavMeshVertex* apV2, NavMeshVertex* apV3, EditorNavMeshBounds* apBounds);
};

bool EditorNavMeshBounds::CanMakeTriangle(NavMeshVertex* apV1, NavMeshVertex* apV2, NavMeshVertex* apV3, EditorNavMeshBounds* apBounds) {
    uint32_t n = triangles.getSize();
    for (uint32_t i = 0; i < n; ++i) {
        NavMeshTrianglePtr* tri = triangles[i];
        int32_t h1 = tri->HasVertex(apV1) ? 1 : 0;
        int32_t h2 = tri->HasVertex(apV2) ? 1 : 0;
        int32_t h3 = tri->HasVertex(apV3) ? 1 : 0;
        if (h1 + h2 + h3 == 3) {
            return false;
        }
        if (h1 != 1 || h3 != h1) {
            if (!EditorNavMeshBounds_CheckEdgeAgainstTriangle(this, apV1, apV3, tri)) {
                return false;
            }
        }
    }

    for (uint32_t i = 0; i < apBounds->children.getSize(); ++i) {
        if (apBounds->children[i]) {
            for (uint32_t j = 0; j < apBounds->children[i]->triangles.getSize(); ++j) {
                if (!EditorNavMeshBounds_CheckEdgeAgainstTriangle(this, apV1, apV3, apBounds->children[i]->triangles[j])) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_142512c50

// @f4 0x142513060
// EditorNavMeshBounds::RemoveTriangle   bsnavmeshbounds.cpp:785
namespace f4m_142513070 {
// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct EditorNavMeshBoundsTriangle;

// src: PC_PDB_2019 (EditorNavMeshBoundsVertex; the triangles that use the vertex are listed at 0x10)
struct EditorNavMeshBoundsVertex
{
    char cVertexData[0x10];                                   // 0x00 (not used here)
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;     // 0x10
};

// src: PC_PDB_2019 (EditorNavMeshBoundsTriangle, 24 bytes)
struct EditorNavMeshBoundsTriangle
{
    EditorNavMeshBoundsVertex* Vertices[3];
};

// src: PC_PDB_2019 (EditorNavMeshBounds, 64 bytes)
class EditorNavMeshBounds
{
private:
    void RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle);

public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;        // 0x00
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;     // 0x20
};

// Unlinks a triangle from its three vertices and from the bounds.
// src: PC_PDB_2019 0x142513070
void EditorNavMeshBounds::RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle)
{
    for (unsigned int i = 0; i < 3; ++i)
        apTriangle->Vertices[i]->Triangles.RemoveFast(apTriangle->Vertices[i]->Triangles.Find(apTriangle));
    Triangles.RemoveFast(Triangles.Find(apTriangle));
}
}   // namespace f4m_142513070

// @f4 0x1425131a0
// EditorNavMeshBounds::RemoveVertex   bsnavmeshbounds.cpp:802
namespace f4m_1425131b0 {
struct PointerSet {
    void EditorNavMeshBounds_RemoveVertex(void* value);

    void* vtable;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the value by moving the last element into its slot.
void PointerSet::EditorNavMeshBounds_RemoveVertex(void* value) {
    uint32_t size = base.size;
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i) {
        if (index != 0xffffffff) {
            break;
        }
        if (static_cast<void**>(allocator.data)[i] == value) {
            index = i;
        }
    }
    uint32_t tail = size - index - 1;
    uint32_t count = tail < 1 ? tail : 1;
    base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
    --base.size;
}
}   // namespace f4m_1425131b0

// @f4 0x142513230
// EditorNavMeshBounds::AddNewTri   bsnavmeshbounds.cpp:1000
namespace f4m_142513240 {
class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* object, uint32_t* state);
};

template <class T>
class BSScrapArray {
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(allocator.data)[index]) T(item);
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }

    float x;
    float y;
    float z;
};

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex {
    NiPoint3 Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

struct EditorNavMeshBoundsTriangle {
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(size, 8);
    }

    EditorNavMeshBoundsVertex* Vertices[3];
};

class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;

private:
    EditorNavMeshBoundsTriangle* AddNewTri(EditorNavMeshBoundsVertex* apVert1, EditorNavMeshBoundsVertex* apVert2, EditorNavMeshBoundsVertex* apVert3);
};

// src: PC_PDB_2019 0x142513240
EditorNavMeshBoundsTriangle* EditorNavMeshBounds::AddNewTri(EditorNavMeshBoundsVertex* apVert1, EditorNavMeshBoundsVertex* apVert2, EditorNavMeshBoundsVertex* apVert3)
{
    EditorNavMeshBoundsTriangle* pTri = new EditorNavMeshBoundsTriangle;
    // Keep the corners in a fixed winding order.
    NiPoint3 kEdge1 = apVert1->Location - apVert2->Location;
    NiPoint3 kEdge2 = apVert3->Location - apVert2->Location;
    if (kEdge1.y * kEdge2.x - kEdge1.x * kEdge2.y >= 0.0f) {
        pTri->Vertices[0] = apVert1;
        pTri->Vertices[1] = apVert2;
        pTri->Vertices[2] = apVert3;
    } else {
        pTri->Vertices[0] = apVert3;
        pTri->Vertices[1] = apVert2;
        pTri->Vertices[2] = apVert1;
    }
    apVert1->Triangles.Add(pTri);
    apVert2->Triangles.Add(pTri);
    apVert3->Triangles.Add(pTri);
    Triangles.Add(pTri);
    return pTri;
}
}   // namespace f4m_142513240

// @f4 0x142513460
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::CopyTo<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_142513470 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown142513470Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown142513470Functor {
    const void* const* vtable;
    Unknown142513470Allocator* allocator;
};

class Unknown142513470Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown142513470Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize_2(Unknown142513470Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown142513470Iterator {
public:
    explicit Unknown142513470Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown142513470Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown142513470Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown142513470Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown142513470Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown142513470Iterator<void*>(first);
    }
    Unknown142513470Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown142513470Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown142513470Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown142513470Array& other) const;

    Unknown142513470Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown142513470Array::CopyTo(Unknown142513470Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_SetSize_2(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown142513470Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_142513470

// @f4 0x1425135e0
// Find<EditorNavMeshBoundsTriangle *,ArrayEqualFunctor<EditorNavMeshBoundsTriangle *,EditorNavMeshBoundsTriangle *>,BSScrapArrayAllocator,EditorNavMeshBoundsTriangle *>   bstarrayalg.h:197
namespace f4m_1425135f0 {
// Find<EditorNavMeshBoundsTriangle *, ArrayEqualFunctor<EditorNavMeshBoundsTriangle *, EditorNavMeshBoundsTriangle *>, BSScrapArrayAllocator, EditorNavMeshBoundsTriangle *>  // src: PDB 1.10.155

struct EditorNavMeshBoundsTriangle;  // src: PDB 1.10.155

// Layout of BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>.  // src: PDB 1.10.155
struct NavBoundsArray {
    void* pScrapHeap;                       // 0x00
    EditorNavMeshBoundsTriangle** pBuffer;  // 0x08
    uint32_t uiAllocSize;                   // 0x10
    uint32_t pad14;                         // 0x14
    uint32_t iSize;                         // 0x18
};

int Find_f(const NavBoundsArray* arArray,
                  EditorNavMeshBoundsTriangle* const* arValue,
                  unsigned int aiStartIndex,
                  const void* arFunctor)
{
    unsigned int iSize = arArray->iSize;
    int result = -1;
    __int64 byteOffset = aiStartIndex;
    if (aiStartIndex < iSize)
    {
        byteOffset += byteOffset * 7;   // scale the start index to a byte offset
        do
        {
            if (result != -1)
                break;
            if (*(EditorNavMeshBoundsTriangle* const*)((char*)arArray->pBuffer + byteOffset) == *arValue)
                result = aiStartIndex;
            ++aiStartIndex;
            byteOffset += 8;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace f4m_1425135f0

// @f4 0x142513630
// Find<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator,EditorNavMeshBoundsTriangle *>   bstarrayalg.h:220
namespace f4m_142513640 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_142513640

// @f4 0x142513680
// Find<EditorNavMeshBoundsVertex *,ArrayEqualFunctor<EditorNavMeshBoundsVertex *,EditorNavMeshBoundsVertex *>,BSScrapArrayAllocator,EditorNavMeshBoundsVertex *>   bstarrayalg.h:197
namespace f4m_142513690 {
int32_t Find_3(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_142513690

// @f4 0x1425136d0
// Find<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator,EditorNavMeshBoundsVertex *>   bstarrayalg.h:220
namespace f4m_1425136e0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_4(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1425136e0

// @f4 0x142513720
// BSPathingStreamRead::Read<BSNavmeshBounds::NavMeshBoundsTriangle>   bspathingstream.h:122
namespace f4m_142513730 {
class Stream_142513730
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Read(uint16_t* value);     // 0x30

    bool BSPathingStreamRead_Read(uint16_t* values);
};

bool Stream_142513730::BSPathingStreamRead_Read(uint16_t* values)
{
    Read(values);
    Read(values + 1);
    Read(values + 2);
    return true;
}
}   // namespace f4m_142513730

// @f4 0x142513760
// BSPathingStreamWrite::Write<BSNavmeshBounds::NavMeshBoundsTriangle>   bspathingstream.h:215
namespace f4m_142513770 {
struct Stream_142513770 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
};

// Writes the three 16-bit values to the stream (its seventh virtual function); answers true.
bool BSPathingStreamWrite_Write(Stream_142513770* stream, const uint16_t* values)
{
    stream->WriteUInt16(values[0]);
    stream->WriteUInt16(values[1]);
    stream->WriteUInt16(values[2]);
    return true;
}
}   // namespace f4m_142513770

// @f4 0x1425137a0
// BSScrapArray<EditorNavMeshBoundsTriangle *>::BSScrapArray<EditorNavMeshBoundsTriangle *>   bsscraparray.inl:23
namespace f4m_1425137b0 {
struct InitializedOwner1425137b0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner1425137b0* BSScrapArray_ctor(InitializedOwner1425137b0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_1425137b0

// @f4 0x1425137d0
// BSScrapArray<EditorNavMeshBoundsVertex *>::BSScrapArray<EditorNavMeshBoundsVertex *>   bsscraparray.inl:23
namespace f4m_1425137e0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_ctor_2(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1425137e0

// @f4 0x142513800
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_142513810 {
struct InitializedOwner142513810 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142513810* BSTArray_ctor(InitializedOwner142513810* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142513810

// @f4 0x142513830
// BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>::BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_142513840 {
struct InitializedOwner142513840 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner142513840* BSTArray_ctor_2(InitializedOwner142513840* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_142513840

// @f4 0x142513870
// EditorNavMeshBoundsVertex::EditorNavMeshBoundsVertex
namespace f4m_142513880 {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Clears the two pointers at +0x10 and the 32-bit value at +0x20, then constructs the array at +0x28; returns the object.
char* EditorNavMeshBoundsVertex_ctor(char* object)
{
    *reinterpret_cast<void**>(object + 0x10) = 0;
    *reinterpret_cast<void**>(object + 0x18) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x20) = 0;
    BSTArrayBase_ctor(object + 0x28);
    return object;
}
}   // namespace f4m_142513880

// @f4 0x1425138a0
// BSScrapArray<EditorNavMeshBoundsTriangle *>::~BSScrapArray<EditorNavMeshBoundsTriangle *>
namespace f4m_1425138b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1425138b0

// @f4 0x1425138d0
// BSScrapArray<EditorNavMeshBoundsVertex *>::~BSScrapArray<EditorNavMeshBoundsVertex *>
namespace f4m_1425138e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1425138e0

// @f4 0x142513900
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::~BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142513910 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142513910

// @f4 0x142513930
// BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>::~BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142513940 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142513940

// @f4 0x142513970
// EditorNavMeshBoundsVertex::~EditorNavMeshBoundsVertex
namespace f4m_142513980 {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class BSScrapArrayAllocator {
public:
    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct ScrapArrayOwner10 {
    char unk00[0x10];
    ScrapArrayParts array;  // 10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // frees the scrap block
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void EditorNavMeshBoundsVertex_dtor(ScrapArrayOwner10* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_142513980

// @f4 0x142513a40
// EditorNavMeshBoundsVertex::`scalar deleting destructor'
namespace f4m_142513a50 {
// src: PC_PDB_2019 0x142513a50
// BSPathfinding/BSNavmeshBounds.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex
{
    NiPoint3 Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    unsigned short iIndex;
    unsigned int iEdgeCounter;
};

// EditorNavMeshBoundsVertex::`scalar deleting destructor'
void* EditorNavMeshBoundsVertex_scalar_deleting_destructor(EditorNavMeshBoundsVertex* p, unsigned int uiFlags)
{
    p->EditorNavMeshBoundsVertex::~EditorNavMeshBoundsVertex();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_142513a50

// @f4 0x142513ac0
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_142513ad0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_142513ad0

// @f4 0x142513b20
// BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_142513b30 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_2(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_142513b30

// @f4 0x142513b80
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142513b90 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_142513b90

// @f4 0x142513bc0
// BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142513bd0 {
struct EditorNavMeshBoundsVertex;  // EditorNavMeshBoundsVertex
class ScrapHeap;

// BSTArray<EditorNavMeshBoundsVertex*, BSScrapArrayAllocator>
struct EditorNavMeshBoundsVertexPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EditorNavMeshBoundsVertexPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EditorNavMeshBoundsVertex*));
}
}   // namespace f4m_142513bd0

// @f4 0x142513c10
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142513c20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142513c20

// @f4 0x142513c40
// BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142513c50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142513c50

// @f4 0x142513cd0
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142513ce0 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void BSTArray_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_142513ce0

// @f4 0x142513d00
// BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142513d10 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void BSTArray_MoveItems_2(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_142513d10

// @f4 0x142513d40
// BSPathingStream::Trait<BSNavmeshBounds::NavMeshBoundsTriangle>::Read   bspathingstream.h:69
namespace f4m_142513d50 {
struct Stream_142513d50 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Transfer(void* value);
};

// Passes the three 16-bit values through the stream's seventh virtual function; answers true.
bool BSPathingStream_Trait_Read(Stream_142513d50* stream, uint16_t* values)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
    return true;
}
}   // namespace f4m_142513d50

// @f4 0x142513d80
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_142513d90 {
void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_142513d90

// @f4 0x142513de0
// BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_142513df0 {
// BSTArray_RemoveFast_2: removes a_count pointers at a_index without preserving order: fills the gap
// with elements taken from the end of the array.

struct UnorderedPointerList
{
    void BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count);

    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void UnorderedPointerList::BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count)
{
    uint32_t size = base.size;
    uint32_t tail = size - a_index - a_count;
    uint32_t moveCount = tail < a_count ? tail : a_count;
    base.MoveItems(allocator.data, a_index, size - moveCount, moveCount, 8);
    base.size -= a_count;
}
}   // namespace f4m_142513df0

// @f4 0x142513e40
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142513e50 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_142513e50

// @f4 0x142513e80
// BSTArray<EditorNavMeshBoundsTriangle *,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_142513e90 {
struct EditorNavMeshBoundsTriangle;  // EditorNavMeshBoundsTriangle
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<EditorNavMeshBoundsTriangle*, BSScrapArrayAllocator>
struct EditorNavMeshBoundsTrianglePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool EditorNavMeshBoundsTrianglePtrArrayScrap::SetSize(uint32_t newSize)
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
            result = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(EditorNavMeshBoundsTriangle*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(EditorNavMeshBoundsTriangle*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_142513e90

// @f4 0x142513f10
// BSTArray<EditorNavMeshBoundsVertex *,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_142513f20 {
// An array of 8-byte items preceded by one pointer-sized member.
struct PointerArray
{
    void* header;                // 0x00
    BSTArrayHeapAllocator heap;  // 0x08
    BSTArrayBase base;           // 0x18
};

bool BSScrapArrayAllocator_Allocate(PointerArray* array, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(PointerArray* array, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// Sets the item count, growing the storage when the new count does not fit.
bool BSTArray_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0)
    {
        if (array->heap.data)
        {
            array->base.size = 0;
        }
    }
    else if (count == array->base.size)
    {
        ok = true;
    }
    else if (count > array->heap.capacity)
    {
        if (array->heap.capacity == 0)
        {
            ok = BSScrapArrayAllocator_Allocate(array, count, 8);
        }
        else
        {
            ok = BSScrapArrayAllocator_Reallocate(array, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok)
    {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_142513f20
