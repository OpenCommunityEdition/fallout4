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

// @f4 0x141c74b20
// NiPSysInitialRotSpeedVarCtlr::LoadBinary   nipsysinitialrotspeedvarctlr.cpp:77
namespace f4m_141c74b30 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysInitialRotSpeedVarCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c74b30

// @f4 0x141c74b30
// NiPSysInitialRotSpeedVarCtlr::LinkObject   nipsysinitialrotspeedvarctlr.cpp:82
namespace f4m_141c74b40 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysInitialRotSpeedVarCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c74b40

// @f4 0x141c74b40
// NiPSysInitialRotSpeedVarCtlr::RegisterStreamables   nipsysinitialrotspeedvarctlr.cpp:87
namespace f4m_141c74b50 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysInitialRotSpeedVarCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c74b50

// @f4 0x141c74b50
// NiPSysInitialRotSpeedVarCtlr::SaveBinary   nipsysinitialrotspeedvarctlr.cpp:92
namespace f4m_141c74b60 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysInitialRotSpeedVarCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c74b60

// @f4 0x141c74b60
// NiPSysInitialRotSpeedVarCtlr::IsEqual   nipsysinitialrotspeedvarctlr.cpp:97
namespace f4m_141c74b70 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysInitialRotSpeedVarCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c74b70

// @f4 0x141c74c20
// NiPSysInitialRotSpeedVarCtlr::NiPSysInitialRotSpeedVarCtlr   nipsysinitialrotspeedvarctlr.cpp:25
namespace f4m_141c74c30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2b8c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysInitialRotSpeedVarCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysInitialRotSpeedVarCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor_2(this);
    vftable = DAT_142e2b8c8;
    return this;
}
}   // namespace f4m_141c74c30

// @f4 0x141c74c50
// NiPSysInitialRotSpeedVarCtlr::NiPSysInitialRotSpeedVarCtlr   nipsysinitialrotspeedvarctlr.cpp:29
namespace f4m_141c74c60 {
struct DispatchObject141c74c60 { const void* dispatch; };
extern const char DAT_142e2b8c8[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c74c60* self);

DispatchObject141c74c60* NiPSysInitialRotSpeedVarCtlr_ctor_2(DispatchObject141c74c60* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e2b8c8;
    return self;
}
}   // namespace f4m_141c74c60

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

// @f4 0x141c74d40
// CreateNS_NiPSysInitialRotSpeedVarCtlr::Create   nipsysinitialrotspeedvarctlr.cpp:74
namespace f4m_141c74d50 {
void NiPSysInitialRotSpeedVarCtlr_CreateObject();

void CreateNS_NiPSysInitialRotSpeedVarCtlr_Create(void)
{
    NiPSysInitialRotSpeedVarCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c74d50

// @f4 0x141c74d50
// NiPSysInitialRotSpeedVarCtlr::~NiPSysInitialRotSpeedVarCtlr
namespace f4m_141c74d60 {
void NiPSysModifierCtlr_dtor();

void NiPSysInitialRotSpeedVarCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c74d60

// @f4 0x141c74d60
// NiPSysInitialRotSpeedVarCtlr::`scalar deleting destructor'
namespace f4m_141c74d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysInitialRotSpeedVarCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c74d70

// @f4 0x141c74dd0
// NiPSysInitialRotSpeedVarCtlr::GetRTTI   nipsysinitialrotspeedvarctlr.h:24
namespace f4m_141c74de0 {
struct NiRTTI;
extern const NiRTTI NiPSysInitialRotSpeedVarCtlr_ms_RTTI;

class NiPSysInitialRotSpeedVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotSpeedVarCtlr::GetRTTI() const
{
    return &NiPSysInitialRotSpeedVarCtlr_ms_RTTI;
}
}   // namespace f4m_141c74de0

// @f4 0x141c74de0
// NiPSysRotationModifier::SetInitialRotSpeedVar   nipsysrotationmodifier.inl:32
namespace f4m_141c74df0 {
// movss dword ptr [rcx + 0x34], xmm1. // src: reasoned name

void NiPSysRotationModifier_SetInitialRotSpeedVar(void* self, float a1)
{
    *(float*)((char*)self + 0x34) = a1;
}
}   // namespace f4m_141c74df0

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
