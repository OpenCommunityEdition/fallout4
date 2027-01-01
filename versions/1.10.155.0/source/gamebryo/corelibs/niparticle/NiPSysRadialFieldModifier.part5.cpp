#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c77190
// NiPSysRadialFieldModifier::LoadBinary   nipsysradialfieldmodifier.cpp:250
namespace f4m_141c771a0 {
// NiPSysRadialFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, then the radial type.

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
struct NiPSysRadialFieldModifier
{
	char pad00[0x50];
	uint32_t radialType;  // +0x50
};

void NiPSysFieldModifier_LoadBinary(NiPSysRadialFieldModifier* self, NiStream* stream);

void NiPSysRadialFieldModifier_LoadBinary(NiPSysRadialFieldModifier* self, NiStream* stream)
{
	NiPSysFieldModifier_LoadBinary(self, stream);
	StreamRead(stream, &self->radialType, 4);
}
}   // namespace f4m_141c771a0

// @f4 0x141c77200
// NiPSysRadialFieldModifier::SaveBinary   nipsysradialfieldmodifier.cpp:267
namespace f4m_141c77210 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void NiPSysRadialFieldModifier_SaveBinary(File* file);
};

void NiPSysFieldModifier_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiPSysRadialFieldModifier_SaveBinary(File* file)
{
    NiPSysFieldModifier_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c77210

// @f4 0x141c77750
// NiPSysRadialFieldModifier::ProcessClone   nipsysradialfieldmodifier.cpp:220
namespace f4m_141c77760 {
// NiPSysRadialFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysRadialFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysRadialFieldModifier_ProcessClone(NiPSysRadialFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysRadialFieldModifier* dest = (NiPSysRadialFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c77760

// @f4 0x141c77bf0
// NiPSysRadialFieldModifier::SetRadialType   nipsysradialfieldmodifier.inl:21
namespace f4m_141c77c00 {
struct Cls_141c77c00 {
    uint8_t unk00[0x50];
    float value;
};

extern "C" float DAT_142c48d60;

extern "C" void NiPSysRadialFieldModifier_SetRadialType(Cls_141c77c00* self, float v)
{
    self->value = v;
    float x = 0.0f;
    if (v >= 0.0f) {
        x = v;
    }
    float limit = DAT_142c48d60;
    self->value = x;
    if (x > limit) {
        self->value = limit;
    } else {
        self->value = x;
    }
}
}   // namespace f4m_141c77c00

// @f4 0x142af3b60
// `dynamic initializer for 'NiPSysRadialFieldModifier::ms_RTTI''   nipsysradialfieldmodifier.cpp:21
namespace f4m_142af3b70 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysRadialFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysRadialFieldModifier type by name.  src: STRING "NiPSysRadialFieldModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysRadialFieldModifier_ms_RTTI, "NiPSysRadialFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace f4m_142af3b70
