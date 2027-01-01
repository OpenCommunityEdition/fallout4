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

// @f4 0x141c735e0
// NiPSysGravityStrengthCtlr::LoadBinary   nipsysgravitystrengthctlr.cpp:76
namespace f4m_141c735f0 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysGravityStrengthCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c735f0

// @f4 0x141c735f0
// NiPSysGravityStrengthCtlr::LinkObject   nipsysgravitystrengthctlr.cpp:81
namespace f4m_141c73600 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysGravityStrengthCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c73600

// @f4 0x141c73600
// NiPSysGravityStrengthCtlr::RegisterStreamables   nipsysgravitystrengthctlr.cpp:86
namespace f4m_141c73610 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysGravityStrengthCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c73610

// @f4 0x141c73610
// NiPSysGravityStrengthCtlr::SaveBinary   nipsysgravitystrengthctlr.cpp:91
namespace f4m_141c73620 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysGravityStrengthCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c73620

// @f4 0x141c73620
// NiPSysGravityStrengthCtlr::IsEqual   nipsysgravitystrengthctlr.cpp:96
namespace f4m_141c73630 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysGravityStrengthCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c73630

// @f4 0x141c736e0
// NiPSysGravityStrengthCtlr::NiPSysGravityStrengthCtlr   nipsysgravitystrengthctlr.cpp:25
namespace f4m_141c736f0 {
struct DispatchObject141c736f0 { const void* dispatch; };
extern const char DAT_142e2ae38[];
void NiPSysModifierFloatCtlr_ctor_2(DispatchObject141c736f0* self);

DispatchObject141c736f0* NiPSysGravityStrengthCtlr_ctor(DispatchObject141c736f0* self)
{
    NiPSysModifierFloatCtlr_ctor_2(self);
    self->dispatch = DAT_142e2ae38;
    return self;
}
}   // namespace f4m_141c736f0

// @f4 0x141c73710
// NiPSysGravityStrengthCtlr::NiPSysGravityStrengthCtlr   nipsysgravitystrengthctlr.cpp:29
namespace f4m_141c73720 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2ae38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysGravityStrengthCtlr_ctor_2();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysGravityStrengthCtlr_ctor_2()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vftable = DAT_142e2ae38;
    return this;
}
}   // namespace f4m_141c73720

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

// @f4 0x141c73800
// CreateNS_NiPSysGravityStrengthCtlr::Create   nipsysgravitystrengthctlr.cpp:73
namespace f4m_141c73810 {
void NiPSysGravityStrengthCtlr_CreateObject();

void CreateNS_NiPSysGravityStrengthCtlr_Create(void)
{
    NiPSysGravityStrengthCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c73810

// @f4 0x141c73810
// NiPSysGravityStrengthCtlr::~NiPSysGravityStrengthCtlr
namespace f4m_141c73820 {
void NiPSysModifierCtlr_dtor();

void NiPSysGravityStrengthCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c73820

// @f4 0x141c73820
// NiPSysGravityStrengthCtlr::`scalar deleting destructor'
namespace f4m_141c73830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysGravityStrengthCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c73830

// @f4 0x141c73880
// NiPSysGravityStrengthCtlr::GetRTTI   nipsysgravitystrengthctlr.h:24
namespace f4m_141c73890 {
struct NiRTTI;
extern const NiRTTI NiPSysGravityStrengthCtlr_ms_RTTI;

class NiPSysGravityStrengthCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityStrengthCtlr::GetRTTI() const
{
    return &NiPSysGravityStrengthCtlr_ms_RTTI;
}
}   // namespace f4m_141c73890

// @f4 0x141c73890
// NiPSysGravityModifier::GetStrength   nipsysgravitymodifier.inl:46
namespace f4m_141c738a0 {
struct Self141c738a0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float NiPSysGravityModifier_GetStrength(Self141c738a0* self)
{
    return self->value;
}
}   // namespace f4m_141c738a0

// @f4 0x141c738a0
// NiPSysGravityModifier::SetStrength   nipsysgravitymodifier.inl:51
namespace f4m_141c738b0 {
struct Self141c738b0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
void NiPSysGravityModifier_SetStrength(Self141c738b0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c738b0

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
