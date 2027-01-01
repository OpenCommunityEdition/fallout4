#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

// @f4 0x141c67a30
// NiPSysAirFieldAirFrictionCtlr::CreateClone   nipsysairfieldairfrictionctlr.cpp:62
namespace f4m_141c67a40 {
// NiPSysAirFieldAirFrictionCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e27fc8;  // NiPSysAirFieldAirFrictionCtlr vtable

struct NiCloningProcess;

struct ContextSave_FUN_141c67a40
{
	explicit ContextSave_FUN_141c67a40(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysAirFieldAirFrictionCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysAirFieldAirFrictionCtlr_CreateClone(NiPSysAirFieldAirFrictionCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c67a40 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysAirFieldAirFrictionCtlr), 0, false);
	NiPSysAirFieldAirFrictionCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysAirFieldAirFrictionCtlr*)memory;
		clone->vtbl = &DAT_142e27fc8;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c67a40

// @f4 0x141c67b10
// NiPSysAirFieldAirFrictionCtlr::LoadBinary   nipsysairfieldairfrictionctlr.cpp:77
namespace f4m_141c67b20 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysAirFieldAirFrictionCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c67b20

// @f4 0x141c67b20
// NiPSysAirFieldAirFrictionCtlr::LinkObject   nipsysairfieldairfrictionctlr.cpp:82
namespace f4m_141c67b30 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysAirFieldAirFrictionCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c67b30

// @f4 0x141c67b30
// NiPSysAirFieldAirFrictionCtlr::RegisterStreamables   nipsysairfieldairfrictionctlr.cpp:87
namespace f4m_141c67b40 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysAirFieldAirFrictionCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c67b40

// @f4 0x141c67b40
// NiPSysAirFieldAirFrictionCtlr::SaveBinary   nipsysairfieldairfrictionctlr.cpp:92
namespace f4m_141c67b50 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysAirFieldAirFrictionCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c67b50

// @f4 0x141c67b50
// NiPSysAirFieldAirFrictionCtlr::IsEqual   nipsysairfieldairfrictionctlr.cpp:97
namespace f4m_141c67b60 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysAirFieldAirFrictionCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c67b60

// @f4 0x141c67b60
// NiPSysAirFieldAirFrictionCtlr::CreateObject   nipsysairfieldairfrictionctlr.cpp:74
namespace f4m_141c67b70 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct NiPSysAirFieldAirFrictionCtlr;

void NiPSysModifierFloatCtlr_ctor(NiPSysAirFieldAirFrictionCtlr* controller) throw(); // base class constructor

// src: RTTI
struct NiPSysAirFieldAirFrictionCtlr
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysAirFieldAirFrictionCtlr() {}
    virtual void unk00();

    uint8_t unk08[0x58];
};

// Creates a controller in memory context 0x3E.
NiPSysAirFieldAirFrictionCtlr* NiPSysAirFieldAirFrictionCtlr_CreateObject()
{
    MemoryContextScope scope(0x3E);
    NiPSysAirFieldAirFrictionCtlr* controller =
        static_cast<NiPSysAirFieldAirFrictionCtlr*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(NiPSysAirFieldAirFrictionCtlr), 0, false));
    if (controller)
    {
        NiPSysModifierFloatCtlr_ctor(controller);
        controller->NiPSysAirFieldAirFrictionCtlr::NiPSysAirFieldAirFrictionCtlr();
        return controller;
    }
    return NULL;
}
}   // namespace f4m_141c67b70

// @f4 0x141c67c10
// NiPSysAirFieldAirFrictionCtlr::NiPSysAirFieldAirFrictionCtlr   nipsysairfieldairfrictionctlr.cpp:26
namespace f4m_141c67c20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e27fc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysAirFieldAirFrictionCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysAirFieldAirFrictionCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor_2(this);
    vftable = DAT_142e27fc8;
    return this;
}
}   // namespace f4m_141c67c20

