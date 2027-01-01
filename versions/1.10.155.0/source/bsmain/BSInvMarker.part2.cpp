#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141cfc910
// BSInvMarker::LoadBinary   bsinvmarker.cpp:75
namespace f4m_141cfc920 {
// Byte source the stream reads from: slot 5 reads a block, position at 0x08.
class StreamReader_141cfc920 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream_141cfc920 {
public:
    uint64_t unk000[115];
    StreamReader_141cfc920* reader;     // 0x398
};

static inline void ReadBytes_141cfc920(Stream_141cfc920* stream, void* buffer, uint64_t size)
{
    StreamReader_141cfc920* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

struct Object_141cfc920 {
    uint8_t unk00[0x18];
    float unk18;
    uint16_t unk1c;
    uint16_t unk1e;
    uint16_t unk20;
};

extern float DAT_142c48d60;

struct Payload_141cfc920 {
    float value;
    uint16_t first;
    uint16_t second;
    uint16_t third;

    Payload_141cfc920() : value(DAT_142c48d60), first(0), second(0), third(0) {}
};

void NiExtraData_LoadBinary(Object_141cfc920* self, Stream_141cfc920* stream);

void BSInvMarker_LoadBinary(Object_141cfc920* self, Stream_141cfc920* stream)
{
    NiExtraData_LoadBinary(self, stream);
    Payload_141cfc920 payload;
    ReadBytes_141cfc920(stream, &payload.first, 2);
    ReadBytes_141cfc920(stream, &payload.second, 2);
    ReadBytes_141cfc920(stream, &payload.third, 2);
    ReadBytes_141cfc920(stream, &payload.value, 4);
    self->unk18 = payload.value;
    self->unk1c = payload.first;
    self->unk1e = payload.second;
    self->unk20 = payload.third;
}
}   // namespace f4m_141cfc920

// @f4 0x141cfca70
// BSInvMarker::CreateObject   bsinvmarker.cpp:134
namespace f4m_141cfca80 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint8_t QEmptyString_2_destroy_empty;
extern uint8_t BSInvMarker_TagS;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Marker_141cfca80
{
    const void* const* vtable;  
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint16_t unk20;             
};

void NiExtraData_ctor(Marker_141cfca80* marker);
extern const void* const DAT_142e34088[];
void NiExtraData_SetName(Marker_141cfca80* marker, const void* arg);

struct Object_141cfca80
{
    const char* value;  
};

extern Object_141cfca80 DAT_1458d4170;
void BSFixedString_ctor(Object_141cfca80* str, const char* value);
void atexit_f(const void* obj);

Marker_141cfca80* BSInvMarker_CreateObject()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Marker_141cfca80* marker = (Marker_141cfca80*)MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, 0);
    if (marker)
    {
        NiExtraData_ctor(marker);
        marker->vtable = DAT_142e34088;
        marker->unk20 = 0;
        marker->unk18 = 0x3f800000;
        NiExtraData_SetName(marker, &BSInvMarker_TagS);
    }
    else
    {
        marker = 0;
    }

    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    NiExtraData_SetName(marker, &DAT_1458d4170);
    return marker;
}
}   // namespace f4m_141cfca80

// @f4 0x142af58e0
// `dynamic initializer for 'BSInvMarker::ms_RTTI''   bsinvmarker.cpp:25
namespace f4m_142af58f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSInvMarker_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInvMarker type by name.  src: STRING "BSInvMarker"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSInvMarker_ms_RTTI, "BSInvMarker", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af58f0
