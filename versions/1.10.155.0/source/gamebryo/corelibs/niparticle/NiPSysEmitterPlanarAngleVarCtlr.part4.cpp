#include "f4_common.h"


// @f4 0x141c714d0
// NiPSysEmitterPlanarAngleVarCtlr::CreateClone   nipsysemitterplanaranglevarctlr.cpp:61
namespace f4m_141c714e0 {
// NiPSysEmitterPlanarAngleVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2a168;  // NiPSysEmitterPlanarAngleVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c714e0
{
	explicit ContextSave_FUN_141c714e0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterPlanarAngleVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterPlanarAngleVarCtlr_CreateClone(NiPSysEmitterPlanarAngleVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c714e0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysEmitterPlanarAngleVarCtlr), 0, false);
	NiPSysEmitterPlanarAngleVarCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterPlanarAngleVarCtlr*)memory;
		clone->vtbl = &DAT_142e2a168;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c714e0

// @f4 0x141c71710
// NiPSysEmitterPlanarAngleVarCtlr::InterpTargetIsCorrectType   nipsysemitterplanaranglevarctlr.cpp:34
namespace f4m_141c71720 {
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

bool NiPSysEmitterPlanarAngleVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c71720

// @f4 0x141c717b0
// NiPSysEmitterPlanarAngleVarCtlr::GetTargetFloatValue   nipsysemitterplanaranglevarctlr.cpp:48
namespace f4m_141c717c0 {
struct Inner_141c717c0
{
    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

struct Object_141c717c0
{
    void NiPSysEmitterPlanarAngleVarCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c717c0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c717c0::NiPSysEmitterPlanarAngleVarCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c717c0

// @f4 0x141c717c0
// NiPSysEmitterPlanarAngleVarCtlr::SetTargetFloatValue   nipsysemitterplanaranglevarctlr.cpp:53
namespace f4m_141c717d0 {
// NiPSysEmitterPlanarAngleVarCtlr_SetTargetFloatValue: sets the float at +0x48 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c717d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    float    value;  // 48
};

struct Object_141c717d0 {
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
    Inner_141c717d0* inner;  // 58

    void NiPSysEmitterPlanarAngleVarCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c717d0::NiPSysEmitterPlanarAngleVarCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c717d0

// @f4 0x141c717d0
// CreateNS_NiPSysEmitterPlanarAngleVarCtlr::Create   nipsysemitterplanaranglevarctlr.cpp:73
namespace f4m_141c717e0 {
// src: PC_PDB_2019 0x141c717e0
class NiPSysModifierFloatCtlr;
extern void NiPSysEmitterPlanarAngleVarCtlr_CreateObject(NiPSysModifierFloatCtlr* controller);

class __declspec(novtable) NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysModifierFloatCtlr() { NiPSysEmitterPlanarAngleVarCtlr_CreateObject(this); }
};

class __declspec(novtable) NiPSysEmitterPlanarAngleVarCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysEmitterPlanarAngleVarCtlr();
};

// src: PC_PDB_2019 0x141c717e0
NiPSysEmitterPlanarAngleVarCtlr::~NiPSysEmitterPlanarAngleVarCtlr()
{
}
}   // namespace f4m_141c717e0

// @f4 0x142af34d0
// `dynamic initializer for 'NiPSysEmitterPlanarAngleVarCtlr::ms_RTTI''   nipsysemitterplanaranglevarctlr.cpp:20
namespace f4m_142af34e0 {
// A type information block: the class name and the block of its base class.
struct NiRTTI
{
    const char* name;
    const NiRTTI* base;
};

extern NiRTTI NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI;   // this controller's block
extern NiRTTI NiPSysModifierFloatCtlr_ms_RTTI;   // the float controller block it derives from

NiRTTI* NiRTTI_ctor(NiRTTI* rtti, const char* name, const NiRTTI* base);

// Initialises the emitter controller's type information block.
NiRTTI* init_ms_RTTI()
{
    return NiRTTI_ctor(&NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI, "NiPSysEmitterPlanarAngleVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af34e0
