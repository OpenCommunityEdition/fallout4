#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x141c67e30
// NiPSysAirFieldInheritVelocityCtlr::CreateClone   nipsysairfieldinheritvelocityctlr.cpp:62
namespace f4m_141c67e40 {
// NiPSysAirFieldInheritVelocityCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e28208;  // NiPSysAirFieldInheritVelocityCtlr vtable

struct NiCloningProcess;

struct ContextSave_FUN_141c67e40
{
	explicit ContextSave_FUN_141c67e40(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysAirFieldInheritVelocityCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysAirFieldInheritVelocityCtlr_CreateClone(NiPSysAirFieldInheritVelocityCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c67e40 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysAirFieldInheritVelocityCtlr), 0, false);
	NiPSysAirFieldInheritVelocityCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysAirFieldInheritVelocityCtlr*)memory;
		clone->vtbl = &DAT_142e28208;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c67e40

// @f4 0x141c67f10
// NiPSysAirFieldInheritVelocityCtlr::LoadBinary   nipsysairfieldinheritvelocityctlr.cpp:77
namespace f4m_141c67f20 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysAirFieldInheritVelocityCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c67f20

// @f4 0x141c67f20
// NiPSysAirFieldInheritVelocityCtlr::LinkObject   nipsysairfieldinheritvelocityctlr.cpp:82
namespace f4m_141c67f30 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysAirFieldInheritVelocityCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c67f30

// @f4 0x141c67f30
// NiPSysAirFieldInheritVelocityCtlr::RegisterStreamables   nipsysairfieldinheritvelocityctlr.cpp:87
namespace f4m_141c67f40 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysAirFieldInheritVelocityCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c67f40

// @f4 0x141c67f40
// NiPSysAirFieldInheritVelocityCtlr::SaveBinary   nipsysairfieldinheritvelocityctlr.cpp:92
namespace f4m_141c67f50 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysAirFieldInheritVelocityCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c67f50

// @f4 0x141c67f50
// NiPSysAirFieldInheritVelocityCtlr::IsEqual   nipsysairfieldinheritvelocityctlr.cpp:97
namespace f4m_141c67f60 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysAirFieldInheritVelocityCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c67f60

// @f4 0x141c68010
// NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr   nipsysairfieldinheritvelocityctlr.cpp:26
namespace f4m_141c68020 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e28208[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysAirFieldInheritVelocityCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysAirFieldInheritVelocityCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor_2(this);
    vftable = DAT_142e28208;
    return this;
}
}   // namespace f4m_141c68020

// @f4 0x141c68040
// NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr   nipsysairfieldinheritvelocityctlr.cpp:30
namespace f4m_141c68050 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e28208[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysAirFieldInheritVelocityCtlr_ctor_2();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysAirFieldInheritVelocityCtlr_ctor_2()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vftable = DAT_142e28208;
    return this;
}
}   // namespace f4m_141c68050

// @f4 0x141c68070
// NiPSysAirFieldInheritVelocityCtlr::InterpTargetIsCorrectType   nipsysairfieldinheritvelocityctlr.cpp:35
namespace f4m_141c68080 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct PSysCtlrRTTI {
    const char* name;
    const PSysCtlrRTTI* base;
};

// src: modding community (Gamebryo NiPSysModifier: GetRTTI is vtable slot 2, its name at +0x10)
class PSysCtlrModifier {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const PSysCtlrRTTI* GetRTTI();  // slot 2

    void* unk08;
    const char* name;  // 10 (a pooled string: equal names share one pointer)
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct PSysCtlrModifierNode {
    PSysCtlrModifierNode* next;      // 00
    PSysCtlrModifierNode* previous;  // 08
    PSysCtlrModifier* element;       // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline PSysCtlrModifier* const& GetNext(PSysCtlrModifierNode*& position)
{
    PSysCtlrModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: modding community (NiParticleSystem: its modifier list at +0x170)
struct PSysCtlrSystem {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    PSysCtlrModifierNode* modifiers;  // 170
};

// src: modding community (Gamebryo NiParticleSystem::GetModifierByName, inlined)
inline PSysCtlrModifier* GetModifierByName(PSysCtlrSystem* system, const char* const& name)
{
    PSysCtlrModifierNode* position = system->modifiers;
    while (position) {
        PSysCtlrModifier* modifier = GetNext(position);
        if (modifier && modifier->name == name) {
            return modifier;
        }
    }
    return 0;
}

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const PSysCtlrRTTI* rtti, PSysCtlrModifier* object)
{
    if (!object) {
        return false;
    }
    for (const PSysCtlrRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

extern PSysCtlrRTTI NiPSysAirFieldModifier_ms_RTTI;  // NiPSysAirFieldModifier::ms_RTTI

// src: RTTI (.?AVNiPSysAirFieldInheritVelocityCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysAirFieldInheritVelocityCtlrView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    const char* modifierName;  // 50
};

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysAirFieldInheritVelocityCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysAirFieldInheritVelocityCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysAirFieldModifier.
bool InterpTargetIsCorrectType(NiPSysAirFieldInheritVelocityCtlrView* controller, PSysCtlrSystem* target)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(controller, target)) {
        return false;
    }
    PSysCtlrModifier* modifier = GetModifierByName(target, controller->modifierName);
    if (!modifier) {
        return false;
    }
    return IsKindOf(&NiPSysAirFieldModifier_ms_RTTI, modifier);
}
}   // namespace f4m_141c68080

