#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141c6a0a0
// NiPSysAgeDeathModifier::SaveBinary   nipsysagedeathmodifier.cpp:167
namespace f4m_141c6a0b0 {
class OutputStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Write(const void* data, uint64_t size);

    uint64_t position;
};

class SaveContext {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void WriteObject(void* object);

    uint8_t unk008[0x398];
    OutputStream* stream;
};

struct SavedNode;
void NiPSysModifier_SaveBinary(SavedNode* node, SaveContext* context);

struct SavedNode {
    void NiPSysAgeDeathModifier_SaveBinary(SaveContext* context);

    uint8_t unk00[0x30];
    uint8_t mode;
    uint8_t unk31[7];
    void* child;
};

// Saves the node: base data, the mode byte, then the child link.
void SavedNode::NiPSysAgeDeathModifier_SaveBinary(SaveContext* context) {
    NiPSysModifier_SaveBinary(this, context);
    {
        uint8_t value = mode;
        OutputStream* stream = context->stream;
        stream->position += stream->Write(&value, 1);
    }
    context->WriteObject(child);
}
}   // namespace f4m_141c6a0b0

// @f4 0x141c6a450
// NiPSysAgeDeathModifier::ProcessClone   nipsysagedeathmodifier.cpp:115
namespace f4m_141c6a460 {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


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

struct Owner_141c6a460 {
    char pad00[0x38];
    NiObject* field;   // +0x38
};

void NiPSysAgeDeathModifier_ProcessClone(Owner_141c6a460* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c6a460* dest = (Owner_141c6a460*)clone;
    if (self->field) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
        dest->field = cloned ? fieldClone : self->field;
    }
}
}   // namespace f4m_141c6a460

// @f4 0x142af2f00
// `dynamic initializer for 'NiPSysAgeDeathModifier::ms_RTTI''   nipsysagedeathmodifier.cpp:22
namespace f4m_142af2f10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysAgeDeathModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAgeDeathModifier type by name.  src: STRING "NiPSysAgeDeathModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAgeDeathModifier_ms_RTTI, "NiPSysAgeDeathModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af2f10
