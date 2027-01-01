#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c72750
// NiPSysGravityFieldModifier::CreateClone   nipsysgravityfieldmodifier.cpp:162
namespace f4m_141c72760 {
// NiPSysGravityFieldModifier::CreateClone (vtable slot 26): makes a new modifier
// on the game heap (memory context 0x3E), copies the base field-modifier
// members, then sets the clone's gravity axis from the original's.

extern __declspec(thread) uint32_t etMemContextS;

struct Point3_FUN_141c72760
{
	float x;
	float y;
	float z;
};

struct NiCloningProcess;

struct NiPSysGravityFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	Point3_FUN_141c72760 gravityAxis;  // +0x50
	char pad5C[0xC];
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysGravityFieldModifier* NiPSysGravityFieldModifier_ctor(void* memory);
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);
void NiPSysGravityFieldModifier_SetDirection(NiPSysGravityFieldModifier* self, const Point3_FUN_141c72760* gravityAxis);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c72760
{
	explicit ContextSave_FUN_141c72760(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysGravityFieldModifier_CreateClone(NiPSysGravityFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c72760 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysGravityFieldModifier), 0, false);
	NiPSysGravityFieldModifier* clone;
	if (memory)
		clone = NiPSysGravityFieldModifier_ctor(memory);
	else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, cloning);
	NiPSysGravityFieldModifier_SetDirection(clone, &self->gravityAxis);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c72760

// @f4 0x141c72820
// NiPSysGravityFieldModifier::CopyMembers   nipsysgravityfieldmodifier.cpp:166
namespace f4m_141c72830 {
struct Object;

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x50];
	Member50_Object k50;
};

void NiPSysFieldModifier_CopyMembers();
void NiPSysGravityFieldModifier_SetDirection(unsigned __int64, void*);

void NiPSysGravityFieldModifier_CopyMembers(Object* apThis, unsigned __int64 auiArg1)
{
	NiPSysFieldModifier_CopyMembers();
	NiPSysGravityFieldModifier_SetDirection(auiArg1, &apThis->k50);
}
}   // namespace f4m_141c72830

// @f4 0x141c728c0
// NiPSysGravityFieldModifier::RegisterStreamables   nipsysgravityfieldmodifier.cpp:220
namespace f4m_141c728d0 {
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysGravityFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c728d0

// @f4 0x141c72a00
// NiPSysGravityFieldModifier::NiPSysGravityFieldModifier   nipsysgravityfieldmodifier.cpp:29
namespace f4m_141c72a10 {
// The virtual table of NiPSysGravityFieldModifier, written into the object before the derived members.
// src: RTTI
extern "C" uint8_t DAT_142e2aca8[];

extern "C" void NiPSysFieldModifier_ctor(void* self, void* arg2, void* arg3, void* arg4, float value5, uint8_t flag6, float value7);
extern "C" void NiPSysGravityFieldModifier_SetDirection(void* self, void* vector);

// Initializes the field modifier: base state, virtual table, then the gravity direction.  src: RTTI (class key)
void* NiPSysGravityFieldModifier_Init(void* self, void* arg2, void* arg3, void* arg4, float value5, uint8_t flag6,
                                      float value7, void* vector)
{
    NiPSysFieldModifier_ctor(self, arg2, arg3, arg4, value5, flag6, value7);
    *(void**)self = DAT_142e2aca8;
    NiPSysGravityFieldModifier_SetDirection(self, vector);
    return self;
}
}   // namespace f4m_141c72a10

// @f4 0x141c72e50
// NiPSysGravityFieldModifier::ProcessClone   nipsysgravityfieldmodifier.cpp:173
namespace f4m_141c72e60 {
// NiPSysGravityFieldModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysGravityFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysGravityFieldModifier_ProcessClone(NiPSysGravityFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysGravityFieldModifier* dest = (NiPSysGravityFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c72e60

// @f4 0x142af3700
// `dynamic initializer for 'NiPSysGravityFieldModifier::ms_RTTI''   nipsysgravityfieldmodifier.cpp:21
namespace f4m_142af3710 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityFieldModifier type by name.  src: STRING "NiPSysGravityFieldModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityFieldModifier_ms_RTTI, "NiPSysGravityFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace f4m_142af3710
