#include "f4_common.h"


// @f4 0x141c71120
// NiPSysEmitterPlanarAngleCtlr::CreateClone   nipsysemitterplanaranglectlr.cpp:61
namespace f4m_141c71130 {
// NiPSysEmitterPlanarAngleCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29f28;  // NiPSysEmitterPlanarAngleCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c71130
{
	explicit ContextSave_FUN_141c71130(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterPlanarAngleCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterPlanarAngleCtlr_CreateClone(NiPSysEmitterPlanarAngleCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c71130 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysEmitterPlanarAngleCtlr), 0, false);
	NiPSysEmitterPlanarAngleCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterPlanarAngleCtlr*)memory;
		clone->vtbl = &DAT_142e29f28;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c71130

// @f4 0x141c71200
// NiPSysEmitterPlanarAngleCtlr::LoadBinary   nipsysemitterplanaranglectlr.cpp:76
namespace f4m_141c71210 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterPlanarAngleCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c71210

// @f4 0x141c71210
// NiPSysEmitterPlanarAngleCtlr::LinkObject   nipsysemitterplanaranglectlr.cpp:81
namespace f4m_141c71220 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterPlanarAngleCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c71220

// @f4 0x141c71220
// NiPSysEmitterPlanarAngleCtlr::RegisterStreamables   nipsysemitterplanaranglectlr.cpp:86
namespace f4m_141c71230 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterPlanarAngleCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c71230

// @f4 0x141c71230
// NiPSysEmitterPlanarAngleCtlr::SaveBinary   nipsysemitterplanaranglectlr.cpp:91
namespace f4m_141c71240 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterPlanarAngleCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c71240

// @f4 0x141c71240
// NiPSysEmitterPlanarAngleCtlr::IsEqual   nipsysemitterplanaranglectlr.cpp:96
namespace f4m_141c71250 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterPlanarAngleCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c71250

// @f4 0x141c71300
// NiPSysEmitterPlanarAngleCtlr::NiPSysEmitterPlanarAngleCtlr   nipsysemitterplanaranglectlr.cpp:25
namespace f4m_141c71310 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e29f28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysEmitterPlanarAngleCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysEmitterPlanarAngleCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor_2(this);
    vftable = DAT_142e29f28;
    return this;
}
}   // namespace f4m_141c71310

// @f4 0x141c71330
// NiPSysEmitterPlanarAngleCtlr::NiPSysEmitterPlanarAngleCtlr   nipsysemitterplanaranglectlr.cpp:29
namespace f4m_141c71340 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e29f28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysEmitterPlanarAngleCtlr_ctor_2();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysEmitterPlanarAngleCtlr_ctor_2()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vftable = DAT_142e29f28;
    return this;
}
}   // namespace f4m_141c71340

// @f4 0x141c71360
// NiPSysEmitterPlanarAngleCtlr::InterpTargetIsCorrectType   nipsysemitterplanaranglectlr.cpp:34
namespace f4m_141c71370 {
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

bool NiPSysEmitterPlanarAngleCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c71370

// @f4 0x141c71400
// NiPSysEmitterPlanarAngleCtlr::GetTargetFloatValue   nipsysemitterplanaranglectlr.cpp:48
namespace f4m_141c71410 {
struct Inner_141c71410
{
    uint8_t unk00[0x44];
    uint32_t value; // 0x44
};

struct Object_141c71410
{
    void NiPSysEmitterPlanarAngleCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c71410* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c71410::NiPSysEmitterPlanarAngleCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c71410

// @f4 0x141c71410
// NiPSysEmitterPlanarAngleCtlr::SetTargetFloatValue   nipsysemitterplanaranglectlr.cpp:53
namespace f4m_141c71420 {
// NiPSysEmitterPlanarAngleCtlr_SetTargetFloatValue: sets the float at +0x44 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c71420 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t unk40;  // 40
    float    value;  // 44
};

struct Object_141c71420 {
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
    Inner_141c71420* inner;  // 58

    void NiPSysEmitterPlanarAngleCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c71420::NiPSysEmitterPlanarAngleCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c71420

// @f4 0x141c71420
// CreateNS_NiPSysEmitterPlanarAngleCtlr::Create   nipsysemitterplanaranglectlr.cpp:73
namespace f4m_141c71430 {
void NiPSysEmitterPlanarAngleCtlr_CreateObject();

void CreateNS_NiPSysEmitterPlanarAngleCtlr_Create(void)
{
    NiPSysEmitterPlanarAngleCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c71430

// @f4 0x141c71430
// NiPSysEmitterPlanarAngleCtlr::~NiPSysEmitterPlanarAngleCtlr
namespace f4m_141c71440 {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterPlanarAngleCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c71440

// @f4 0x141c71440
// NiPSysEmitterPlanarAngleCtlr::`scalar deleting destructor'
namespace f4m_141c71450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterPlanarAngleCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c71450

// @f4 0x141c714b0
// NiPSysEmitterPlanarAngleCtlr::GetRTTI   nipsysemitterplanaranglectlr.h:24
namespace f4m_141c714c0 {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterPlanarAngleCtlr_ms_RTTI;

class NiPSysEmitterPlanarAngleCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterPlanarAngleCtlr::GetRTTI() const
{
    return &NiPSysEmitterPlanarAngleCtlr_ms_RTTI;
}
}   // namespace f4m_141c714c0

// @f4 0x141c714c0
// NiPSysEmitter::SetPlanarAngle   nipsysemitter.inl:61
namespace f4m_141c714d0 {
// movss dword ptr [rcx + 0x44], xmm1. // src: reasoned name

void NiPSysEmitter_SetPlanarAngle(void* self, float a1)
{
    *(float*)((char*)self + 0x44) = a1;
}
}   // namespace f4m_141c714d0

// @f4 0x142af3460
// `dynamic initializer for 'NiPSysEmitterPlanarAngleCtlr::ms_RTTI''   nipsysemitterplanaranglectlr.cpp:20
namespace f4m_142af3470 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterPlanarAngleCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterPlanarAngleCtlr type by name.  src: STRING "NiPSysEmitterPlanarAngleCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterPlanarAngleCtlr_ms_RTTI, "NiPSysEmitterPlanarAngleCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3470
