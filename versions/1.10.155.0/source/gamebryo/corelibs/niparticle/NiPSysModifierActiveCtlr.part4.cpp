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
