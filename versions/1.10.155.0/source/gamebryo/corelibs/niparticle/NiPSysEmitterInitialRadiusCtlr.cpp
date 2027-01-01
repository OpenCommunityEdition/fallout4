#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c709d0
// NiPSysEmitterInitialRadiusCtlr::CreateClone   nipsysemitterinitialradiusctlr.cpp:61
namespace f4m_141c709e0 {
// NiPSysEmitterInitialRadiusCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29aa8;  // NiPSysEmitterInitialRadiusCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c709e0
{
	explicit ContextSave_FUN_141c709e0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterInitialRadiusCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterInitialRadiusCtlr_CreateClone(NiPSysEmitterInitialRadiusCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c709e0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysEmitterInitialRadiusCtlr), 0, false);
	NiPSysEmitterInitialRadiusCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterInitialRadiusCtlr*)memory;
		clone->vtbl = &DAT_142e29aa8;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c709e0

// @f4 0x141c70ab0
// NiPSysEmitterInitialRadiusCtlr::LoadBinary   nipsysemitterinitialradiusctlr.cpp:76
namespace f4m_141c70ac0 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterInitialRadiusCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c70ac0

// @f4 0x141c70ac0
// NiPSysEmitterInitialRadiusCtlr::LinkObject   nipsysemitterinitialradiusctlr.cpp:81
namespace f4m_141c70ad0 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterInitialRadiusCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c70ad0

// @f4 0x141c70ad0
// NiPSysEmitterInitialRadiusCtlr::RegisterStreamables   nipsysemitterinitialradiusctlr.cpp:86
namespace f4m_141c70ae0 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterInitialRadiusCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c70ae0

// @f4 0x141c70ae0
// NiPSysEmitterInitialRadiusCtlr::SaveBinary   nipsysemitterinitialradiusctlr.cpp:91
namespace f4m_141c70af0 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterInitialRadiusCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c70af0

// @f4 0x141c70af0
// NiPSysEmitterInitialRadiusCtlr::IsEqual   nipsysemitterinitialradiusctlr.cpp:96
namespace f4m_141c70b00 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterInitialRadiusCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c70b00

// @f4 0x141c70bb0
// NiPSysEmitterInitialRadiusCtlr::NiPSysEmitterInitialRadiusCtlr   nipsysemitterinitialradiusctlr.cpp:25
namespace f4m_141c70bc0 {
struct DispatchObject141c70bc0 { const void* dispatch; };
extern const char DAT_142e29aa8[];
void NiPSysModifierFloatCtlr_ctor_2(DispatchObject141c70bc0* self);

DispatchObject141c70bc0* NiPSysEmitterInitialRadiusCtlr_ctor(DispatchObject141c70bc0* self)
{
    NiPSysModifierFloatCtlr_ctor_2(self);
    self->dispatch = DAT_142e29aa8;
    return self;
}
}   // namespace f4m_141c70bc0

// @f4 0x141c70be0
// NiPSysEmitterInitialRadiusCtlr::NiPSysEmitterInitialRadiusCtlr   nipsysemitterinitialradiusctlr.cpp:29
namespace f4m_141c70bf0 {
struct DispatchObject141c70bf0 { const void* dispatch; };
extern const char DAT_142e29aa8[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c70bf0* self);

DispatchObject141c70bf0* NiPSysEmitterInitialRadiusCtlr_ctor_2(DispatchObject141c70bf0* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e29aa8;
    return self;
}
}   // namespace f4m_141c70bf0

// @f4 0x141c70c10
// NiPSysEmitterInitialRadiusCtlr::InterpTargetIsCorrectType   nipsysemitterinitialradiusctlr.cpp:34
namespace f4m_141c70c20 {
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

bool NiPSysEmitterInitialRadiusCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c70c20

// @f4 0x141c70cb0
// NiPSysEmitterInitialRadiusCtlr::GetTargetFloatValue   nipsysemitterinitialradiusctlr.cpp:48
namespace f4m_141c70cc0 {
struct Inner_141c70cc0
{
    uint8_t unk00[0x5C];
    uint32_t value; // 0x5C
};

struct Object_141c70cc0
{
    void NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c70cc0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c70cc0::NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c70cc0

// @f4 0x141c70cc0
// NiPSysEmitterInitialRadiusCtlr::SetTargetFloatValue   nipsysemitterinitialradiusctlr.cpp:53
namespace f4m_141c70cd0 {
// NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue: sets the float at +0x5C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c70cd0 {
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
    uint32_t unk58;  // 58
    float    value;  // 5C
};

struct Object_141c70cd0 {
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
    Inner_141c70cd0* inner;  // 58

    void NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c70cd0::NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c70cd0

// @f4 0x141c70cd0
// CreateNS_NiPSysEmitterInitialRadiusCtlr::Create   nipsysemitterinitialradiusctlr.cpp:73
namespace f4m_141c70ce0 {
void NiPSysEmitterInitialRadiusCtlr_CreateObject();

void CreateNS_NiPSysEmitterInitialRadiusCtlr_Create(void)
{
    NiPSysEmitterInitialRadiusCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c70ce0

// @f4 0x141c70ce0
// NiPSysEmitterInitialRadiusCtlr::~NiPSysEmitterInitialRadiusCtlr
namespace f4m_141c70cf0 {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterInitialRadiusCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c70cf0

// @f4 0x141c70cf0
// NiPSysEmitterInitialRadiusCtlr::`scalar deleting destructor'
namespace f4m_141c70d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterInitialRadiusCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c70d00

// @f4 0x141c70d60
// NiPSysEmitterInitialRadiusCtlr::GetRTTI   nipsysemitterinitialradiusctlr.h:24
namespace f4m_141c70d70 {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterInitialRadiusCtlr_ms_RTTI;

class NiPSysEmitterInitialRadiusCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterInitialRadiusCtlr::GetRTTI() const
{
    return &NiPSysEmitterInitialRadiusCtlr_ms_RTTI;
}
}   // namespace f4m_141c70d70

// @f4 0x141c70d70
// NiPSysEmitter::SetInitialRadius   nipsysemitter.inl:92
namespace f4m_141c70d80 {
// movss dword ptr [rcx + 0x5c], xmm1. // src: reasoned name

void NiPSysEmitter_SetInitialRadius(void* self, float a1)
{
    *(float*)((char*)self + 0x5c) = a1;
}
}   // namespace f4m_141c70d80

// @f4 0x142af3380
// `dynamic initializer for 'NiPSysEmitterInitialRadiusCtlr::ms_RTTI''   nipsysemitterinitialradiusctlr.cpp:20
namespace f4m_142af3390 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterInitialRadiusCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterInitialRadiusCtlr type by name.  src: STRING "NiPSysEmitterInitialRadiusCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterInitialRadiusCtlr_ms_RTTI, "NiPSysEmitterInitialRadiusCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3390
