#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c70280
// NiPSysEmitterDeclinationCtlr::CreateClone   nipsysemitterdeclinationctlr.cpp:61
namespace f4m_141c70290 {
// NiPSysEmitterDeclinationCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29628;  // NiPSysEmitterDeclinationCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c70290
{
	explicit ContextSave_FUN_141c70290(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterDeclinationCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterDeclinationCtlr_CreateClone(NiPSysEmitterDeclinationCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c70290 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysEmitterDeclinationCtlr), 0, false);
	NiPSysEmitterDeclinationCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterDeclinationCtlr*)memory;
		clone->vtbl = &DAT_142e29628;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c70290

// @f4 0x141c704c0
// NiPSysEmitterDeclinationCtlr::InterpTargetIsCorrectType   nipsysemitterdeclinationctlr.cpp:34
namespace f4m_141c704d0 {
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

extern PSysCtlrRTTI NiPSysEmitter_ms_RTTI;  // NiPSysEmitter::ms_RTTI

// src: RTTI (.?AVNiPSysEmitterDeclinationCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysEmitterDeclinationCtlrView {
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

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysEmitterDeclinationCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysEmitterDeclinationCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysEmitter.
bool InterpTargetIsCorrectType(NiPSysEmitterDeclinationCtlrView* controller, PSysCtlrSystem* target)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(controller, target)) {
        return false;
    }
    PSysCtlrModifier* modifier = GetModifierByName(target, controller->modifierName);
    if (!modifier) {
        return false;
    }
    return IsKindOf(&NiPSysEmitter_ms_RTTI, modifier);
}
}   // namespace f4m_141c704d0

// @f4 0x141c70560
// NiPSysEmitterDeclinationCtlr::GetTargetFloatValue   nipsysemitterdeclinationctlr.cpp:48
namespace f4m_141c70570 {
struct Inner_141c70570
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct Object_141c70570
{
    void NiPSysEmitterDeclinationCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c70570* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c70570::NiPSysEmitterDeclinationCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c70570

// @f4 0x141c70570
// NiPSysEmitterDeclinationCtlr::SetTargetFloatValue   nipsysemitterdeclinationctlr.cpp:53
namespace f4m_141c70580 {
// NiPSysEmitterDeclinationCtlr_SetTargetFloatValue: sets the float at +0x3C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c70580 {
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

struct Object_141c70580 {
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
    Inner_141c70580* inner;  // 58

    void NiPSysEmitterDeclinationCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c70580::NiPSysEmitterDeclinationCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c70580

// @f4 0x142af32a0
// `dynamic initializer for 'NiPSysEmitterDeclinationCtlr::ms_RTTI''   nipsysemitterdeclinationctlr.cpp:20
namespace f4m_142af32b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterDeclinationCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterDeclinationCtlr type by name.  src: STRING "NiPSysEmitterDeclinationCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterDeclinationCtlr_ms_RTTI, "NiPSysEmitterDeclinationCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af32b0
