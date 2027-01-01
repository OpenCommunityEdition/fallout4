#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c76cf0
// NiPSysPositionModifier::CreateClone   nipsyspositionmodifier.cpp:69
namespace f4m_141c76d00 {
// NiPSysPositionModifier::CreateClone (vtable slot 26): makes a new object on the game
// heap (memory context 0x3E) and copies the base members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifier_ctor(void* self);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2bee8;  // NiPSysPositionModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c76d00
{
	explicit ContextSave_FUN_141c76d00(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysPositionModifier
{
	void* vtbl;
	char pad08[0x30 - 8];
};

NiObject* NiPSysPositionModifier_CreateClone(NiPSysPositionModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c76d00 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysPositionModifier), 0, false);
	NiPSysPositionModifier* clone;
	if (memory) {
		NiPSysModifier_ctor(memory);
		clone = (NiPSysPositionModifier*)memory;
		clone->vtbl = &DAT_142e2bee8;
	} else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c76d00

// @f4 0x141c76dd0
// NiPSysPositionModifier::LoadBinary   nipsyspositionmodifier.cpp:84
namespace f4m_141c76de0 {
void NiPSysModifier_LoadBinary();

void NiPSysPositionModifier_LoadBinary(void)
{
    NiPSysModifier_LoadBinary();
    return;
}
}   // namespace f4m_141c76de0

// @f4 0x141c76de0
// NiPSysPositionModifier::LinkObject   nipsyspositionmodifier.cpp:89
namespace f4m_141c76df0 {
void NiPSysModifier_LinkObject();

void NiPSysPositionModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141c76df0

// @f4 0x141c76df0
// NiPSysPositionModifier::RegisterStreamables   nipsyspositionmodifier.cpp:94
namespace f4m_141c76e00 {
void NiPSysModifier_RegisterStreamables();

void NiPSysPositionModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c76e00

// @f4 0x141c76e00
// NiPSysPositionModifier::SaveBinary   nipsyspositionmodifier.cpp:99
namespace f4m_141c76e10 {
void NiPSysModifier_SaveBinary();

void NiPSysPositionModifier_SaveBinary(void)
{
    NiPSysModifier_SaveBinary();
    return;
}
}   // namespace f4m_141c76e10

// @f4 0x141c76e10
// NiPSysPositionModifier::IsEqual   nipsyspositionmodifier.cpp:104
namespace f4m_141c76e20 {
void NiPSysModifier_IsEqual();

void NiPSysPositionModifier_IsEqual(void)
{
    NiPSysModifier_IsEqual();
    return;
}
}   // namespace f4m_141c76e20

// @f4 0x141c76e20
// NiPSysPositionModifier::CreateObject   nipsyspositionmodifier.cpp:81
namespace f4m_141c76e30 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e2bee8[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiPSysModifier_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c76e30 {
    uint32_t prev;
    AutoTag_141c76e30(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c76e30() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c76e30 {
    void* vtbl;
};

static inline void* GetMemMgr_141c76e30() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiPSysPositionModifier instance under TLS tag 0x3e.
// src: reasoned name
void* Create_NiPSysPositionModifier_141c76e30()
{
    AutoTag_141c76e30 guard(0x3e);
    CreatedObj_141c76e30* obj = (CreatedObj_141c76e30*)MemoryManager_Allocate(GetMemMgr_141c76e30(), 0x30, 0, false);
    if (obj) {
        NiPSysModifier_ctor(obj);
        obj->vtbl = DAT_142e2bee8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c76e30

// @f4 0x141c76f20
// NiPSysPositionModifier::Update   nipsyspositionmodifier.cpp:39
namespace f4m_141c76f30 {
struct Vector3
{
    float x;
    float y;
    float z;

    Vector3 operator*(float scale) const
    {
        Vector3 result = { x * scale, y * scale, z * scale };
        return result;
    }

    Vector3 operator+(const Vector3& other) const
    {
        Vector3 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }
};

struct MotionSample
{
    Vector3 velocity;
    float weight;
    uint32_t flags;
    float lastUpdate;
    uint64_t motionId;
};

struct MotionSource;
struct MotionSourceDispatch
{
    void (*inheritedMethods[45])();
    void (*refresh)(MotionSource* source);
};

struct MotionSource
{
    MotionSourceDispatch* dispatch;
    uint64_t ownerId;
    uint32_t flags;
    uint16_t count;
    uint8_t motionState[0x78];
    MotionSample* samples;
};

bool NiPSysPositionModifier_Update(void*, float time, MotionSource* source, Vector3* positions)
{
    source->dispatch->refresh(source);
    MotionSample* samples = source->samples;
    for (uint16_t index = 0; index < source->count; ++index)
    {
        MotionSample& sample = samples[index];
        float elapsed = time - sample.lastUpdate;
        Vector3 velocity = sample.velocity;
        if (!(elapsed >= 0.0f))
            elapsed = 0.0f;
        Vector3& position = positions[index];
        velocity.x *= elapsed;
        velocity.y *= elapsed;
        velocity.z *= elapsed;
        position.x = velocity.x + position.x;
        position.y = velocity.y + position.y;
        position.z = velocity.z + position.z;
        sample.lastUpdate = time;
    }
    return true;
}
}   // namespace f4m_141c76f30

// @f4 0x141c76ff0
// NiPSysPositionModifier::NiPSysPositionModifier   nipsyspositionmodifier.cpp:29
namespace f4m_141c77000 {
struct DispatchObject141c77000 { const void* dispatch; };
extern const char DAT_142e2bee8[];
void NiPSysModifier_ctor(DispatchObject141c77000* self);

DispatchObject141c77000* NiPSysPositionModifier_ctor(DispatchObject141c77000* self)
{
    NiPSysModifier_ctor(self);
    self->dispatch = DAT_142e2bee8;
    return self;
}
}   // namespace f4m_141c77000

// @f4 0x141c77020
// CreateNS_NiPSysPositionModifier::Create   nipsyspositionmodifier.cpp:81
namespace f4m_141c77030 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysPositionModifier_CreateObject();

void CreateNS_NiPSysPositionModifier_Create(void)
{
    NiPSysPositionModifier_CreateObject();
    return;
}
}   // namespace f4m_141c77030

// @f4 0x141c77040
// NiPSysPositionModifier::`scalar deleting destructor'
namespace f4m_141c77050 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysPositionModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c77050

// @f4 0x141c770a0
// NiPSysPositionModifier::GetRTTI   nipsyspositionmodifier.h:23
namespace f4m_141c770b0 {
struct NiRTTI;
extern const NiRTTI NiPSysPositionModifier_ms_RTTI;

class NiPSysPositionModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysPositionModifier::GetRTTI() const
{
    return &NiPSysPositionModifier_ms_RTTI;
}
}   // namespace f4m_141c770b0

// @f4 0x142af3af0
// `dynamic initializer for 'NiPSysPositionModifier::ms_RTTI''   nipsyspositionmodifier.cpp:20
namespace f4m_142af3b00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysPositionModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysPositionModifier type by name.  src: STRING "NiPSysPositionModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysPositionModifier_ms_RTTI, "NiPSysPositionModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af3b00
