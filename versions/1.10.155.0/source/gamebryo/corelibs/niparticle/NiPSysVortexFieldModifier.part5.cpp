#include "f4_common.h"
#include <stdint.h>
#include <float.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141c7bae0
// NiPSysVortexFieldModifier::CreateClone   nipsysvortexfieldmodifier.cpp:200
namespace f4m_141c7baf0 {
// NiPSysVortexFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the direction.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysFieldModifier_ctor(void* self);
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);

struct Point3_FUN_141c7baf0
{
	float x;
	float y;
	float z;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern const Point3_FUN_141c7baf0 NiPoint3_ZERO;  // default direction
extern void* DAT_142e2cbe8;  // NiPSysVortexFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c7baf0
{
	explicit ContextSave_FUN_141c7baf0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysVortexFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	Point3_FUN_141c7baf0 direction;   // +0x50
	uint32_t pad5C;
};

NiObject* NiPSysVortexFieldModifier_CreateClone(NiPSysVortexFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c7baf0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysVortexFieldModifier), 0, false);
	NiPSysVortexFieldModifier* clone;
	if (memory) {
		NiPSysFieldModifier_ctor(memory);
		clone = (NiPSysVortexFieldModifier*)memory;
		clone->vtbl = &DAT_142e2cbe8;
		clone->direction.x = NiPoint3_ZERO.x;
		clone->direction.y = NiPoint3_ZERO.y;
		clone->direction.z = NiPoint3_ZERO.z;
	} else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, cloning);
	clone->direction = self->direction;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c7baf0

// @f4 0x141c7c3a0
// NiPSysVortexFieldModifier::ProcessClone   nipsysvortexfieldmodifier.cpp:211
namespace f4m_141c7c3b0 {
// NiPSysVortexFieldModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysVortexFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysVortexFieldModifier_ProcessClone(NiPSysVortexFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysVortexFieldModifier* dest = (NiPSysVortexFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c7c3b0

// @f4 0x142af3e70
// `dynamic initializer for 'NiPSysVortexFieldModifier::ms_RTTI''   nipsysvortexfieldmodifier.cpp:21
namespace f4m_142af3e80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysVortexFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysVortexFieldModifier type by name.  src: STRING "NiPSysVortexFieldModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysVortexFieldModifier_ms_RTTI, "NiPSysVortexFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace f4m_142af3e80
