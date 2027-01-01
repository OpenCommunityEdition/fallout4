#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417399f0
// hknpReserved0Event::printCommand   hknpcollideevents.cpp:92
namespace f4m_141739a00 {
void hkOstream_op_shift_left(void*, const char*, void*);

void hknpReserved0Event_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_op_shift_left(apArg3, "Reserved", apArg3);
}
}   // namespace f4m_141739a00

// @f4 0x141739a10
// hknpReserved1Event::printCommand   hknpcollideevents.cpp:97
namespace f4m_141739a20 {
void hkOstream_op_shift_left(void*, const char*, void*);

void hknpReserved1Event_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_op_shift_left(apArg3, "Reserved", apArg3);
}
}   // namespace f4m_141739a20

// @f4 0x141739a30
// hknpReserved2Event::printCommand   hknpcollideevents.cpp:102
namespace f4m_141739a40 {
void hkOstream_op_shift_left(void*, const char*, void*);

void hknpReserved2Event_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_op_shift_left(apArg3, "Reserved", apArg3);
}
}   // namespace f4m_141739a40

// @f4 0x141739a50
// hknpReserved3Event::printCommand   hknpcollideevents.cpp:107
namespace f4m_141739a60 {
void hkOstream_op_shift_left(void*, const char*, void*);

void hknpReserved3Event_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_op_shift_left(apArg3, "Reserved", apArg3);
}
}   // namespace f4m_141739a60

// @f4 0x141739a70
// hknpManifoldStatusEvent::getStatusAsString   hknpcollideevents.cpp:29
namespace f4m_141739a80 {
extern void* text_f[];

// src: reasoned layout: a type byte at +0x18
struct Typed_141739a80 {
    char unk00[0x18];
    unsigned char type;  // 18
};

// src: reasoned; the global table entry for the object's type byte. Name unknown.
void* hknpManifoldStatusEvent_getStatusAsString(const Typed_141739a80* object)
{
    return text_f[object->type];
}
}   // namespace f4m_141739a80

// @f4 0x141739a90
// hknpManifoldStatusEvent::printCommand   hknpcollideevents.cpp:74
namespace f4m_141739aa0 {
extern "C" void* hknpManifoldStatusEvent_getStatusAsString(void* self);
extern "C" void* hkOstream_op_shift_left(void* self, const char* str);
extern "C" void* hkOstream_op_shift_left_2(void* self, uint32_t value);
extern "C" const char DAT_142c5aa80[];

struct Cls_141739aa0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void* hknpManifoldStatusEvent_printCommand(Cls_141739aa0* self, void* a2, void* a3)
{
    uint32_t v0c = self->unk0c;
    uint32_t v08 = self->unk08;
    void* rbx = hknpManifoldStatusEvent_getStatusAsString(self);
    void* r = hkOstream_op_shift_left(a3, "hknpManifoldStatusEvent ");
    r = hkOstream_op_shift_left(r, static_cast<const char*>(rbx));
    r = hkOstream_op_shift_left(r, " bodyIds=");
    r = hkOstream_op_shift_left_2(r, v08);
    r = hkOstream_op_shift_left(r, DAT_142c5aa80);
    return hkOstream_op_shift_left_2(r, v0c);
}
}   // namespace f4m_141739aa0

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
