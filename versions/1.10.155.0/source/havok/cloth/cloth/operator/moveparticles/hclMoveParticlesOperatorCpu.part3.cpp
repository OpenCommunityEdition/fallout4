#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141eb1ad0
// hclMoveParticlesOperator::hclMoveParticlesOperator   hclmoveparticlesoperatorcpu.cpp:28
namespace f4m_141eb1ae0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e89188[];
void hkStringPtr_ctor(void*, int);
void hkStringPtr_op_assign(void*, const char*);

void* hclMoveParticlesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    hkStringPtr_ctor(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 0xb;
    apArg1->m0 = DAT_142e89188;
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    hkStringPtr_op_assign(&apArg1->m10, "Move Some Particles");
    return apArg1;
}
}   // namespace f4m_141eb1ae0

// @f4 0x141eb1b40
// hclMoveParticlesOperator::spuElfsSupported   hclmoveparticlesoperatorcpu.cpp:140
namespace f4m_141eb1b50 {
class hclMoveParticlesOperator;

unsigned int hclMoveParticlesOperator_spuElfsSupported(const hclMoveParticlesOperator*)
{
    return 1u;
}
}   // namespace f4m_141eb1b50

// @f4 0x141eb1b50
// hclMoveParticlesOperator::spuSupported   hclmoveparticlesoperatorcpu.cpp:146
namespace f4m_141eb1b60 {
struct Bool_141eb1b60 {
    char value;
    Bool_141eb1b60(bool b) : value(b) {}
};

struct Buffer_141eb1b60 {
    char unused0[0x20];
    int count;
};

struct Context_141eb1b60 {
    char unused0[0x20];
    Buffer_141eb1b60** buffers;
};

struct hclMoveParticlesOperator_141eb1b60 {
    char unused0[0x30];
    int bufferIndex;
    Bool_141eb1b60 hclMoveParticlesOperator_spuSupported(const Context_141eb1b60* context) const;
};

// src: RTTI (slot 4 of hclMoveParticlesOperator's vtable); the function's name is not known. Answers (as a one-byte
// boolean by value) whether the operator's buffer has at most 0x400 particles.
Bool_141eb1b60 hclMoveParticlesOperator_141eb1b60::hclMoveParticlesOperator_spuSupported(const Context_141eb1b60* context) const
{
    if (context->buffers[bufferIndex]->count > 0x400) {
        return Bool_141eb1b60(false);
    }
    return Bool_141eb1b60(true);
}
}   // namespace f4m_141eb1b60

// @f4 0x141eb1b80
// hclMoveParticlesOperator::getBufferUsage   hclmoveparticlesoperatorcpu.cpp:161
namespace f4m_141eb1b90 {
struct ClothBufferUsage_141eb1b90;

struct ClothParticleMapping_141eb1b90 {
    uint16_t particleIndex;
    uint16_t otherIndex;
};

struct hclMoveParticlesOperator {
    char unknown0[0x20];
    const ClothParticleMapping_141eb1b90* mappings;
    int mappingCount;
    char unknown1[8];
    uint32_t bufferIndex;

    void hclMoveParticlesOperator_getBufferUsage(ClothBufferUsage_141eb1b90* usage);
};

void hclBufferUsageTracker_flagVertexRead(ClothBufferUsage_141eb1b90* usage, uint32_t bufferIndex,
                   int particleIndex, int category);

void hclMoveParticlesOperator::hclMoveParticlesOperator_getBufferUsage(ClothBufferUsage_141eb1b90* usage)
{
    for (int i = 0; i < mappingCount; ++i) {
        hclBufferUsageTracker_flagVertexRead(usage, bufferIndex, mappings[i].particleIndex, 0);
    }
}
}   // namespace f4m_141eb1b90

// @f4 0x141eb1bf0
// hclMoveParticlesOperator::getTransformSetUsage   hclmoveparticlesoperatorcpu.cpp:170
namespace f4m_141eb1c00 {
class hclMoveParticlesOperator;

// src: RTTI (slot 8 of hclMoveParticlesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclMoveParticlesOperator_getTransformSetUsage(hclMoveParticlesOperator* object)
{
}
}   // namespace f4m_141eb1c00

// @f4 0x141eb1c00
// hclMoveParticlesOperator::executeCpu   hclmoveparticlesoperatorcpu.cpp:33
namespace f4m_141eb1c10 {
void hclMoveParticlesOperator_execute_simd(void* first, void* second, const char* record);
void hclMoveParticlesOperator_execute_float(void* first, void* second, const char* record);

// Dispatches on bit 0 of the record's flags (+0x20): hclMoveParticlesOperator_execute_simd when it is set, hclMoveParticlesOperator_execute_float otherwise.
void hclMoveParticlesOperator_executeCpu(void* first, void* second, const char* record)
{
    if (record[0x20] & 1) {
        hclMoveParticlesOperator_execute_simd(first, second, record);
    } else {
        hclMoveParticlesOperator_execute_float(first, second, record);
    }
}
}   // namespace f4m_141eb1c10

