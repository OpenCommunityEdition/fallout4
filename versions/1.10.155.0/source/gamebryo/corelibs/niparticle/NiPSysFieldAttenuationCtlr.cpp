#include "f4_common.h"


// @f4 0x141c71c30
// NiPSysFieldAttenuationCtlr::CreateClone   nipsysfieldattenuationctlr.cpp:61
namespace f4m_141c71c40 {
// NiPSysFieldAttenuationCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2a5e8;  // NiPSysFieldAttenuationCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c71c40
{
	explicit ContextSave_FUN_141c71c40(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysFieldAttenuationCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysFieldAttenuationCtlr_CreateClone(NiPSysFieldAttenuationCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c71c40 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysFieldAttenuationCtlr), 0, false);
	NiPSysFieldAttenuationCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysFieldAttenuationCtlr*)memory;
		clone->vtbl = &DAT_142e2a5e8;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c71c40

// @f4 0x141c71d10
// NiPSysFieldAttenuationCtlr::LoadBinary   nipsysfieldattenuationctlr.cpp:76
namespace f4m_141c71d20 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysFieldAttenuationCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c71d20

// @f4 0x141c71d20
// NiPSysFieldAttenuationCtlr::LinkObject   nipsysfieldattenuationctlr.cpp:81
namespace f4m_141c71d30 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysFieldAttenuationCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c71d30

// @f4 0x141c71d30
// NiPSysFieldAttenuationCtlr::RegisterStreamables   nipsysfieldattenuationctlr.cpp:86
namespace f4m_141c71d40 {
// src: PC_PDB_2019 0x141c71d40
class NiStream;

// src: PC_PDB_2019 0x141c7ffc0
class NiPSysModifierFloatCtlr
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class NiPSysFieldAttenuationCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual bool RegisterStreamables(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c71d40
bool NiPSysFieldAttenuationCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}
}   // namespace f4m_141c71d40

// @f4 0x141c71d40
// NiPSysFieldAttenuationCtlr::SaveBinary   nipsysfieldattenuationctlr.cpp:91
namespace f4m_141c71d50 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysFieldAttenuationCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c71d50

// @f4 0x141c71d50
// NiPSysFieldAttenuationCtlr::IsEqual   nipsysfieldattenuationctlr.cpp:96
namespace f4m_141c71d60 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysFieldAttenuationCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c71d60

// @f4 0x141c71e10
// NiPSysFieldAttenuationCtlr::NiPSysFieldAttenuationCtlr   nipsysfieldattenuationctlr.cpp:25
namespace f4m_141c71e20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2a5e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysFieldAttenuationCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysFieldAttenuationCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor_2(this);
    vftable = DAT_142e2a5e8;
    return this;
}
}   // namespace f4m_141c71e20

// @f4 0x141c71e40
// NiPSysFieldAttenuationCtlr::NiPSysFieldAttenuationCtlr   nipsysfieldattenuationctlr.cpp:29
namespace f4m_141c71e50 {
struct DispatchObject141c71e50 { const void* dispatch; };
extern const char DAT_142e2a5e8[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c71e50* self);

DispatchObject141c71e50* NiPSysFieldAttenuationCtlr_ctor_2(DispatchObject141c71e50* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e2a5e8;
    return self;
}
}   // namespace f4m_141c71e50

// @f4 0x141c71e70
// NiPSysFieldAttenuationCtlr::InterpTargetIsCorrectType   nipsysfieldattenuationctlr.cpp:34
namespace f4m_141c71e80 {
extern "C" extern const void* NiPSysFieldModifier_ms_RTTI[];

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

bool NiPSysFieldAttenuationCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysFieldModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c71e80

// @f4 0x141c71f10
// NiPSysFieldAttenuationCtlr::GetTargetFloatValue   nipsysfieldattenuationctlr.cpp:48
namespace f4m_141c71f20 {
struct Inner_141c71f20
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct Object_141c71f20
{
    void NiPSysFieldAttenuationCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c71f20* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c71f20::NiPSysFieldAttenuationCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c71f20

// @f4 0x141c71f20
// NiPSysFieldAttenuationCtlr::SetTargetFloatValue   nipsysfieldattenuationctlr.cpp:53
namespace f4m_141c71f30 {
// NiPSysFieldAttenuationCtlr_SetTargetFloatValue: sets the float at +0x3C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c71f30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t unk38;  // 38
    float    value;  // 3C
};

struct Object_141c71f30 {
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
    Inner_141c71f30* inner;  // 58

    void NiPSysFieldAttenuationCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c71f30::NiPSysFieldAttenuationCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c71f30

// @f4 0x141c71f30
// CreateNS_NiPSysFieldAttenuationCtlr::Create   nipsysfieldattenuationctlr.cpp:73
namespace f4m_141c71f40 {
void NiPSysFieldAttenuationCtlr_CreateObject();

void CreateNS_NiPSysFieldAttenuationCtlr_Create(void)
{
    NiPSysFieldAttenuationCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c71f40

// @f4 0x141c71f40
// NiPSysFieldAttenuationCtlr::~NiPSysFieldAttenuationCtlr
namespace f4m_141c71f50 {
void NiPSysModifierCtlr_dtor();

void NiPSysFieldAttenuationCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c71f50

// @f4 0x141c71f50
// NiPSysFieldAttenuationCtlr::`scalar deleting destructor'
namespace f4m_141c71f60 {
class NiPSysFieldAttenuationCtlr;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiPSysModifierCtlr_dtor(NiPSysFieldAttenuationCtlr* controller);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NiPSysFieldAttenuationCtlr* NiPSysFieldAttenuationCtlr_scalar_deleting_destructor(NiPSysFieldAttenuationCtlr* controller, uint32_t flags)
{
    NiPSysModifierCtlr_dtor(controller);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, controller, false);
    }
    return controller;
}
}   // namespace f4m_141c71f60

// @f4 0x141c71fc0
// NiPSysFieldAttenuationCtlr::GetRTTI   nipsysfieldattenuationctlr.h:24
namespace f4m_141c71fd0 {
struct NiRTTI;
extern const NiRTTI NiPSysFieldAttenuationCtlr_ms_RTTI;

class NiPSysFieldAttenuationCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldAttenuationCtlr::GetRTTI() const
{
    return &NiPSysFieldAttenuationCtlr_ms_RTTI;
}
}   // namespace f4m_141c71fd0

// @f4 0x141c71fd0
// NiPSysFieldModifier::SetAttenuation   nipsysfieldmodifier.inl:41
namespace f4m_141c71fe0 {
// movss dword ptr [rcx + 0x3c], xmm1. // src: reasoned name

void NiPSysFieldModifier_SetAttenuation(void* self, float a1)
{
    *(float*)((char*)self + 0x3c) = a1;
}
}   // namespace f4m_141c71fe0

// @f4 0x142af35b0
// `dynamic initializer for 'NiPSysFieldAttenuationCtlr::ms_RTTI''   nipsysfieldattenuationctlr.cpp:20
namespace f4m_142af35c0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldAttenuationCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldAttenuationCtlr type by name.  src: STRING "NiPSysFieldAttenuationCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldAttenuationCtlr_ms_RTTI, "NiPSysFieldAttenuationCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af35c0
