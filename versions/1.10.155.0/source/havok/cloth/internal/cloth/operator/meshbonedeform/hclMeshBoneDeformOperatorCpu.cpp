#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ebbc30
// hclMeshBoneDeformOperator::hclMeshBoneDeformOperator   hclmeshbonedeformoperatorcpu.cpp:24
namespace f4m_141ebbc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0xc];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned int m34; // +0x34
    void* m38; // +0x38
    int m40; // +0x40
    unsigned int m44; // +0x44
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e88d48[];
void hkStringPtr_ctor(void*, int);
void hkStringPtr_op_assign(void*, const char*);

void* hclMeshBoneDeformOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    hkStringPtr_ctor(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 0x10;
    apArg1->m0 = DAT_142e88d48;
    apArg1->m34 = 0x80000000;
    apArg1->m28 = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m44 = 0x80000000;
    hkStringPtr_op_assign(&apArg1->m10, "Mesh Bone Deform");
    return apArg1;
}
}   // namespace f4m_141ebbc40

// @f4 0x141ebbcb0
// hclMeshBoneDeformOperator::spuElfsSupported   hclmeshbonedeformoperatorcpu.cpp:29
namespace f4m_141ebbcc0 {
class hclMeshBoneDeformOperator;

unsigned int hclMeshBoneDeformOperator_spuElfsSupported(const hclMeshBoneDeformOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141ebbcc0

// @f4 0x141ebbcc0
// hclMeshBoneDeformOperator::spuSupported   hclmeshbonedeformoperatorcpu.cpp:34
namespace f4m_141ebbcd0 {
struct Bool_141ebbcd0 {
    char value;
    Bool_141ebbcd0(bool b) : value(b) {}
};

struct Buffer_141ebbcd0 {
    char unused0[0x18];
    uint32_t vertices;
    char unused1c[0x14];
    uint32_t bones;
};

struct Context_141ebbcd0 {
    char unused0[0x30];
    Buffer_141ebbcd0** buffers;
};

struct hclMeshBoneDeformOperator_141ebbcd0 {
    char unused0[0x20];
    int bufferIndex;
    Bool_141ebbcd0 hclMeshBoneDeformOperator_spuSupported(const Context_141ebbcd0* context) const;
};

// src: RTTI (slot 4 of hclMeshBoneDeformOperator's vtable); the function's name is not known. Answers (as a one-byte
// boolean by value) whether the operator's buffer has at most 0x400 vertices and 0x400 bones.
Bool_141ebbcd0 hclMeshBoneDeformOperator_141ebbcd0::hclMeshBoneDeformOperator_spuSupported(const Context_141ebbcd0* context) const
{
    const Buffer_141ebbcd0* buffer = context->buffers[bufferIndex];
    if (buffer->vertices > 0x400) {
        return Bool_141ebbcd0(false);
    }
    return Bool_141ebbcd0(buffer->bones <= 0x400);
}
}   // namespace f4m_141ebbcd0

// @f4 0x141ebbd00
// hclMeshBoneDeformOperator::getBufferUsage   hclmeshbonedeformoperatorcpu.cpp:176
namespace f4m_141ebbd10 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);

void hclMeshBoneDeformOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBufferUsageTracker_flagTrianglesRead(auiArg1, apThis->u20);
	hclBufferUsageTracker_flagAllVerticesRead(auiArg1, apThis->u20, 0);
}
}   // namespace f4m_141ebbd10

// @f4 0x141ebbd40
// hclMeshBoneDeformOperator::getTransformSetUsage   hclmeshbonedeformoperatorcpu.cpp:183
namespace f4m_141ebbd50 {
template <class T, class Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

struct hclTransformSetUsage
{
    enum Component { COMPONENT_0 };
};

class hclClothData;

class hclTransformSetUsageTracker
{
public:
    void flagTransformWritten(unsigned int transformSetIndex, unsigned int transformIndex, hclTransformSetUsage::Component component);

    const hclClothData* m_clothData;
    char m_transformSetTransformUsage[0x10];
};

class hclOperator
{
public:
    virtual ~hclOperator();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void getTransformSetUsage(hclTransformSetUsageTracker& tracker) const;

    char pad08[0x18];
};

class hclMeshBoneDeformOperator : public hclOperator
{
public:
    struct TriangleBonePair { char pad[8]; };

    virtual void getTransformSetUsage(hclTransformSetUsageTracker& tracker) const;

    unsigned int m_inputBufferIdx;              // 0x20
    unsigned int m_outputTransformSetIdx;       // 0x24
    hkArray<TriangleBonePair, hkContainerHeapAllocator> m_triangleBonePairs;    // 0x28
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleBoneStartForBone; // 0x38
};

// src: PC_PDB_2019 0x141ebbd50
void hclMeshBoneDeformOperator::getTransformSetUsage(hclTransformSetUsageTracker& tracker) const
{
    const unsigned int numBones = m_triangleBoneStartForBone.getSize() - 1;
    for (unsigned int i = 0; i < numBones; i++)
    {
        const int numTriangles = m_triangleBoneStartForBone[i + 1] - m_triangleBoneStartForBone[i];
        if (numTriangles > 0)
            tracker.flagTransformWritten(m_outputTransformSetIdx, i, hclTransformSetUsage::COMPONENT_0);
    }
}
}   // namespace f4m_141ebbd50

// @f4 0x141ebc3d0
// hclMeshBoneDeformOperator::_buildTriangleTransforms   hclmeshbonedeformoperatorcpu.cpp:74
namespace f4m_141ebc3e0 {
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    __forceinline static hkMonitorStream& getInstance();
    __forceinline hkBool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* e) { m_end = e; }
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

__forceinline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

struct hclVectorBuffer
{
    hkVector4f* m_bufferStart;
    unsigned int m_stride;
    unsigned char m_type;
    unsigned int m_numElements;
};

struct hclTriangleBuffer
{
    const unsigned short* m_indices;
    unsigned int m_numTriangles;
    unsigned short m_format;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

class hclMeshBoneDeformOperator
{
private:
    void _buildTriangleTransforms(
        const hclBuffer& inputMesh,
        hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const;
};

// src: PC_PDB_2019 0x141ebc3e0
void hclMeshBoneDeformOperator::_buildTriangleTransforms(
    const hclBuffer& inputMesh,
    hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms) const
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtBuild Triangle Transforms";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclVectorBuffer& posBuf = inputMesh.m_positions;
    const hclTriangleBuffer& triBuf = inputMesh.m_triangles;
    const unsigned int numTriangles = triBuf.m_numTriangles;
    const hkVector4f* positions = posBuf.m_bufferStart;
    const unsigned short* indices = triBuf.m_indices;
    for (unsigned int i = 0; i < numTriangles; ++i)
    {
        const hkVector4f& v0 = positions[*indices++];
        const hkVector4f& v1 = positions[*indices++];
        const hkVector4f& v2 = positions[*indices++];
        hkMatrix4f& transform = triangleTransforms[i];
        hkVector4f center;
        center.setAdd(v0, v1);
        center.add(v2);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f edge0;
        edge0.setSub(v0, center);
        hkVector4f edge1;
        edge1.setSub(v1, center);
        hkVector4f normal;
        normal.setCross(edge0, edge1);
        transform.setCols(edge0, edge1, normal, center);
        transform.resetFourthRow();
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace f4m_141ebc3e0
