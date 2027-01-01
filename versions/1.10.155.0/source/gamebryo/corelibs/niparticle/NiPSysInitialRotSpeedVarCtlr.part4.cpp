#include "f4_common.h"


// @f4 0x141c74a40
// NiPSysInitialRotSpeedVarCtlr::CreateClone   nipsysinitialrotspeedvarctlr.cpp:62
namespace f4m_141c74a50 {
// NiPSysInitialRotSpeedVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2b8c8;  // NiPSysInitialRotSpeedVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c74a50
{
	explicit ContextSave_FUN_141c74a50(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysInitialRotSpeedVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysInitialRotSpeedVarCtlr_CreateClone(NiPSysInitialRotSpeedVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c74a50 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysInitialRotSpeedVarCtlr), 0, false);
	NiPSysInitialRotSpeedVarCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysInitialRotSpeedVarCtlr*)memory;
		clone->vtbl = &DAT_142e2b8c8;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c74a50

// @f4 0x141c74c80
// NiPSysInitialRotSpeedVarCtlr::InterpTargetIsCorrectType   nipsysinitialrotspeedvarctlr.cpp:34
namespace f4m_141c74c90 {
extern "C" extern const void* NiPSysRotationModifier_ms_RTTI[];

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

bool NiPSysInitialRotSpeedVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysRotationModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c74c90

// @f4 0x141c74d20
// NiPSysInitialRotSpeedVarCtlr::GetTargetFloatValue   nipsysinitialrotspeedvarctlr.cpp:48
namespace f4m_141c74d30 {
struct Inner_141c74d30
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

struct Object_141c74d30
{
    void NiPSysInitialRotSpeedVarCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c74d30* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c74d30::NiPSysInitialRotSpeedVarCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c74d30

// @f4 0x141c74d30
// NiPSysInitialRotSpeedVarCtlr::SetTargetFloatValue   nipsysinitialrotspeedvarctlr.cpp:54
namespace f4m_141c74d40 {
// NiPSysInitialRotSpeedVarCtlr_SetTargetFloatValue: sets the float at +0x34 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c74d40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t unk30;  // 30
    float    value;  // 34
};

struct Object_141c74d40 {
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
    Inner_141c74d40* inner;  // 58

    void NiPSysInitialRotSpeedVarCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c74d40::NiPSysInitialRotSpeedVarCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c74d40

// @f4 0x142af39a0
// `dynamic initializer for 'NiPSysInitialRotSpeedVarCtlr::ms_RTTI''   nipsysinitialrotspeedvarctlr.cpp:20
namespace f4m_142af39b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotSpeedVarCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotSpeedVarCtlr type by name.  src: STRING "NiPSysInitialRotSpeedVarCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotSpeedVarCtlr_ms_RTTI, "NiPSysInitialRotSpeedVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af39b0
