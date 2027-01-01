#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c70d80
// NiPSysEmitterLifeSpanCtlr::CreateClone   nipsysemitterlifespanctlr.cpp:61
namespace f4m_141c70d90 {
// NiPSysEmitterLifeSpanCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29ce8;  // NiPSysEmitterLifeSpanCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c70d90
{
	explicit ContextSave_FUN_141c70d90(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterLifeSpanCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterLifeSpanCtlr_CreateClone(NiPSysEmitterLifeSpanCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c70d90 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysEmitterLifeSpanCtlr), 0, false);
	NiPSysEmitterLifeSpanCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterLifeSpanCtlr*)memory;
		clone->vtbl = &DAT_142e29ce8;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c70d90

// @f4 0x141c70e60
// NiPSysEmitterLifeSpanCtlr::LoadBinary   nipsysemitterlifespanctlr.cpp:76
namespace f4m_141c70e70 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterLifeSpanCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c70e70

// @f4 0x141c70e70
// NiPSysEmitterLifeSpanCtlr::LinkObject   nipsysemitterlifespanctlr.cpp:81
namespace f4m_141c70e80 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterLifeSpanCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c70e80

// @f4 0x141c70e80
// NiPSysEmitterLifeSpanCtlr::RegisterStreamables   nipsysemitterlifespanctlr.cpp:86
namespace f4m_141c70e90 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterLifeSpanCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c70e90

// @f4 0x141c70e90
// NiPSysEmitterLifeSpanCtlr::SaveBinary   nipsysemitterlifespanctlr.cpp:91
namespace f4m_141c70ea0 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterLifeSpanCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c70ea0

// @f4 0x141c70ea0
// NiPSysEmitterLifeSpanCtlr::IsEqual   nipsysemitterlifespanctlr.cpp:96
namespace f4m_141c70eb0 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterLifeSpanCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c70eb0

// @f4 0x141c70f60
// NiPSysEmitterLifeSpanCtlr::NiPSysEmitterLifeSpanCtlr   nipsysemitterlifespanctlr.cpp:25
namespace f4m_141c70f70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e29ce8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysEmitterLifeSpanCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysEmitterLifeSpanCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor_2(this);
    vftable = DAT_142e29ce8;
    return this;
}
}   // namespace f4m_141c70f70

// @f4 0x141c70f90
// NiPSysEmitterLifeSpanCtlr::NiPSysEmitterLifeSpanCtlr   nipsysemitterlifespanctlr.cpp:29
namespace f4m_141c70fa0 {
struct DispatchObject141c70fa0 { const void* dispatch; };
extern const char DAT_142e29ce8[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c70fa0* self);

DispatchObject141c70fa0* NiPSysEmitterLifeSpanCtlr_ctor_2(DispatchObject141c70fa0* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e29ce8;
    return self;
}
}   // namespace f4m_141c70fa0

// @f4 0x141c70fc0
// NiPSysEmitterLifeSpanCtlr::InterpTargetIsCorrectType   nipsysemitterlifespanctlr.cpp:34
namespace f4m_141c70fd0 {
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

bool NiPSysEmitterLifeSpanCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c70fd0

// @f4 0x141c71060
// NiPSysEmitterLifeSpanCtlr::GetTargetFloatValue   nipsysemitterlifespanctlr.cpp:48
namespace f4m_141c71070 {
struct Inner_141c71070
{
    uint8_t unk00[0x64];
    uint32_t value; // 0x64
};

struct Object_141c71070
{
    void NiPSysEmitterLifeSpanCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c71070* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c71070::NiPSysEmitterLifeSpanCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c71070

// @f4 0x141c71070
// NiPSysEmitterLifeSpanCtlr::SetTargetFloatValue   nipsysemitterlifespanctlr.cpp:53
namespace f4m_141c71080 {
// NiPSysEmitterLifeSpanCtlr_SetTargetFloatValue: sets the float at +0x64 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c71080 {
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
    uint64_t unk58;  // 58
    uint32_t unk60;  // 60
    float    value;  // 64
};

struct Object_141c71080 {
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
    Inner_141c71080* inner;  // 58

    void NiPSysEmitterLifeSpanCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c71080::NiPSysEmitterLifeSpanCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c71080

// @f4 0x141c71080
// CreateNS_NiPSysEmitterLifeSpanCtlr::Create   nipsysemitterlifespanctlr.cpp:73
namespace f4m_141c71090 {
void NiPSysEmitterLifeSpanCtlr_CreateObject();

void CreateNS_NiPSysEmitterLifeSpanCtlr_Create(void)
{
    NiPSysEmitterLifeSpanCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c71090

// @f4 0x141c71090
// NiPSysEmitterLifeSpanCtlr::~NiPSysEmitterLifeSpanCtlr
namespace f4m_141c710a0 {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterLifeSpanCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c710a0

// @f4 0x141c710a0
// NiPSysEmitterLifeSpanCtlr::`scalar deleting destructor'
namespace f4m_141c710b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterLifeSpanCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c710b0

// @f4 0x141c71100
// NiPSysEmitterLifeSpanCtlr::GetRTTI   nipsysemitterlifespanctlr.h:24
namespace f4m_141c71110 {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterLifeSpanCtlr_ms_RTTI;

class NiPSysEmitterLifeSpanCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterLifeSpanCtlr::GetRTTI() const
{
    return &NiPSysEmitterLifeSpanCtlr_ms_RTTI;
}
}   // namespace f4m_141c71110

// @f4 0x141c71110
// NiPSysEmitter::SetLifeSpan   nipsysemitter.inl:112
namespace f4m_141c71120 {
// movss dword ptr [rcx + 0x64], xmm1. // src: reasoned name

void NiPSysEmitter_SetLifeSpan(void* self, float a1)
{
    *(float*)((char*)self + 0x64) = a1;
}
}   // namespace f4m_141c71120

// @f4 0x142af33f0
// `dynamic initializer for 'NiPSysEmitterLifeSpanCtlr::ms_RTTI''   nipsysemitterlifespanctlr.cpp:20
namespace f4m_142af3400 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterLifeSpanCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterLifeSpanCtlr type by name.  src: STRING "NiPSysEmitterLifeSpanCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterLifeSpanCtlr_ms_RTTI, "NiPSysEmitterLifeSpanCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3400
