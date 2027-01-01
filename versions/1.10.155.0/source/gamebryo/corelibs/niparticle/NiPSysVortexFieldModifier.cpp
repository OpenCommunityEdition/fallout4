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

// @f4 0x141c7bbf0
// NiPSysVortexFieldModifier::CopyMembers   nipsysvortexfieldmodifier.cpp:204
namespace f4m_141c7bc00 {
extern "C" void NiPSysFieldModifier_CopyMembers(void* self, void* other);

extern "C" void NiPSysVortexFieldModifier_CopyMembers(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(other);
    uint8_t* src = reinterpret_cast<uint8_t*>(self);
    NiPSysFieldModifier_CopyMembers(self, other);
    *reinterpret_cast<uint32_t*>(dst + 0x50) = *reinterpret_cast<uint32_t*>(src + 0x50);
    *reinterpret_cast<uint32_t*>(dst + 0x54) = *reinterpret_cast<uint32_t*>(src + 0x54);
    *reinterpret_cast<uint32_t*>(dst + 0x58) = *reinterpret_cast<uint32_t*>(src + 0x58);
}
}   // namespace f4m_141c7bc00

// @f4 0x141c7bc30
// NiPSysVortexFieldModifier::LoadBinary   nipsysvortexfieldmodifier.cpp:241
namespace f4m_141c7bc40 {
// NiPSysVortexFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, then the vortex direction.

struct NiStream;

struct NiPSysVortexFieldModifier
{
	char pad00[0x50];
	NiPoint3 direction;  // +0x50
};

void NiPSysFieldModifier_LoadBinary(NiPSysVortexFieldModifier* self, NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);

void NiPSysVortexFieldModifier_LoadBinary(NiPSysVortexFieldModifier* self, NiStream* stream)
{
	NiPSysFieldModifier_LoadBinary(self, stream);
	NiPoint3_LoadBinary(&self->direction, stream);
}
}   // namespace f4m_141c7bc40

// @f4 0x141c7bc70
// NiPSysVortexFieldModifier::LinkObject   nipsysvortexfieldmodifier.cpp:249
namespace f4m_141c7bc80 {
void NiPSysFieldModifier_LinkObject();

void NiPSysVortexFieldModifier_LinkObject(void)
{
    NiPSysFieldModifier_LinkObject();
    return;
}
}   // namespace f4m_141c7bc80

// @f4 0x141c7bc80
// NiPSysVortexFieldModifier::RegisterStreamables   nipsysvortexfieldmodifier.cpp:254
namespace f4m_141c7bc90 {
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysVortexFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c7bc90

// @f4 0x141c7bc90
// NiPSysVortexFieldModifier::SaveBinary   nipsysvortexfieldmodifier.cpp:259
namespace f4m_141c7bca0 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Member member;

    void NiPSysVortexFieldModifier_SaveBinary(Arg* arg);
};

void NiPSysFieldModifier_SaveBinary(Owner* owner, Arg* arg);
void NiPoint3_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiPSysVortexFieldModifier_SaveBinary(Arg* arg)
{
    NiPSysFieldModifier_SaveBinary(this, arg);
    NiPoint3_SaveBinary(&member, arg);
}
}   // namespace f4m_141c7bca0

// @f4 0x141c7be00
// NiPSysVortexFieldModifier::NiPSysVortexFieldModifier   nipsysvortexfieldmodifier.cpp:29
namespace f4m_141c7be10 {
struct Vec3 { float x, y, z; };
void* NiPSysFieldModifier_ctor_2(void* self, void* a, void* b, void* c, float d, bool e, float f);
struct NiPSysVortexFieldModifier {
    virtual ~NiPSysVortexFieldModifier() {}
    char pad[0x48];
    Vec3 direction;
    NiPSysVortexFieldModifier* NiPSysVortexFieldModifier_ctor(void* a, void* b, void* c, float d, bool e, float f, const Vec3& dir);
};
NiPSysVortexFieldModifier* NiPSysVortexFieldModifier::NiPSysVortexFieldModifier_ctor(void* a, void* b, void* c, float d, bool e, float f, const Vec3& dir) {
    NiPSysFieldModifier_ctor_2(this, a, b, c, d, e, f);
    this->NiPSysVortexFieldModifier::~NiPSysVortexFieldModifier();
    direction = dir;
    return this;
}
}   // namespace f4m_141c7be10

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

// @f4 0x141c7c4b0
// NiPSysVortexFieldModifier::NiPSysVortexFieldModifier   nipsysvortexfieldmodifier.cpp:35
namespace f4m_141c7c4c0 {
uint64_t NiPSysFieldModifier_ctor();

extern unsigned char DAT_142e2cbe8[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

uint64_t NiPSysVortexFieldModifier_ctor_2(uint64_t arg1)
{
    NiPSysFieldModifier_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e2cbe8);
    const float value3 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arg1 + 0x50) = value3;
    const float value5 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg1 + 0x54) = value5;
    const float value7 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg1 + 0x58) = value7;
    return arg1;
}
}   // namespace f4m_141c7c4c0

// @f4 0x141c7cee0
// CreateNS_NiPSysVortexFieldModifier::Create   nipsysvortexfieldmodifier.cpp:238
namespace f4m_141c7cef0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysVortexFieldModifier_CreateObject();

void CreateNS_NiPSysVortexFieldModifier_Create(void)
{
    NiPSysVortexFieldModifier_CreateObject();
    return;
}
}   // namespace f4m_141c7cef0

// @f4 0x141c7cf00
// NiPSysVortexFieldModifier::`scalar deleting destructor'
namespace f4m_141c7cf10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysVortexFieldModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c7cf10

// @f4 0x141c7cf60
// NiPSysVortexFieldModifier::GetRTTI   nipsysvortexfieldmodifier.h:28
namespace f4m_141c7cf70 {
struct NiRTTI;
extern const NiRTTI NiPSysVortexFieldModifier_ms_RTTI;

class NiPSysVortexFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysVortexFieldModifier::GetRTTI() const
{
    return &NiPSysVortexFieldModifier_ms_RTTI;
}
}   // namespace f4m_141c7cf70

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
