#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141cfc750
// InvMarkerData::LoadBinary   bsinvmarker.cpp:241
namespace f4m_141cfc760 {
class Stream_141cfc760
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;      // 0x08
};

struct Context_141cfc760
{
    char pad[0x398];
    Stream_141cfc760* stream;   // 0x398
};

struct Record_141cfc760
{
    uint32_t a;     // 0x00
    uint16_t b;     // 0x04
    uint16_t c;     // 0x06
    uint16_t d;     // 0x08
};

void InvMarkerData_LoadBinary(Record_141cfc760* record, Context_141cfc760* context)
{
    Stream_141cfc760* s = context->stream;
    s->position += s->Write(&record->b, 2);
    s = context->stream;
    s->position += s->Write(&record->c, 2);
    s = context->stream;
    s->position += s->Write(&record->d, 2);
    s = context->stream;
    s->position += s->Write(&record->a, 4);
}
}   // namespace f4m_141cfc760

// @f4 0x141cfc800
// InvMarkerData::SaveBinary   bsinvmarker.cpp:254
namespace f4m_141cfc810 {
// Binary input stream; Read returns the number of bytes read.
class InputStream_141cfc810
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t Read(void* buffer, size_t size);   // 0x30

    uint64_t position;                                // 0x08
};

struct LoadStream_141cfc810
{
    char pad000[0x3A0];
    InputStream_141cfc810* input;                     // 0x3A0

    template <class T>
    void LoadBinary(T& value)
    {
        InputStream_141cfc810* stream = input;
        stream->position += stream->Read(&value, sizeof(T));
    }
};

struct Record_141cfc810
{
    uint32_t value;      // 0x00
    uint16_t first;      // 0x04
    uint16_t second;     // 0x06
    uint16_t third;      // 0x08
};

// Loads the record's fields from the stream (the three shorts first, then the value).
void InvMarkerData_SaveBinary(Record_141cfc810* record, LoadStream_141cfc810* stream)
{
    stream->LoadBinary(record->first);
    stream->LoadBinary(record->second);
    stream->LoadBinary(record->third);
    stream->LoadBinary(record->value);
}
}   // namespace f4m_141cfc810

// @f4 0x141cfc8c0
// BSInvMarker::CopyMembers   bsinvmarker.cpp:61
namespace f4m_141cfc8d0 {
struct InvMarkerData
{
    float yaw; // +0x0
    uint16_t pitch; // +0x4
    uint16_t roll; // +0x6
    uint16_t zoom; // +0x8

    InvMarkerData(const InvMarkerData& other)
        : yaw(other.yaw), pitch(other.pitch), roll(other.roll), zoom(other.zoom)
    {
    }

    InvMarkerData& operator=(const InvMarkerData& other)
    {
        yaw = other.yaw;
        pitch = other.pitch;
        roll = other.roll;
        zoom = other.zoom;
        return *this;
    }
};

void NiExtraData_CopyMembers(void) throw();

void BSInvMarker_CopyMembers(int64_t a1, int64_t a2)
{
    NiExtraData_CopyMembers();
    InvMarkerData data = *(InvMarkerData*)((uint8_t*)a1 + 0x18);
    *(InvMarkerData*)((uint8_t*)a2 + 0x18) = data;
}
}   // namespace f4m_141cfc8d0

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

// @f4 0x142af58b0
// `dynamic initializer for 'BSInvMarker::TagS''   bsinvmarker.cpp:28
namespace f4m_142af58c0 {
class BSFixedString;

extern BSFixedString BSInvMarker_TagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TagS();

// src: The initializer's string literal supplies the name.
void InitializeINVFixedString()
{
    BSFixedString_ctor(&BSInvMarker_TagS, "INV");
    atexit_f(destroy_TagS);
}
}   // namespace f4m_142af58c0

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

// @f4 0x142bfec20
// `dynamic atexit destructor for 'BSInvMarker::TagS''
namespace f4m_142bfec30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSInvMarker_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSInvMarker_TagS); }
}   // namespace f4m_142bfec30
