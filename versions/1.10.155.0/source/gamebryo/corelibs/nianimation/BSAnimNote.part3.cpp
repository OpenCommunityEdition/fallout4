#include "f4_common.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141c47e50
// BSAnimNotes::LoadBinary   bsanimnote.cpp:219
namespace f4m_141c47e60 {
class Stream_141c44600;

class StreamReader_141c47e60
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint32_t size);

    uint64_t field08;
};

class Stream_141c47e60
{
public:
    uint64_t unk000[115];
    StreamReader_141c47e60* reader;   // 398
};

struct Holder_141c47e60
{
    uint8_t field00[0x10];
    void** items;       // 10
    uint16_t count;     // 18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void NiObject_LoadBinary(void*,Stream_141c44600*);
void NiStream_ReadLinkID(Stream_141c47e60* stream);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ArrayItem_141c47e60
{
    void* value;
    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
};

static inline void ReadBytes_141c47e60(Stream_141c47e60* stream, void* buffer, uint32_t size)
{
    StreamReader_141c47e60* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

void BSAnimNotes_LoadBinary(Holder_141c47e60* self, Stream_141c47e60* stream)
{
    NiObject_LoadBinary(self, (Stream_141c44600*)stream);
    ReadBytes_141c47e60(stream, &self->count, 2);
    if (self->count != 0)
        self->items = (void**)new ArrayItem_141c47e60[self->count];
    for (int i = 0; i < self->count; ++i)
        NiStream_ReadLinkID(stream);
}
}   // namespace f4m_141c47e60

// @f4 0x141c47fa0
// BSAnimNotes::RegisterStreamables   bsanimnote.cpp:258
namespace f4m_141c47fb0 {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) seen through NiObject's RegisterStreamables (vtable slot 29); a separate stand-in name
// because another function of this file declares BSAnimNote without its virtual functions.
class StreamableAnimNote {
public:
    virtual ~StreamableAnimNote();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual bool RegisterStreamables(NiStream& stream);
};

// src: RTTI (.?AVBSAnimNotes@@), the same layout another function of this file declares as BSAnimNotes
struct StreamableAnimNotes {
    void* vtable;
    void* unk08;
    StreamableAnimNote** notes;  // 10
    uint16_t noteCount;          // 18
};

bool NiObject_RegisterStreamables(StreamableAnimNotes* notes, NiStream& stream);  // NiObject::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSAnimNotes) and RTTI. Registers the
// base object, then each note while every registration so far has succeeded.
bool RegisterStreamables(StreamableAnimNotes* notes, NiStream& stream)
{
    bool result = true;
    if (!NiObject_RegisterStreamables(notes, stream)) {
        result = false;
    }
    for (int i = 0; i < notes->noteCount && result; ++i) {
        result = notes->notes[i]->RegisterStreamables(stream);
    }
    return result;
}
}   // namespace f4m_141c47fb0

// @f4 0x142af1d40
// `dynamic initializer for 'BSAnimNote::ms_RTTI''   bsanimnote.cpp:28
namespace f4m_142af1d50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSAnimNote_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNote type by name.  src: STRING "BSAnimNote"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSAnimNote_ms_RTTI, "BSAnimNote", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af1d50

// @f4 0x142af1d60
// `dynamic initializer for 'BSAnimNotes::ms_RTTI''   bsanimnote.cpp:163
namespace f4m_142af1d70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSAnimNotes_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSAnimNotes type by name.  src: STRING "BSAnimNotes"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&BSAnimNotes_ms_RTTI, "BSAnimNotes", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af1d70
