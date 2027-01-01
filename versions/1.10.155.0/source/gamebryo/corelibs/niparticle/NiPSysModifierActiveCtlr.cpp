#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141c74df0
// NiPSysModifierActiveCtlr::CreateClone   nipsysmodifieractivectlr.cpp:67
namespace f4m_141c74e00 {
// NiPSysModifierActiveCtlr::CreateClone (vtable slot 26): makes a new object on the game
// heap (memory context 0x3E) and copies the base members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierBoolCtlr_ctor(void* self);
void NiPSysModifierBoolCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2bb08;  // NiPSysModifierActiveCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c74e00
{
	explicit ContextSave_FUN_141c74e00(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysModifierActiveCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysModifierActiveCtlr_CreateClone(NiPSysModifierActiveCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c74e00 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysModifierActiveCtlr), 0, false);
	NiPSysModifierActiveCtlr* clone;
	if (memory) {
		NiPSysModifierBoolCtlr_ctor(memory);
		clone = (NiPSysModifierActiveCtlr*)memory;
		clone->vtbl = &DAT_142e2bb08;
	} else
		clone = 0;
	NiPSysModifierBoolCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c74e00

// @f4 0x141c74ed0
// NiPSysModifierActiveCtlr::LoadBinary   nipsysmodifieractivectlr.cpp:82
namespace f4m_141c74ee0 {
void NiPSysModifierBoolCtlr_LoadBinary();

void NiPSysModifierActiveCtlr_LoadBinary(void)
{
    NiPSysModifierBoolCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c74ee0

// @f4 0x141c74ee0
// NiPSysModifierActiveCtlr::LinkObject   nipsysmodifieractivectlr.cpp:87
namespace f4m_141c74ef0 {
void NiPSysModifierBoolCtlr_LinkObject();

void NiPSysModifierActiveCtlr_LinkObject(void)
{
    NiPSysModifierBoolCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c74ef0

// @f4 0x141c74ef0
// NiPSysModifierActiveCtlr::RegisterStreamables   nipsysmodifieractivectlr.cpp:92
namespace f4m_141c74f00 {
void NiPSysModifierBoolCtlr_RegisterStreamables();

void NiPSysModifierActiveCtlr_RegisterStreamables(void)
{
    NiPSysModifierBoolCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c74f00

// @f4 0x141c74f00
// NiPSysModifierActiveCtlr::SaveBinary   nipsysmodifieractivectlr.cpp:97
namespace f4m_141c74f10 {
// src: PC_PDB_2019 0x141c74f10
class NiStream;

class NiPSysModifierBoolCtlr
{
public:
    virtual void SaveBinary(NiStream& kStream);
};

class NiPSysModifierActiveCtlr : public NiPSysModifierBoolCtlr
{
public:
    virtual void SaveBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c74f10
void NiPSysModifierActiveCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::SaveBinary(kStream);
}
}   // namespace f4m_141c74f10

// @f4 0x141c74f10
// NiPSysModifierActiveCtlr::IsEqual   nipsysmodifieractivectlr.cpp:102
namespace f4m_141c74f20 {
void NiPSysModifierBoolCtlr_IsEqual();

void NiPSysModifierActiveCtlr_IsEqual(void)
{
    NiPSysModifierBoolCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c74f20

// @f4 0x141c74fd0
// NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr   nipsysmodifieractivectlr.cpp:24
namespace f4m_141c74fe0 {
// Particle-system controller that switches a modifier on and off.  src: RTTI
class NiPSysModifierActiveCtlr {
public:
    NiPSysModifierActiveCtlr* NiPSysModifierActiveCtlr_ctor();

    const void* const* vtable;
};

extern const void* DAT_142e2bb08[];

// NiPSysModifierBoolCtlr constructor.
void NiPSysModifierBoolCtlr_ctor_2(NiPSysModifierActiveCtlr* controller);

// Constructor: builds the bool-controller base, then installs this class's vtable.
NiPSysModifierActiveCtlr* NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr_ctor()
{
    NiPSysModifierBoolCtlr_ctor_2(this);
    vtable = DAT_142e2bb08;
    return this;
}
}   // namespace f4m_141c74fe0

// @f4 0x141c75000
// NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr   nipsysmodifieractivectlr.cpp:28
namespace f4m_141c75010 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2bb08[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysModifierActiveCtlr_ctor_2();
};
// Base class constructor.
void NiPSysModifierBoolCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysModifierActiveCtlr_ctor_2()
{
    NiPSysModifierBoolCtlr_ctor(this);
    vftable = DAT_142e2bb08;
    return this;
}
}   // namespace f4m_141c75010

// @f4 0x141c75030
// NiPSysModifierActiveCtlr::InterpTargetIsCorrectType   nipsysmodifieractivectlr.cpp:33
namespace f4m_141c75040 {
class BSFixedString;

// src: reasoned layout. A particle-system modifier: its name.
struct NiPSysModifier {
    void* unk00;
    void* unk08;
    const char* name;  // 10
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct ModifierListNode {
    ModifierListNode* next;     // 00
    ModifierListNode* previous; // 08
    NiPSysModifier* element;    // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline NiPSysModifier* const& GetNext(ModifierListNode*& position)
{
    NiPSysModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: modding community (NiParticleSystem: its modifier list at +0x170)
struct NiParticleSystem {
    void* unk000;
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
    ModifierListNode* modifiers;  // 170
};

// src: RTTI (.?AVNiPSysModifierActiveCtlr@@); fields from this function
class NiPSysModifierActiveCtlr {
public:
    virtual ~NiPSysModifierActiveCtlr();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    const char* modifierName;  // 50
};

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysModifierActiveCtlr* controller, NiParticleSystem* target);  // the base type check

// src: modding community (NiTimeController::TargetIsRequiredType, slot 63, here NiPSysModifierCtlr's) and RTTI. The
// target must pass the base check and hold a modifier with the controller's modifier name.
bool TargetIsRequiredType(NiPSysModifierActiveCtlr* controller, NiParticleSystem* target)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(controller, target)) {
        return false;
    }
    ModifierListNode* node = target->modifiers;
    while (node) {
        NiPSysModifier* modifier = GetNext(node);
        if (modifier && modifier->name == controller->modifierName) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141c75040

// @f4 0x141c750a0
// NiPSysModifierActiveCtlr::GetTargetBoolValue   nipsysmodifieractivectlr.cpp:49
namespace f4m_141c750b0 {
// Whether the controlled modifier is active.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Active).
class NiPSysModifier : public NiObject
{
public:
    unsigned char unknown010[0x18];
    bool active;   // 028
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysModifierActiveCtlr; base NiPSysModifierBoolCtlr)
class NiPSysModifierActiveCtlr : public NiPSysModifierCtlr
{
public:
    void NiPSysModifierActiveCtlr_GetTargetBoolValue(bool& value) const;
};

void NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr_GetTargetBoolValue(bool& value) const
{
    value = static_cast<NiPSysModifier*>(modifier)->active;
}
}   // namespace f4m_141c750b0

// @f4 0x141c750c0
// NiPSysModifierActiveCtlr::SetTargetBoolValue   nipsysmodifieractivectlr.cpp:55
namespace f4m_141c750d0 {
// NiPSysModifierActiveCtlr_SetTargetBoolValue: NiPSysModifierActiveCtlr, virtual function slot 66.
class Modifier_141c750d0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void SetActive(uint8_t active);

    char pad08[0x20];
    uint8_t active;     // 0x28
};

class NiPSysModifierActiveCtlr {
public:
    void NiPSysModifierActiveCtlr_SetTargetBoolValue(uint8_t value);

    char pad[0x58];
    Modifier_141c750d0* target;     // 0x58
};

void NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr_SetTargetBoolValue(uint8_t value)
{
    Modifier_141c750d0* t = target;
    if (t->active != value) {
        t->SetActive(value);
    }
}
}   // namespace f4m_141c750d0

// @f4 0x141c750e0
// CreateNS_NiPSysModifierActiveCtlr::Create   nipsysmodifieractivectlr.cpp:79
namespace f4m_141c750f0 {
void NiPSysModifierActiveCtlr_CreateObject();

void CreateNS_NiPSysModifierActiveCtlr_Create(void)
{
    NiPSysModifierActiveCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c750f0

// @f4 0x141c750f0
// NiPSysModifierActiveCtlr::~NiPSysModifierActiveCtlr
namespace f4m_141c75100 {
void NiPSysModifierCtlr_dtor();

void NiPSysModifierActiveCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c75100

// @f4 0x141c75100
// NiPSysModifierBoolCtlr::~NiPSysModifierBoolCtlr
namespace f4m_141c75110 {
void NiPSysModifierCtlr_dtor();

void NiPSysModifierBoolCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c75110

// @f4 0x141c75110
// NiPSysModifierActiveCtlr::`scalar deleting destructor'
namespace f4m_141c75120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysModifierActiveCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c75120

// @f4 0x141c75180
// NiPSysModifierActiveCtlr::GetRTTI   nipsysmodifieractivectlr.h:26
namespace f4m_141c75190 {
struct NiRTTI;
extern const NiRTTI NiPSysModifierActiveCtlr_ms_RTTI;

class NiPSysModifierActiveCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierActiveCtlr::GetRTTI() const
{
    return &NiPSysModifierActiveCtlr_ms_RTTI;
}
}   // namespace f4m_141c75190

// @f4 0x142af3a10
// `dynamic initializer for 'NiPSysModifierActiveCtlr::ms_RTTI''   nipsysmodifieractivectlr.cpp:19
namespace f4m_142af3a20 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierActiveCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierBoolCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierActiveCtlr type by name.  src: STRING "NiPSysModifierActiveCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierActiveCtlr_ms_RTTI, "NiPSysModifierActiveCtlr", &NiPSysModifierBoolCtlr_ms_RTTI);
}
}   // namespace f4m_142af3a20