// @f4 0x141eb1e00
// hclMoveParticlesOperator::_execute_float   hclmoveparticlesoperatorcpu.cpp:51
namespace f4m_141eb1e10 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);
extern "C" unsigned long hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];
extern "C" const char DAT_142e9c298[];

class hkMonitorStream
{
public:
    struct TimerEntry // name guessed
    {
        const char* uiUnknown00; // meaning unknown
        hkUint32 uiUnknown08; // meaning unknown
    };

    TimerEntry* uiUnknown00; // meaning unknown
    TimerEntry* uiUnknown08; // meaning unknown
    TimerEntry* uiUnknown10; // meaning unknown
    TimerEntry* uiUnknown18; // meaning unknown
};

struct hclVectorBuffer
{
    const char* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint8 uiUnknown0C; // meaning unknown
    hkUint32 uiUnknown10; // meaning unknown
};

struct hclTriangleBuffer
{
    const void* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint16 uiUnknown0C; // meaning unknown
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
};

class hclSimClothData : public hkReferencedObject
{
public:
    struct OverridableSimulationInfo
    {
        hkVector4f uiUnknown00; // meaning unknown
        float uiUnknown10; // meaning unknown
    };

    struct ParticleData;
    OverridableSimulationInfo uiUnknown10; // meaning unknown
    hkStringPtr uiUnknown30; // meaning unknown
    hkArray<ParticleData> uiUnknown38; // meaning unknown
    hkArray<hkUint16> uiUnknown48; // meaning unknown
};

class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
};

class hclOperator : public hkReferencedObject
{
    hkStringPtr uiUnknown10; // meaning unknown
    hkUint32 uiUnknown18; // meaning unknown
};

class hclMoveParticlesOperator : public hclOperator
{
    struct VertexParticlePair
    {
        hkUint16 uiUnknown00; // meaning unknown
        hkUint16 uiUnknown02; // meaning unknown
    };
    hkArray<VertexParticlePair> m_vertexParticlePairs;

protected:
    void _execute_float(hclSimClothInstance* simClothInstance, const hclBuffer& referenceMesh) const;
};

// src: PC_PDB_2019 0x141eb1e10
void hclMoveParticlesOperator::_execute_float(hclSimClothInstance* simClothInstance, const hclBuffer& referenceMesh) const
{
    hkMonitorStream* monitor = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    hkMonitorStream::TimerEntry* cursor = monitor->uiUnknown08;
    if (cursor < monitor->uiUnknown18)
    {
        cursor->uiUnknown00 = DAT_142e9c298;
        cursor->uiUnknown08 = static_cast<hkUint32>(__rdtsc());
        monitor->uiUnknown08 = cursor + 1;
    }

    const hkMatrix4f& transform = referenceMesh.m_worldFromMesh;
    const hkArray<VertexParticlePair>& pairs = m_vertexParticlePairs;
    hkArray<hkVector4f>& previous = simClothInstance->m_particlePositionsPrevious;
    const hclVectorBuffer& positions = referenceMesh.m_positions;
    if (simClothInstance->m_simClothData->uiUnknown48.getSize() == 0)
    {
        for (int i = 0; i < pairs.getSize(); ++i)
        {
            const VertexParticlePair& pair = pairs[i];
            const int offset = pair.uiUnknown00 * positions.uiUnknown0C;
            const float* src = reinterpret_cast<const float*>(positions.uiUnknown00 + offset);
            hkVector4f result;
            result.load<4, HK_IO_BYTE_ALIGNED>(src);
            transform.transformPosition(result, result);
            simClothInstance->m_particlePositions[pair.uiUnknown02] = result;
            previous[pair.uiUnknown02] = result;
        }
    }
    else
    {
        for (int i = 0; i < pairs.getSize(); ++i)
        {
            const VertexParticlePair& pair = pairs[i];
            const int offset = pair.uiUnknown00 * positions.uiUnknown0C;
            const float* src = reinterpret_cast<const float*>(positions.uiUnknown00 + offset);
            hkVector4f result;
            result.load<4, HK_IO_BYTE_ALIGNED>(src);
            transform.transformPosition(result, result);
            previous[pair.uiUnknown02] = simClothInstance->m_particlePositions[pair.uiUnknown02];
            simClothInstance->m_particlePositions[pair.uiUnknown02] = result;
        }
    }
    monitor = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    cursor = monitor->uiUnknown08;
    if (cursor < monitor->uiUnknown18)
    {
        cursor->uiUnknown00 = DAT_142c630d0;
        cursor->uiUnknown08 = static_cast<hkUint32>(__rdtsc());
        monitor->uiUnknown08 = cursor + 1;
    }
}
}   // namespace f4m_141eb1e10
