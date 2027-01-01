#include "f4_common.h"


// @f4 0x141c742e0
// NiPSysInitialRotAngleVarCtlr::CreateClone   nipsysinitialrotanglevarctlr.cpp:62
namespace f4m_141c742f0 {
// NiPSysInitialRotAngleVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2b448;  // NiPSysInitialRotAngleVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c742f0
{
	explicit ContextSave_FUN_141c742f0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysInitialRotAngleVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysInitialRotAngleVarCtlr_CreateClone(NiPSysInitialRotAngleVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c742f0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysInitialRotAngleVarCtlr), 0, false);
	NiPSysInitialRotAngleVarCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysInitialRotAngleVarCtlr*)memory;
		clone->vtbl = &DAT_142e2b448;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c742f0

// @f4 0x141c743c0
// NiPSysInitialRotAngleVarCtlr::LoadBinary   nipsysinitialrotanglevarctlr.cpp:77
namespace f4m_141c743d0 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysInitialRotAngleVarCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c743d0

// @f4 0x141c743d0
// NiPSysInitialRotAngleVarCtlr::LinkObject   nipsysinitialrotanglevarctlr.cpp:82
namespace f4m_141c743e0 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysInitialRotAngleVarCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c743e0

// @f4 0x141c743e0
// NiPSysInitialRotAngleVarCtlr::RegisterStreamables   nipsysinitialrotanglevarctlr.cpp:87
namespace f4m_141c743f0 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysInitialRotAngleVarCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c743f0

// @f4 0x141c743f0
// NiPSysInitialRotAngleVarCtlr::SaveBinary   nipsysinitialrotanglevarctlr.cpp:92
namespace f4m_141c74400 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysInitialRotAngleVarCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c74400

// @f4 0x141c74400
// NiPSysInitialRotAngleVarCtlr::IsEqual   nipsysinitialrotanglevarctlr.cpp:97
namespace f4m_141c74410 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysInitialRotAngleVarCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c74410

// @f4 0x141c744c0
// NiPSysInitialRotAngleVarCtlr::NiPSysInitialRotAngleVarCtlr   nipsysinitialrotanglevarctlr.cpp:25
namespace f4m_141c744d0 {
struct DispatchObject141c744d0 { const void* dispatch; };
extern const char DAT_142e2b448[];
void NiPSysModifierFloatCtlr_ctor_2(DispatchObject141c744d0* self);

DispatchObject141c744d0* NiPSysInitialRotAngleVarCtlr_ctor(DispatchObject141c744d0* self)
{
    NiPSysModifierFloatCtlr_ctor_2(self);
    self->dispatch = DAT_142e2b448;
    return self;
}
}   // namespace f4m_141c744d0

// @f4 0x141c744f0
// NiPSysInitialRotAngleVarCtlr::NiPSysInitialRotAngleVarCtlr   nipsysinitialrotanglevarctlr.cpp:29
namespace f4m_141c74500 {
struct DispatchObject141c74500 { const void* dispatch; };
extern const char DAT_142e2b448[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c74500* self);

DispatchObject141c74500* NiPSysInitialRotAngleVarCtlr_ctor_2(DispatchObject141c74500* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e2b448;
    return self;
}
}   // namespace f4m_141c74500

// @f4 0x141c74520
// NiPSysInitialRotAngleVarCtlr::InterpTargetIsCorrectType   nipsysinitialrotanglevarctlr.cpp:34
namespace f4m_141c74530 {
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

bool NiPSysInitialRotAngleVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c74530

// @f4 0x141c745c0
// NiPSysInitialRotAngleVarCtlr::GetTargetFloatValue   nipsysinitialrotanglevarctlr.cpp:48
namespace f4m_141c745d0 {
struct Inner_141c745d0
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct Object_141c745d0
{
    void NiPSysInitialRotAngleVarCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c745d0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c745d0::NiPSysInitialRotAngleVarCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c745d0

// @f4 0x141c745d0
// NiPSysInitialRotAngleVarCtlr::SetTargetFloatValue   nipsysinitialrotanglevarctlr.cpp:54
namespace f4m_141c745e0 {
// NiPSysInitialRotAngleVarCtlr_SetTargetFloatValue: sets the float at +0x3C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c745e0 {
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

struct Object_141c745e0 {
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
    Inner_141c745e0* inner;  // 58

    void NiPSysInitialRotAngleVarCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c745e0::NiPSysInitialRotAngleVarCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c745e0

// @f4 0x141c745e0
// CreateNS_NiPSysInitialRotAngleVarCtlr::Create   nipsysinitialrotanglevarctlr.cpp:74
namespace f4m_141c745f0 {
void NiPSysInitialRotAngleVarCtlr_CreateObject();

void CreateNS_NiPSysInitialRotAngleVarCtlr_Create(void)
{
    NiPSysInitialRotAngleVarCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c745f0

// @f4 0x141c745f0
// NiPSysInitialRotAngleVarCtlr::~NiPSysInitialRotAngleVarCtlr
namespace f4m_141c74600 {
void NiPSysModifierCtlr_dtor();

void NiPSysInitialRotAngleVarCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c74600

// @f4 0x141c74600
// NiPSysInitialRotAngleVarCtlr::`scalar deleting destructor'
namespace f4m_141c74610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysInitialRotAngleVarCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c74610

// @f4 0x141c74670
// NiPSysInitialRotAngleVarCtlr::GetRTTI   nipsysinitialrotanglevarctlr.h:24
namespace f4m_141c74680 {
struct NiRTTI;
extern const NiRTTI NiPSysInitialRotAngleVarCtlr_ms_RTTI;

class NiPSysInitialRotAngleVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotAngleVarCtlr::GetRTTI() const
{
    return &NiPSysInitialRotAngleVarCtlr_ms_RTTI;
}
}   // namespace f4m_141c74680

// @f4 0x141c74680
// NiPSysRotationModifier::SetInitialRotAngleVar   nipsysrotationmodifier.inl:64
namespace f4m_141c74690 {
// movss dword ptr [rcx + 0x3c], xmm1. // src: reasoned name

void NiPSysRotationModifier_SetInitialRotAngleVar(void* self, float a1)
{
    *(float*)((char*)self + 0x3c) = a1;
}
}   // namespace f4m_141c74690

// @f4 0x142af38c0
// `dynamic initializer for 'NiPSysInitialRotAngleVarCtlr::ms_RTTI''   nipsysinitialrotanglevarctlr.cpp:20
namespace f4m_142af38d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotAngleVarCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotAngleVarCtlr type by name.  src: STRING "NiPSysInitialRotAngleVarCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotAngleVarCtlr_ms_RTTI, "NiPSysInitialRotAngleVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af38d0
