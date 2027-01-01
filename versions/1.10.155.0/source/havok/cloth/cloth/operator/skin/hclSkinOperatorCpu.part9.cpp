#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e36a50
// hclSkinOperator::hclSkinOperator   hclskinoperatorcpu.cpp:24
namespace f4m_141e36a60 {
// src: PC_PDB_2019 0x141e36a60 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142e858f8[];
extern uint8_t DAT_142e8c9d8[];
extern uint8_t DAT_142e9bed0[];
uint8_t* hkStringPtr_ctor(uint8_t*, uint8_t*);
uint8_t* hkStringPtr_op_assign(uint8_t*, uint8_t*);

uint64_t hclSkinOperator_ctor(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e858f8;
    hkStringPtr_ctor((a0 + 0x10), 0);
    *(uint32_t*)(a0 + 0x18) = 8;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e8c9d8;
    ((uint16_t*)((uint8_t*)(a0 + 0x2c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(a0 + 0x2c))[0] = (uint16_t)0x0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x28) = 0;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x38) = 0;
    ((uint16_t*)((uint8_t*)(a0 + 0x3c) + 2))[0] = (uint16_t)0x8000; ((uint16_t*)(a0 + 0x3c))[0] = (uint16_t)0x0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x4c) = 0x80000000u;
    *(uint64_t*)(a0 + 0x50) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x58) = 0;
    ((uint16_t*)(a0 + 0x5c))[0] = (uint16_t)0x0; ((uint16_t*)((uint8_t*)(a0 + 0x5c) + 2))[0] = (uint16_t)0x8000;
    *(uint64_t*)(a0 + 0x64) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x6c) = 0;
    hkStringPtr_op_assign((a0 + 0x10), DAT_142e9bed0);
    *(uint32_t*)(a0 + 0x60) = 0x1010101;
    return (uint64_t)a0;
}
}   // namespace f4m_141e36a60

// @f4 0x141e36c40
// hclSkinOperator::getBufferUsage   hclskinoperatorcpu.cpp:252
namespace f4m_141e36c50 {
struct hclBufferUsage {
    enum Component : int { POSITION, NORMAL, TANGENT, BITANGENT };
};

class hclBufferUsageTracker {
public:
    void flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);
    void flagVertexWritten(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);
};

class hclOperator : public hkReferencedObject {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const = 0;

private:
    hkStringPtr m_name;
    unsigned int m_type;
    unsigned int m_operatorID;
};

class hclSkinOperator : public hclOperator {
public:
    virtual void getBufferUsage(hclBufferUsageTracker&) const;

private:
    struct BoneInfluence {
        hkUint16 m_boneIndex;
        hkUint16 m_weight;
    };

    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<hkUint16> m_boneInfluenceStartPerVertex;
    hkArray<hkUint16> m_transformSubset;
    hkArray<hkMatrix4f> m_inverseBindPose;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBitangents;
    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    unsigned int m_transformSetIndex;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
};

// src: PC_PDB_2019 0x141e36c50
void hclSkinOperator::getBufferUsage(hclBufferUsageTracker& tracker) const
{
    for (hkUint16 vertex = m_startVertex; vertex < m_endVertex + 1; ++vertex) {
        const hkLong offset = static_cast<hkLong>(vertex) - m_startVertex;
        const hkUint16* influenceStarts = m_boneInfluenceStartPerVertex.begin();
        const int influenceCount = influenceStarts[offset + 1] - influenceStarts[offset];
        if (influenceCount == 0)
            continue;
        if (m_skinPositions) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::POSITION);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::POSITION);
        }
        if (m_skinNormals) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::NORMAL);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::NORMAL);
        }
        if (m_skinTangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::TANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::TANGENT);
        }
        if (m_skinBitangents) {
            tracker.flagVertexRead(m_inputBufferIdx, vertex, hclBufferUsage::BITANGENT);
            tracker.flagVertexWritten(m_outputBufferIdx, vertex, hclBufferUsage::BITANGENT);
        }
    }
}
}   // namespace f4m_141e36c50

