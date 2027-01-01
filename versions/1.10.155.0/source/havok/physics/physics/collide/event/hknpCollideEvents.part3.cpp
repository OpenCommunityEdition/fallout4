#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141739d50
// hknpManifoldProcessedEvent::printCommand   hknpcollideevents.cpp:58
namespace f4m_141739d60 {
// src: PC_PDB_2019 0x141739d60  hknpManifoldProcessedEvent::printCommand (Havok 2014.1, hknpEvents.cpp)

class hknpWorld;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
};

struct hkcdManifold4
{
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) hkReal m_distances[4];
    hkVector4f m_positions[4];
};

class hknpManifoldProcessedEvent
{
public:
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hkUint8 m_header[0x8];
    hknpBodyId m_bodyIds[2];
    hkUint8 m_pad10[0x30 - 0x10];
    hkcdManifold4 m_manifold;
};

void hknpManifoldProcessedEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "hknpManifoldProcessedEvent bodyIds=" << m_bodyIds[0].value() << "," << m_bodyIds[1].value() << " normal=" << m_manifold.m_normal;
    if (m_manifold.m_numPoints != -1)
    {
        for (int i = 0; i < m_manifold.m_numPoints; i++)
        {
            hkSimdFloat32 dist; dist.load<1>(&m_manifold.m_distances[i]);
            out << "\n\t\tpos=" << m_manifold.m_positions[i] << " dist=" << dist.getReal();
        }
    }
    else
    {
        out << "\n Reused Jacobian.";
    }
}
}   // namespace f4m_141739d60

// @f4 0x141739e70
// hknpTriggerEvent::printCommand   hknpcollideevents.cpp:79
namespace f4m_141739e80 {
extern char DAT_142c5aa80[];
extern char DAT_142dc2d30[];
extern char DAT_142dc2d48[];
extern char DAT_142dc2d58[];

struct TriggerEvent_141739e80
{
    uint8_t unk00[8];
    uint32_t enterId;
    uint32_t exitId;
    uint8_t unk10;
    uint8_t entered;
};

extern "C" void* hkOstream_op_shift_left(void* stream, const char* text);
extern "C" void* hkOstream_op_shift_left_2(void* stream, uint32_t value);

void hknpTriggerEvent_printCommand(TriggerEvent_141739e80* event, void* unused, void* stream)
{
    uint32_t exitId = event->exitId;
    uint32_t enterId = event->enterId;
    void* result = hkOstream_op_shift_left(stream, DAT_142dc2d30);
    result = hkOstream_op_shift_left_2(result, enterId);
    result = hkOstream_op_shift_left(result, DAT_142c5aa80);
    result = hkOstream_op_shift_left_2(result, exitId);
    if (event->entered == 0)
        hkOstream_op_shift_left(stream, DAT_142dc2d48);
    else
        hkOstream_op_shift_left(stream, DAT_142dc2d58);
}
}   // namespace f4m_141739e80
