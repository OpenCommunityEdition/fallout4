#include "f4_common.h"


// @f4 0x141c71880
// NiPSysEmitterSpeedCtlr::CreateClone   nipsysemitterspeedctlr.cpp:61
namespace f4m_141c71890 {
// NiPSysEmitterSpeedCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2a3a8;  // NiPSysEmitterSpeedCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c71890
{
	explicit ContextSave_FUN_141c71890(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterSpeedCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterSpeedCtlr_CreateClone(NiPSysEmitterSpeedCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c71890 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysEmitterSpeedCtlr), 0, false);
	NiPSysEmitterSpeedCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterSpeedCtlr*)memory;
		clone->vtbl = &DAT_142e2a3a8;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c71890

// @f4 0x141c71960
// NiPSysEmitterSpeedCtlr::LoadBinary   nipsysemitterspeedctlr.cpp:76
namespace f4m_141c71970 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterSpeedCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c71970

// @f4 0x141c71970
// NiPSysEmitterSpeedCtlr::LinkObject   nipsysemitterspeedctlr.cpp:81
namespace f4m_141c71980 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterSpeedCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c71980

// @f4 0x141c71980
// NiPSysEmitterSpeedCtlr::RegisterStreamables   nipsysemitterspeedctlr.cpp:86
namespace f4m_141c71990 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterSpeedCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c71990

// @f4 0x141c71990
// NiPSysEmitterSpeedCtlr::SaveBinary   nipsysemitterspeedctlr.cpp:91
namespace f4m_141c719a0 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterSpeedCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c719a0

// @f4 0x141c719a0
// NiPSysEmitterSpeedCtlr::IsEqual   nipsysemitterspeedctlr.cpp:96
namespace f4m_141c719b0 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterSpeedCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c719b0

// @f4 0x141c71a60
// NiPSysEmitterSpeedCtlr::NiPSysEmitterSpeedCtlr   nipsysemitterspeedctlr.cpp:25
namespace f4m_141c71a70 {
struct DispatchObject141c71a70 { const void* dispatch; };
extern const char DAT_142e2a3a8[];
void NiPSysModifierFloatCtlr_ctor_2(DispatchObject141c71a70* self);

DispatchObject141c71a70* NiPSysEmitterSpeedCtlr_ctor(DispatchObject141c71a70* self)
{
    NiPSysModifierFloatCtlr_ctor_2(self);
    self->dispatch = DAT_142e2a3a8;
    return self;
}
}   // namespace f4m_141c71a70

// @f4 0x141c71a90
// NiPSysEmitterSpeedCtlr::NiPSysEmitterSpeedCtlr   nipsysemitterspeedctlr.cpp:29
namespace f4m_141c71aa0 {
struct DispatchObject141c71aa0 { const void* dispatch; };
extern const char DAT_142e2a3a8[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c71aa0* self);

DispatchObject141c71aa0* NiPSysEmitterSpeedCtlr_ctor_2(DispatchObject141c71aa0* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e2a3a8;
    return self;
}
}   // namespace f4m_141c71aa0

// @f4 0x141c71ac0
// NiPSysEmitterSpeedCtlr::InterpTargetIsCorrectType   nipsysemitterspeedctlr.cpp:34
namespace f4m_141c71ad0 {
extern "C" extern const void* NiPSysEmitter_ms_RTTI[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool NiPSysModifierCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2);

bool NiPSysEmitterSpeedCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysEmitter_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c71ad0

// @f4 0x141c71b60
// NiPSysEmitterSpeedCtlr::GetTargetFloatValue   nipsysemitterspeedctlr.cpp:48
namespace f4m_141c71b70 {
struct Inner_141c71b70
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

struct Object_141c71b70
{
    void NiPSysEmitterSpeedCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c71b70* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c71b70::NiPSysEmitterSpeedCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c71b70

// @f4 0x141c71b70
// NiPSysEmitterSpeedCtlr::SetTargetFloatValue   nipsysemitterspeedctlr.cpp:53
namespace f4m_141c71b80 {
// NiPSysEmitterSpeedCtlr_SetTargetFloatValue: sets the float at +0x34 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c71b80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t unk30;  // 30
    float    value;  // 34
};

struct Object_141c71b80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_141c71b80* inner;  // 58

    void NiPSysEmitterSpeedCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c71b80::NiPSysEmitterSpeedCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c71b80

// @f4 0x141c71b80
// CreateNS_NiPSysEmitterSpeedCtlr::Create   nipsysemitterspeedctlr.cpp:73
namespace f4m_141c71b90 {
void NiPSysEmitterSpeedCtlr_CreateObject();

void CreateNS_NiPSysEmitterSpeedCtlr_Create(void)
{
    NiPSysEmitterSpeedCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c71b90

// @f4 0x141c71b90
// NiPSysEmitterSpeedCtlr::~NiPSysEmitterSpeedCtlr
namespace f4m_141c71ba0 {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterSpeedCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c71ba0

// @f4 0x141c71ba0
// NiPSysEmitterSpeedCtlr::`scalar deleting destructor'
namespace f4m_141c71bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterSpeedCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifierCtlr_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c71bb0

// @f4 0x141c71c00
// NiPSysEmitterSpeedCtlr::GetRTTI   nipsysemitterspeedctlr.h:26
namespace f4m_141c71c10 {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterSpeedCtlr_ms_RTTI;

class NiPSysEmitterSpeedCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterSpeedCtlr::GetRTTI() const
{
    return &NiPSysEmitterSpeedCtlr_ms_RTTI;
}
}   // namespace f4m_141c71c10

// @f4 0x141c71c10
// NiPSysEmitter::GetSpeed   nipsysemitter.inl:16
namespace f4m_141c71c20 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    unsigned char pad30;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    float unk34;
};

float NiPSysEmitter_GetSpeed(C* self)
{
    return self->unk34;
}
}   // namespace f4m_141c71c20

// @f4 0x141c71c20
// NiPSysEmitter::SetSpeed   nipsysemitter.inl:21
namespace f4m_141c71c30 {
// movss dword ptr [rcx + 0x34], xmm1. // src: reasoned name

void NiPSysEmitter_SetSpeed(void* self, float a1)
{
    *(float*)((char*)self + 0x34) = a1;
}
}   // namespace f4m_141c71c30

// @f4 0x142af3540
// `dynamic initializer for 'NiPSysEmitterSpeedCtlr::ms_RTTI''   nipsysemitterspeedctlr.cpp:20
namespace f4m_142af3550 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterSpeedCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterSpeedCtlr type by name.  src: STRING "NiPSysEmitterSpeedCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterSpeedCtlr_ms_RTTI, "NiPSysEmitterSpeedCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3550