// @f4 0x141c67c40
// NiPSysAirFieldAirFrictionCtlr::NiPSysAirFieldAirFrictionCtlr   nipsysairfieldairfrictionctlr.cpp:30
namespace f4m_141c67c50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e27fc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysAirFieldAirFrictionCtlr_ctor_2();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysAirFieldAirFrictionCtlr_ctor_2()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vftable = DAT_142e27fc8;
    return this;
}
}   // namespace f4m_141c67c50

// @f4 0x141c67c70
// NiPSysAirFieldAirFrictionCtlr::InterpTargetIsCorrectType   nipsysairfieldairfrictionctlr.cpp:35
namespace f4m_141c67c80 {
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

// src: RTTI (.?AVNiPSysAirFieldAirFrictionCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysAirFieldAirFrictionCtlrView {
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

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysAirFieldAirFrictionCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysAirFieldAirFrictionCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysAirFieldModifier.
bool InterpTargetIsCorrectType(NiPSysAirFieldAirFrictionCtlrView* controller, PSysCtlrSystem* target)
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
}   // namespace f4m_141c67c80

// @f4 0x141c67d10
// NiPSysAirFieldAirFrictionCtlr::GetTargetFloatValue   nipsysairfieldairfrictionctlr.cpp:49
namespace f4m_141c67d20 {
// The air friction of the controlled air field.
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

// src: RTTI (NiPSysAirFieldAirFrictionCtlr; base NiPSysModifierFloatCtlr)
class NiPSysAirFieldAirFrictionCtlr : public NiPSysModifierCtlr
{
public:
    void NiPSysAirFieldAirFrictionCtlr_GetTargetFloatValue(float& value) const;
};

void NiPSysAirFieldAirFrictionCtlr::NiPSysAirFieldAirFrictionCtlr_GetTargetFloatValue(float& value) const
{
    value = static_cast<NiPSysAirFieldModifier*>(modifier)->airFriction;
}
}   // namespace f4m_141c67d20

// @f4 0x141c67d50
// CreateNS_NiPSysAirFieldAirFrictionCtlr::Create   nipsysairfieldairfrictionctlr.cpp:74
namespace f4m_141c67d60 {
void NiPSysAirFieldAirFrictionCtlr_CreateObject();

void CreateNS_NiPSysAirFieldAirFrictionCtlr_Create(void)
{
    NiPSysAirFieldAirFrictionCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c67d60

// @f4 0x141c67d60
// NiPSysAirFieldAirFrictionCtlr::~NiPSysAirFieldAirFrictionCtlr
namespace f4m_141c67d70 {
void NiPSysModifierCtlr_dtor();

void NiPSysAirFieldAirFrictionCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c67d70

// @f4 0x141c67d70
// NiPSysModifierFloatCtlr::~NiPSysModifierFloatCtlr
namespace f4m_141c67d80 {
void NiPSysModifierCtlr_dtor();

void NiPSysModifierFloatCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c67d80

// @f4 0x141c67d80
// NiPSysAirFieldAirFrictionCtlr::`scalar deleting destructor'
namespace f4m_141c67d90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysAirFieldAirFrictionCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c67d90

// @f4 0x141c67df0
// NiPSysAirFieldAirFrictionCtlr::GetRTTI   nipsysairfieldairfrictionctlr.h:24
namespace f4m_141c67e00 {
struct NiRTTI;
extern const NiRTTI NiPSysAirFieldAirFrictionCtlr_ms_RTTI;

class NiPSysAirFieldAirFrictionCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldAirFrictionCtlr::GetRTTI() const
{
    return &NiPSysAirFieldAirFrictionCtlr_ms_RTTI;
}
}   // namespace f4m_141c67e00

// @f4 0x142af2d40
// `dynamic initializer for 'NiPSysAirFieldAirFrictionCtlr::ms_RTTI''   nipsysairfieldairfrictionctlr.cpp:21
namespace f4m_142af2d50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysAirFieldAirFrictionCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAirFieldAirFrictionCtlr type by name.  src: STRING "NiPSysAirFieldAirFrictionCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAirFieldAirFrictionCtlr_ms_RTTI, "NiPSysAirFieldAirFrictionCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af2d50
