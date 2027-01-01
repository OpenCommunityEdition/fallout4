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
