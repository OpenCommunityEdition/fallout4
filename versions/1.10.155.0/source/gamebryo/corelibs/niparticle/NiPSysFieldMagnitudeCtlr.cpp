#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c71fe0
// NiPSysFieldMagnitudeCtlr::CreateClone   nipsysfieldmagnitudectlr.cpp:61
namespace f4m_141c71ff0 {
// NiPSysFieldMagnitudeCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2a828;  // NiPSysFieldMagnitudeCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c71ff0
{
	explicit ContextSave_FUN_141c71ff0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysFieldMagnitudeCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysFieldMagnitudeCtlr_CreateClone(NiPSysFieldMagnitudeCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c71ff0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysFieldMagnitudeCtlr), 0, false);
	NiPSysFieldMagnitudeCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysFieldMagnitudeCtlr*)memory;
		clone->vtbl = &DAT_142e2a828;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c71ff0

// @f4 0x141c720c0
// NiPSysFieldMagnitudeCtlr::LoadBinary   nipsysfieldmagnitudectlr.cpp:76
namespace f4m_141c720d0 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysFieldMagnitudeCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c720d0

// @f4 0x141c720d0
// NiPSysFieldMagnitudeCtlr::LinkObject   nipsysfieldmagnitudectlr.cpp:81
namespace f4m_141c720e0 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysFieldMagnitudeCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c720e0

// @f4 0x141c720e0
// NiPSysFieldMagnitudeCtlr::RegisterStreamables   nipsysfieldmagnitudectlr.cpp:86
namespace f4m_141c720f0 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysFieldMagnitudeCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c720f0

// @f4 0x141c720f0
// NiPSysFieldMagnitudeCtlr::SaveBinary   nipsysfieldmagnitudectlr.cpp:91
namespace f4m_141c72100 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysFieldMagnitudeCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c72100

// @f4 0x141c72100
// NiPSysFieldMagnitudeCtlr::IsEqual   nipsysfieldmagnitudectlr.cpp:96
namespace f4m_141c72110 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysFieldMagnitudeCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c72110

// @f4 0x141c721c0
// NiPSysFieldMagnitudeCtlr::NiPSysFieldMagnitudeCtlr   nipsysfieldmagnitudectlr.cpp:25
namespace f4m_141c721d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2a828[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysFieldMagnitudeCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysFieldMagnitudeCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor_2(this);
    vftable = DAT_142e2a828;
    return this;
}
}   // namespace f4m_141c721d0

// @f4 0x141c721f0
// NiPSysFieldMagnitudeCtlr::NiPSysFieldMagnitudeCtlr   nipsysfieldmagnitudectlr.cpp:29
namespace f4m_141c72200 {
struct DispatchObject141c72200 { const void* dispatch; };
extern const char DAT_142e2a828[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c72200* self);

DispatchObject141c72200* NiPSysFieldMagnitudeCtlr_ctor_2(DispatchObject141c72200* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e2a828;
    return self;
}
}   // namespace f4m_141c72200

// @f4 0x141c72220
// NiPSysFieldMagnitudeCtlr::InterpTargetIsCorrectType   nipsysfieldmagnitudectlr.cpp:34
namespace f4m_141c72230 {
extern "C" extern const void* NiPSysFieldModifier_ms_RTTI[];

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

bool NiPSysFieldMagnitudeCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysFieldModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c72230

// @f4 0x141c722c0
// NiPSysFieldMagnitudeCtlr::GetTargetFloatValue   nipsysfieldmagnitudectlr.cpp:48
namespace f4m_141c722d0 {
struct Inner_141c722d0
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

struct Object_141c722d0
{
    void NiPSysFieldMagnitudeCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c722d0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c722d0::NiPSysFieldMagnitudeCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c722d0

// @f4 0x141c722d0
// NiPSysFieldMagnitudeCtlr::SetTargetFloatValue   nipsysfieldmagnitudectlr.cpp:53
namespace f4m_141c722e0 {
// NiPSysFieldMagnitudeCtlr_SetTargetFloatValue: sets the float at +0x38 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c722e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    float    value;  // 38
};

struct Object_141c722e0 {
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
    Inner_141c722e0* inner;  // 58

    void NiPSysFieldMagnitudeCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c722e0::NiPSysFieldMagnitudeCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c722e0

// @f4 0x141c722e0
// CreateNS_NiPSysFieldMagnitudeCtlr::Create   nipsysfieldmagnitudectlr.cpp:73
namespace f4m_141c722f0 {
void NiPSysFieldMagnitudeCtlr_CreateObject();

void CreateNS_NiPSysFieldMagnitudeCtlr_Create(void)
{
    NiPSysFieldMagnitudeCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c722f0

// @f4 0x141c722f0
// NiPSysFieldMagnitudeCtlr::~NiPSysFieldMagnitudeCtlr
namespace f4m_141c72300 {
void NiPSysModifierCtlr_dtor();

void NiPSysFieldMagnitudeCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c72300

// @f4 0x141c72300
// NiPSysFieldMagnitudeCtlr::`scalar deleting destructor'
namespace f4m_141c72310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysFieldMagnitudeCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c72310

// @f4 0x141c72370
// NiPSysFieldMagnitudeCtlr::GetRTTI   nipsysfieldmagnitudectlr.h:24
namespace f4m_141c72380 {
struct NiRTTI;
extern const NiRTTI NiPSysFieldMagnitudeCtlr_ms_RTTI;

class NiPSysFieldMagnitudeCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldMagnitudeCtlr::GetRTTI() const
{
    return &NiPSysFieldMagnitudeCtlr_ms_RTTI;
}
}   // namespace f4m_141c72380

// @f4 0x141c72380
// NiPSysFieldModifier::SetMagnitude   nipsysfieldmodifier.inl:31
namespace f4m_141c72390 {
struct ObjectWithFloat38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  float value38;
};

void NiPSysFieldModifier_SetMagnitude(ObjectWithFloat38 *object, float value) {
  object->value38 = value;
}
}   // namespace f4m_141c72390

// @f4 0x142af3620
// `dynamic initializer for 'NiPSysFieldMagnitudeCtlr::ms_RTTI''   nipsysfieldmagnitudectlr.cpp:20
namespace f4m_142af3630 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldMagnitudeCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldMagnitudeCtlr type by name.  src: STRING "NiPSysFieldMagnitudeCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldMagnitudeCtlr_ms_RTTI, "NiPSysFieldMagnitudeCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3630
