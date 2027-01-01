#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c73500
// NiPSysGravityStrengthCtlr::CreateClone   nipsysgravitystrengthctlr.cpp:61
namespace f4m_141c73510 {
// NiPSysGravityStrengthCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2ae38;  // NiPSysGravityStrengthCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c73510
{
	explicit ContextSave_FUN_141c73510(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysGravityStrengthCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysGravityStrengthCtlr_CreateClone(NiPSysGravityStrengthCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c73510 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysGravityStrengthCtlr), 0, false);
	NiPSysGravityStrengthCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysGravityStrengthCtlr*)memory;
		clone->vtbl = &DAT_142e2ae38;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c73510

// @f4 0x141c73740
// NiPSysGravityStrengthCtlr::InterpTargetIsCorrectType   nipsysgravitystrengthctlr.cpp:34
namespace f4m_141c73750 {
extern "C" extern const void* NiPSysGravityModifier_ms_RTTI[];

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

bool NiPSysGravityStrengthCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysGravityModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c73750

// @f4 0x141c737e0
// NiPSysGravityStrengthCtlr::GetTargetFloatValue   nipsysgravitystrengthctlr.cpp:48
namespace f4m_141c737f0 {
struct Inner_141c737f0
{
    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

struct Object_141c737f0
{
    void NiPSysGravityStrengthCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c737f0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c737f0::NiPSysGravityStrengthCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c737f0

// @f4 0x141c737f0
// NiPSysGravityStrengthCtlr::SetTargetFloatValue   nipsysgravitystrengthctlr.cpp:53
namespace f4m_141c73800 {
void NiPSysGravityStrengthCtlr_SetTargetFloatValue(void *object, float value) {
  char *bytes = static_cast<char *>(object);
  void *nested = *reinterpret_cast<void **>(bytes + 0x58);
  *reinterpret_cast<float *>(static_cast<char *>(nested) + 0x48) = value;
}
}   // namespace f4m_141c73800

// @f4 0x142af3770
// `dynamic initializer for 'NiPSysGravityStrengthCtlr::ms_RTTI''   nipsysgravitystrengthctlr.cpp:20
namespace f4m_142af3780 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityStrengthCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityStrengthCtlr type by name.  src: STRING "NiPSysGravityStrengthCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityStrengthCtlr_ms_RTTI, "NiPSysGravityStrengthCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3780
