#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>
#include "NiObject.h"
#include <new>

// @f4 0x141c64e30
// NiPSysModifier::LoadBinary   nipsysmodifier.cpp:92
namespace f4m_141c64e40 {
// NiPSysModifier::LoadBinary (vtable slot 27): loads the base object data,
// then the name, order, target system link and active flag.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiFixedString
{
	const char* data;
};

struct NiPSysModifier
{
	char pad00[0x10];
	NiFixedString name;  // +0x10
	uint32_t order;      // +0x18
	char pad1C[0x28 - 0x1C];
	bool active;         // +0x28
};

void NiObject_LoadBinary(NiPSysModifier* self, NiStream* stream);
void NiStream_LoadFixedString(NiStream* stream, NiFixedString* str);
void NiStream_LoadCStringAsFixedString(NiStream* stream, NiFixedString* str);

void NiPSysModifier_LoadBinary(NiPSysModifier* self, NiStream* stream)
{
	NiObject_LoadBinary(self, stream);
	if (stream->fileVersion < 0x14010001)
		NiStream_LoadCStringAsFixedString(stream, &self->name);
	else
		NiStream_LoadFixedString(stream, &self->name);
	StreamRead(stream, &self->order, 4);
	NiStream_ReadLinkID(stream);
	char value;
	StreamRead(stream, &value, 1);
	self->active = value != 0;
}
}   // namespace f4m_141c64e40

// @f4 0x141c64f50
// NiPSysModifier::SaveBinary   nipsysmodifier.cpp:129
namespace f4m_141c64f60 {
struct LinkedObject;
struct BinaryOutput;
struct ObjectWriter;

typedef size_t (*WriteBytes)(BinaryOutput*, const void*, uint32_t);
typedef void (*WriteLink)(ObjectWriter*, LinkedObject*);

struct BinaryOutput
{
    const char* dispatch;
    size_t bytesWritten;

    size_t Write(const void* data, uint32_t size)
    {
        return (*reinterpret_cast<const WriteBytes*>(dispatch + 0x30))(this, data, size);
    }
};

struct ObjectWriter
{
    const char* dispatch;

    BinaryOutput* Output()
    {
        return *reinterpret_cast<BinaryOutput**>(reinterpret_cast<char*>(this) + 0x3a0);
    }

    void Link(LinkedObject* link)
    {
        (*reinterpret_cast<const WriteLink*>(dispatch + 0x58))(this, link);
    }
};

struct InternedName
{
    const char* text;
};

struct LinkedRecord
{
    void* dispatch;
    uint32_t references;
    uint32_t objectFlags;
    InternedName name;
    uint32_t index;
    LinkedObject* link;
    bool enabled;
};

void NiObject_SaveBinary(LinkedRecord* record, ObjectWriter* writer);
void NiStream_SaveFixedString(ObjectWriter* writer, InternedName* name);

void NiPSysModifier_SaveBinary(LinkedRecord* record, ObjectWriter* writer)
{
    NiObject_SaveBinary(record, writer);
    NiStream_SaveFixedString(writer, &record->name);

    BinaryOutput* output = writer->Output();
    output->bytesWritten += output->Write(&record->index, sizeof(record->index));
    writer->Link(record->link);

    const bool enabled = record->enabled;
    output = writer->Output();
    output->bytesWritten += output->Write(&enabled, sizeof(enabled));
}
}   // namespace f4m_141c64f60

// @f4 0x141c65070
// NiPSysModifier::ProcessClone   nipsysmodifier.cpp:74
namespace f4m_141c65080 {
class NiObject_141c65080
{
public:
    virtual void Unknown000();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0A0();
    virtual void Unknown0A8();
    virtual void Unknown0B0();
    virtual void Unknown0B8();
    virtual void Unknown0C0();
    virtual void Unknown0C8();
    virtual void Unknown0D0();
    virtual void Unknown0D8();
    virtual void Unknown0E0();
    virtual void Unknown0E8();
    virtual void Unknown0F0();
    virtual void Unknown0F8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual void Unknown150();
    virtual void Unknown158();
    virtual void SetEmitterObject(NiObject_141c65080* object);   // 0x160
};

struct CloneEntry_141c65080
{
    void* key;                          // 0x00
    NiObject_141c65080* value;          // 0x08
    CloneEntry_141c65080* next;         // 0x10
};

struct CloningProcess_141c65080
{
    char pad00[0xc];
    uint32_t capacity;                  // 0x0C
    char pad10[0x8];
    CloneEntry_141c65080* sentinel;     // 0x18
    char pad20[0x8];
    CloneEntry_141c65080* entries;      // 0x28
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);

static inline CloneEntry_141c65080* Find_141c65080(CloningProcess_141c65080* map, CloneEntry_141c65080* entries, uint32_t hash, void* key)
{
    CloneEntry_141c65080* result = 0;
    if (entries)
    {
        CloneEntry_141c65080* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

static inline bool GetAt_141c65080(CloningProcess_141c65080* map, void* key, NiObject_141c65080*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    CloneEntry_141c65080* entry = Find_141c65080(map, map->entries, hash, key);
    if (!entry)
        return false;
    value = entry->value;
    return true;
}

// src: RTTI (NiPSysEmitter, virtual slot 32: ProcessClone)
class NiPSysEmitter
{
public:
    char pad00[0x20];
    NiObject_141c65080* emitterObject;  // 0x20

    void NiPSysModifier_ProcessClone(CloningProcess_141c65080* cloning);
};

void NiObject_ProcessClone(NiPSysEmitter* emitter, CloningProcess_141c65080* cloning);

// ProcessClone: after the base step, points the clone at the clone of the emitter object.
void NiPSysEmitter::NiPSysModifier_ProcessClone(CloningProcess_141c65080* cloning)
{
    NiObject_ProcessClone(this, cloning);
    NiObject_141c65080* clone = 0;
    GetAt_141c65080(cloning, this, clone);
    NiObject_141c65080* destination = clone;
    GetAt_141c65080(cloning, emitterObject, clone);
    destination->SetEmitterObject(clone);
}
}   // namespace f4m_141c65080

// @f4 0x142af2b80
// `dynamic initializer for 'NiPSysModifier::ms_RTTI''   nipsysmodifier.cpp:22
namespace f4m_142af2b90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifier_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifier type by name.  src: STRING "NiPSysModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifier_ms_RTTI, "NiPSysModifier", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af2b90