// @f4 0x141e4eae0
// hclSkinOperator::executeCpu<DualQuaternionSkinning>   hclskinoperatorcpu.cpp:111
namespace f4m_141e4eaf0 {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern char DAT_142c630d0[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned (Havok Cloth operator base, 32 bytes)
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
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

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class DualQuaternionSkinning;

void hclBuffer_op_assign(hclBuffer* buffer, hclBuffer const& other);
void skinBatch_f(hclSkinningParameters& parameters);
void skinBatch_2(hclSkinningParameters& parameters);
void skinBatch_3(hclSkinningParameters& parameters);
void skinBatch_4(hclSkinningParameters& parameters);
void skinBatch_5(hclSkinningParameters& parameters);
void skinBatch_6(hclSkinningParameters& parameters);
void skinBatch_7(hclSkinningParameters& parameters);
void skinBatch_8(hclSkinningParameters& parameters);
void skinBatch_9(hclSkinningParameters& parameters);
void skinBatch_10(hclSkinningParameters& parameters);
void skinBatch_11(hclSkinningParameters& parameters);
void skinBatch_12(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4eaf0
template <>
void hclSkinOperator::executeCpu<DualQuaternionSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        hclBuffer_op_assign(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        hclBuffer_op_assign(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                skinBatch_f(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                skinBatch_2(parameters);
            }
            else
            {
                skinBatch_3(parameters);
            }
        }
        else
        {
            skinBatch_4(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                skinBatch_5(parameters);
            }
            else
            {
                skinBatch_6(parameters);
            }
        }
        else
        {
            skinBatch_7(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                skinBatch_8(parameters);
            }
            else
            {
                skinBatch_9(parameters);
            }
        }
        else
        {
            skinBatch_10(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            skinBatch_11(parameters);
        }
        else
        {
            skinBatch_12(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace f4m_141e4eaf0

// @f4 0x141e4ee80
// hclSkinOperator::executeCpu<LinearBlendSkinning>   hclskinoperatorcpu.cpp:111
namespace f4m_141e4ee90 {
extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream TLS slot
extern char DAT_142c630d0[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned (Havok Cloth operator base, 32 bytes)
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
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

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class LinearBlendSkinning;

void hclBuffer_op_assign(hclBuffer* buffer, hclBuffer const& other);
void skinBatch_13(hclSkinningParameters& parameters);
void skinBatch_14(hclSkinningParameters& parameters);
void skinBatch_15(hclSkinningParameters& parameters);
void skinBatch_16(hclSkinningParameters& parameters);
void skinBatch_17(hclSkinningParameters& parameters);
void skinBatch_18(hclSkinningParameters& parameters);
void skinBatch_19(hclSkinningParameters& parameters);
void skinBatch_20(hclSkinningParameters& parameters);
void skinBatch_21(hclSkinningParameters& parameters);
void skinBatch_22(hclSkinningParameters& parameters);
void skinBatch_23(hclSkinningParameters& parameters);
void skinBatch_24(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4ee90
template <>
void hclSkinOperator::executeCpu<LinearBlendSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        hclBuffer_op_assign(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        hclBuffer_op_assign(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                skinBatch_13(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                skinBatch_14(parameters);
            }
            else
            {
                skinBatch_15(parameters);
            }
        }
        else
        {
            skinBatch_16(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                skinBatch_17(parameters);
            }
            else
            {
                skinBatch_18(parameters);
            }
        }
        else
        {
            skinBatch_19(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                skinBatch_20(parameters);
            }
            else
            {
                skinBatch_21(parameters);
            }
        }
        else
        {
            skinBatch_22(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            skinBatch_23(parameters);
        }
        else
        {
            skinBatch_24(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace f4m_141e4ee90

// @f4 0x141e50aa0
// DualQuaternionSkinning::skinVertex<FloatSkinOutput,FloatSkinOutput,FloatSkinOutput,EmptySkinInputOutput>   hclskinoperator.cxx:417
namespace f4m_141e50ab0 {
// src: PC_PDB_2019 0x141e50ab0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_vectorfConstants DAT_142cbef40
extern "C" { extern const hkQuadFloat32 DAT_142e9bf00; }

class hclOperator : public hkReferencedObject
{
public:
	virtual void execute(class hclClothInstance*) const = 0;
	virtual void executeCpu(class hclBuffer&) const = 0;
	virtual void getUsedBuffers(void*) const = 0;
	virtual void getUsedTransformSets(void*) const = 0;
	virtual hkBool spuSupported(const class hclClothInstance*) const = 0;
	hkStringPtr m_name;
	hkEnum<int, unsigned int> m_type;
};

class hclSkinOperator : public hclOperator
{
public:
	struct BoneInfluence
	{
		hkUint8 m_boneIndex;
		hkUint8 m_weight;
	};
};

struct hclDualQuaternion
{
	hkVector4f m_nondual;
	hkVector4f m_dual;
};

class SimdSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf& q, hkVector4f& vOut)
	{
		hkVector4f uv;
		uv.setCross(q.m_vec, vIn);
		uv.addMul(vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		*static_cast<hkVector4f*>(ptr) = vec;
	}
};

class FloatSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf& q, hkVector4f& vOut)
	{
		hkVector4f uv;
		uv.setCross(q.m_vec, vIn);
		uv.addMul(vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		vec.store<3, HK_IO_BYTE_ALIGNED>(static_cast<hkReal*>(ptr));
	}
};

class EmptySkinInputOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
	static __forceinline void storeBlend(void*, const hkVector4f&) {}
};

class DualQuaternionSkinning
{
public:
	template<class PosOut, class NormOut, class TanOut, class BitanOut>
	static void skinVertex(
		const hkUint16& numEntries,
		const hclSkinOperator::BoneInfluence* __restrict& influences,
		const void* __restrict bones,
		const hkVector4f& posIn,
		const hkVector4f& normIn,
		const hkVector4f& tanIn,
		const hkVector4f& bitanIn,
		void* __restrict posOut,
		void* __restrict normOut,
		void* __restrict tanOut,
		void* __restrict bitanOut);
};

template<class PosOut, class NormOut, class TanOut, class BitanOut>
void DualQuaternionSkinning::skinVertex(
	const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& influences,
	const void* __restrict bones, const hkVector4f& posIn, const hkVector4f& normIn,
	const hkVector4f& tanIn, const hkVector4f& bitanIn, void* __restrict posOut,
	void* __restrict normOut, void* __restrict tanOut, void* __restrict bitanOut)
{
	const hkSimdFloat32 inv255 = hkSimdFloat32::convert(DAT_142e9bf00);
	const hclDualQuaternion* dqBones = static_cast<const hclDualQuaternion*>(bones);
	hkVector4f nondual; nondual.setZero(); hkVector4f dual; dual.setZero();
	switch (numEntries) {
	case 1: nondual = dqBones[influences->m_boneIndex].m_nondual; dual = dqBones[influences->m_boneIndex].m_dual; influences++; break;
	case 2: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); w0.mul(inv255); w1.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 3: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); nondual.addMul(dq2.m_nondual, w2); dual.addMul(dq2.m_dual, w2); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 4: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; const hclDualQuaternion& dq3 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf3 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); hkVector4f w3; w3.setAll(hkFloat32(inf3->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); w3.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); nondual.addMul(dq2.m_nondual, w2); nondual.addMul(dq3.m_nondual, w3); hkVector4f d0; d0.setMul(dq0.m_dual, w0); dual.setAddMul(d0, dq1.m_dual, w1); dual.addMul(dq2.m_dual, w2); dual.addMul(dq3.m_dual, w3); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	}
	hkQuaternionf q; q.m_vec = nondual; hkVector4f& nondual2 = q.m_vec; hkVector4f& dual2 = dual;
	hkVector4f posT, normT, tanT, bitanT;
	PosOut::transformDirection(posIn, q, posT); NormOut::transformDirection(normIn, q, normT);
	TanOut::transformDirection(tanIn, q, tanT); BitanOut::transformDirection(bitanIn, q, bitanT);
	hkVector4f t; t.setCross(nondual2, dual2); t.subMul(nondual2, dual2.getComponent(3)); t.addMul(dual2, nondual2.getComponent(3));
	posT.addMul(t, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	PosOut::storeBlend(posOut, posT); NormOut::storeBlend(normOut, normT); TanOut::storeBlend(tanOut, tanT); BitanOut::storeBlend(bitanOut, bitanT);
}
template void DualQuaternionSkinning::skinVertex<FloatSkinOutput, FloatSkinOutput, FloatSkinOutput, EmptySkinInputOutput>(
	const hkUint16&, const hclSkinOperator::BoneInfluence* __restrict&, const void* __restrict,
	const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&,
	void* __restrict, void* __restrict, void* __restrict, void* __restrict);
}   // namespace f4m_141e50ab0

// @f4 0x141e5a9f0
// DualQuaternionSkinning::skinVertex<SimdSkinOutput,SimdSkinOutput,FloatSkinOutput,EmptySkinInputOutput>   hclskinoperator.cxx:417
namespace f4m_141e5aa00 {
// src: PC_PDB_2019 0x141e5aa00
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define g_vectorfConstants DAT_142cbef40
extern "C" { extern const hkQuadFloat32 DAT_142e9bf00; }

class hclOperator : public hkReferencedObject
{
public:
	virtual void execute(class hclClothInstance*) const = 0;
	virtual void executeCpu(class hclBuffer&) const = 0;
	virtual void getUsedBuffers(void*) const = 0;
	virtual void getUsedTransformSets(void*) const = 0;
	virtual hkBool spuSupported(const class hclClothInstance*) const = 0;
	hkStringPtr m_name;
	hkEnum<int, unsigned int> m_type;
};

class hclSkinOperator : public hclOperator
{
public:
	struct BoneInfluence
	{
		hkUint8 m_boneIndex;
		hkUint8 m_weight;
	};
};

struct hclDualQuaternion
{
	hkVector4f m_nondual;
	hkVector4f m_dual;
};

class SimdSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf q, hkVector4f& vOut)
	{
		hkVector4f qxv; qxv.setCross(q.m_vec, vIn);
		hkVector4f uv; uv.setAddMul(qxv, vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		*static_cast<hkVector4f*>(ptr) = vec;
	}
};

class FloatSkinOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f& vIn, const hkQuaternionf& q, hkVector4f& vOut)
	{
		hkVector4f qxv; qxv.setCross(q.m_vec, vIn);
		hkVector4f uv; uv.setAddMul(qxv, vIn, q.m_vec.getComponent(3));
		hkVector4f uuv;
		uuv.setCross(q.m_vec, uv);
		vOut.setAddMul(vIn, uuv, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	}
	static __forceinline void storeBlend(void* ptr, const hkVector4f& vec)
	{
		vec.store<3, HK_IO_BYTE_ALIGNED>(static_cast<hkReal*>(ptr));
	}
};

class EmptySkinInputOutput
{
public:
	static __forceinline void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
	static __forceinline void storeBlend(void*, const hkVector4f&) {}
};

class DualQuaternionSkinning
{
public:
	template<class PosOut, class NormOut, class TanOut, class BitanOut>
	static void skinVertex(
		const hkUint16& numEntries,
		const hclSkinOperator::BoneInfluence* __restrict& influences,
		const void* __restrict bones,
		const hkVector4f& posIn,
		const hkVector4f& normIn,
		const hkVector4f& tanIn,
		const hkVector4f& bitanIn,
		void* __restrict posOut,
		void* __restrict normOut,
		void* __restrict tanOut,
		void* __restrict bitanOut);
};

template<class PosOut, class NormOut, class TanOut, class BitanOut>
void DualQuaternionSkinning::skinVertex(
	const hkUint16& numEntries, const hclSkinOperator::BoneInfluence* __restrict& influences,
	const void* __restrict bones, const hkVector4f& posIn, const hkVector4f& normIn,
	const hkVector4f& tanIn, const hkVector4f& bitanIn, void* __restrict posOut,
	void* __restrict normOut, void* __restrict tanOut, void* __restrict bitanOut)
{
	const hkSimdFloat32 inv255 = hkSimdFloat32::convert(DAT_142e9bf00);
	const hclDualQuaternion* dqBones = static_cast<const hclDualQuaternion*>(bones);
	hkVector4f nondual; nondual.setZero(); hkVector4f dual; dual.setZero();
	switch (numEntries) {
	case 1: nondual = dqBones[influences->m_boneIndex].m_nondual; dual = dqBones[influences->m_boneIndex].m_dual; influences++; break;
	case 2: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); w0.mul(inv255); w1.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 3: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); hkVector4f d0; d0.setMul(dq0.m_dual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); dual.setAddMul(d0, dq1.m_dual, w1); nondual.addMul(dq2.m_nondual, w2); dual.addMul(dq2.m_dual, w2); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	case 4: { const hclDualQuaternion& dq0 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf0 = influences++; const hclDualQuaternion& dq1 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf1 = influences++; const hclDualQuaternion& dq2 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf2 = influences++; const hclDualQuaternion& dq3 = dqBones[influences->m_boneIndex]; const hclSkinOperator::BoneInfluence* inf3 = influences++; hkVector4f w0; w0.setAll(hkFloat32(inf0->m_weight)); hkVector4f w1; w1.setAll(hkFloat32(inf1->m_weight)); hkVector4f w2; w2.setAll(hkFloat32(inf2->m_weight)); hkVector4f w3; w3.setAll(hkFloat32(inf3->m_weight)); w0.mul(inv255); w1.mul(inv255); w2.mul(inv255); w3.mul(inv255); hkVector4f n0; n0.setMul(dq0.m_nondual, w0); nondual.setAddMul(n0, dq1.m_nondual, w1); nondual.addMul(dq2.m_nondual, w2); nondual.addMul(dq3.m_nondual, w3); hkVector4f d0; d0.setMul(dq0.m_dual, w0); dual.setAddMul(d0, dq1.m_dual, w1); dual.addMul(dq2.m_dual, w2); dual.addMul(dq3.m_dual, w3); const hkSimdFloat32 invLen = nondual.lengthInverse<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(); nondual.mul(invLen); dual.mul(invLen); break; }
	}
	hkQuaternionf q; q.m_vec = nondual; hkVector4f& nondual2 = q.m_vec; hkVector4f& dual2 = dual;
	hkVector4f posT, normT, tanT, bitanT;
	PosOut::transformDirection(posIn, q, posT); NormOut::transformDirection(normIn, q, normT);
	TanOut::transformDirection(tanIn, q, tanT); BitanOut::transformDirection(bitanIn, q, bitanT);
	hkVector4f t; t.setCross(nondual2, dual2); t.subMul(nondual2, dual2.getComponent(3)); t.addMul(dual2, nondual2.getComponent(3));
	posT.addMul(t, hkSimdFloat32::getConstant<HK_QUADREAL_2>());
	PosOut::storeBlend(posOut, posT); NormOut::storeBlend(normOut, normT); TanOut::storeBlend(tanOut, tanT); BitanOut::storeBlend(bitanOut, bitanT);
}
template void DualQuaternionSkinning::skinVertex<SimdSkinOutput, SimdSkinOutput, FloatSkinOutput, EmptySkinInputOutput>(
	const hkUint16&, const hclSkinOperator::BoneInfluence* __restrict&, const void* __restrict,
	const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&,
	void* __restrict, void* __restrict, void* __restrict, void* __restrict);
}   // namespace f4m_141e5aa00

// @f4 0x141e5ee20
// hclSkinningParameters::hclSkinningParameters
namespace f4m_141e5ee30 {
struct Member20
{
	char data[0x110];
};

struct Member130
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
	Member130 k130;
};
void hclBuffer_ctor(void* apThis);

Object* hclSkinningParameters_ctor(Object* apThis)
{
	hclBuffer_ctor(&apThis->k20);
	hclBuffer_ctor(&apThis->k130);
	return apThis;
}
}   // namespace f4m_141e5ee30

// @f4 0x141e5f040
// hclSkinningParameters::~hclSkinningParameters
namespace f4m_141e5f050 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x20 and +0x130.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    First first;
    char unknown021[0x10f];
    Second second;

    void hclSkinningParameters_dtor();
};

void hclBuffer_dtor(Second* second);
void hclBuffer_dtor(First* first);

// Tears the members down, last first.
void Owner::hclSkinningParameters_dtor()
{
    hclBuffer_dtor(&second);
    hclBuffer_dtor(&first);
}
}   // namespace f4m_141e5f050