// @f4 0x141c68110
// NiPSysAirFieldInheritVelocityCtlr::GetTargetFloatValue   nipsysairfieldinheritvelocityctlr.cpp:49
namespace f4m_141c68120 {
// The inherited velocity of the controlled air field.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Active).
class NiPSysModifier : public NiObject
{
public:
    unsigned char unknown010[0x18];
    bool active;   // 028
};

// src: RTTI (NiPSysFieldModifier); the field as the NIF format names it (src: nif.xml (NifTools), Max Distance), with
// its square after it (our own words).
class NiPSysFieldModifier : public NiPSysModifier
{
public:
    unsigned char unknown030[0x14];
    float maxDistance;          // 044
    float maxDistanceSquared;   // 048
};

// src: RTTI (NiPSysAirFieldModifier); the fields as the NIF format names them (src: nif.xml (NifTools), Air Friction,
// Inherit Velocity, Spread).
class NiPSysAirFieldModifier : public NiPSysFieldModifier
{
public:
    unsigned char unknown050[0x28];
    float airFriction;       // 078
    float inheritVelocity;   // 07C
    unsigned char unknown080[0x4];
    float spread;            // 084
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysAirFieldInheritVelocityCtlr; base NiPSysModifierFloatCtlr)
class NiPSysAirFieldInheritVelocityCtlr : public NiPSysModifierCtlr
{
public:
    void NiPSysAirFieldInheritVelocityCtlr_GetTargetFloatValue(float& value) const;
};

void NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr_GetTargetFloatValue(float& value) const
{
    value = static_cast<NiPSysAirFieldModifier*>(modifier)->inheritVelocity;
}
}   // namespace f4m_141c68120

// @f4 0x141c68120
// NiPSysAirFieldInheritVelocityCtlr::SetTargetFloatValue   nipsysairfieldinheritvelocityctlr.cpp:54
namespace f4m_141c68130 {
class NiPSysAirFieldModifier
{
public:
    unsigned char m_unused_0000[0x7c];      // +0x00
    float m_fInheritVelocity;               // +0x7c
};

class NiPSysAirFieldInheritVelocityCtlr
{
public:
    virtual void SetTargetFloatValue(float fValue);

    unsigned char m_unused_0008[0x50];      // +0x08
    NiPSysAirFieldModifier* m_pTarget;      // +0x58
};

// src: PC_PDB_2019 0x141c68130
void NiPSysAirFieldInheritVelocityCtlr::SetTargetFloatValue(float fValue)
{
    if (!(fValue >= 0.0f))
        fValue = 0.0f;
    if (fValue > 1.0f)
        fValue = 1.0f;
    m_pTarget->m_fInheritVelocity = fValue;
}
}   // namespace f4m_141c68130

// @f4 0x141c68150
// CreateNS_NiPSysAirFieldInheritVelocityCtlr::Create   nipsysairfieldinheritvelocityctlr.cpp:74
namespace f4m_141c68160 {
void NiPSysAirFieldInheritVelocityCtlr_CreateObject();

void CreateNS_NiPSysAirFieldInheritVelocityCtlr_Create(void)
{
    NiPSysAirFieldInheritVelocityCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c68160

// @f4 0x141c68160
// NiPSysAirFieldInheritVelocityCtlr::~NiPSysAirFieldInheritVelocityCtlr
namespace f4m_141c68170 {
void NiPSysModifierCtlr_dtor();

void NiPSysAirFieldInheritVelocityCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c68170

// @f4 0x141c68170
// NiPSysAirFieldInheritVelocityCtlr::`scalar deleting destructor'
namespace f4m_141c68180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysAirFieldInheritVelocityCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c68180

// @f4 0x141c681e0
// NiPSysAirFieldInheritVelocityCtlr::GetRTTI   nipsysairfieldinheritvelocityctlr.h:24
namespace f4m_141c681f0 {
struct NiRTTI;
extern const NiRTTI NiPSysAirFieldInheritVelocityCtlr_ms_RTTI;

class NiPSysAirFieldInheritVelocityCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldInheritVelocityCtlr::GetRTTI() const
{
    return &NiPSysAirFieldInheritVelocityCtlr_ms_RTTI;
}
}   // namespace f4m_141c681f0

// @f4 0x141c681f0
// NiPSysAirFieldModifier::SetInheritVelocity   nipsysairfieldmodifier.inl:76
namespace f4m_141c68200 {
class Cls141c68200 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t unk78;
    float m_f7c;

    void NiPSysAirFieldModifier_SetInheritVelocity(float v);
};
void Cls141c68200::NiPSysAirFieldModifier_SetInheritVelocity(float v)
{
    float t = v;
    if (!(v >= 0.0f)) { t = 0.0f; }
    else if (v > 1.0f) { t = 1.0f; }
    m_f7c = t;
}
}   // namespace f4m_141c68200

// @f4 0x142af2db0
// `dynamic initializer for 'NiPSysAirFieldInheritVelocityCtlr::ms_RTTI''   nipsysairfieldinheritvelocityctlr.cpp:21
namespace f4m_142af2dc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysAirFieldInheritVelocityCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAirFieldInheritVelocityCtlr type by name.  src: STRING "NiPSysAirFieldInheritVelocityCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAirFieldInheritVelocityCtlr_ms_RTTI, "NiPSysAirFieldInheritVelocityCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af2dc0
