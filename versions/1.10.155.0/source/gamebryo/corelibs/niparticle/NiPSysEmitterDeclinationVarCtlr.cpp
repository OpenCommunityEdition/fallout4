#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c70630
// NiPSysEmitterDeclinationVarCtlr::CreateClone   nipsysemitterdeclinationvarctlr.cpp:61
namespace f4m_141c70640 {
// NiPSysEmitterDeclinationVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e29868;  // NiPSysEmitterDeclinationVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c70640
{
	explicit ContextSave_FUN_141c70640(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterDeclinationVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterDeclinationVarCtlr_CreateClone(NiPSysEmitterDeclinationVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c70640 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysEmitterDeclinationVarCtlr), 0, false);
	NiPSysEmitterDeclinationVarCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterDeclinationVarCtlr*)memory;
		clone->vtbl = &DAT_142e29868;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c70640

// @f4 0x141c70710
// NiPSysEmitterDeclinationVarCtlr::LoadBinary   nipsysemitterdeclinationvarctlr.cpp:76
namespace f4m_141c70720 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterDeclinationVarCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c70720

// @f4 0x141c70720
// NiPSysEmitterDeclinationVarCtlr::LinkObject   nipsysemitterdeclinationvarctlr.cpp:81
namespace f4m_141c70730 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterDeclinationVarCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c70730

// @f4 0x141c70730
// NiPSysEmitterDeclinationVarCtlr::RegisterStreamables   nipsysemitterdeclinationvarctlr.cpp:86
namespace f4m_141c70740 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterDeclinationVarCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c70740

// @f4 0x141c70740
// NiPSysEmitterDeclinationVarCtlr::SaveBinary   nipsysemitterdeclinationvarctlr.cpp:91
namespace f4m_141c70750 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterDeclinationVarCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c70750

// @f4 0x141c70750
// NiPSysEmitterDeclinationVarCtlr::IsEqual   nipsysemitterdeclinationvarctlr.cpp:96
namespace f4m_141c70760 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterDeclinationVarCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c70760

// @f4 0x141c70810
// NiPSysEmitterDeclinationVarCtlr::NiPSysEmitterDeclinationVarCtlr   nipsysemitterdeclinationvarctlr.cpp:25
namespace f4m_141c70820 {
struct DispatchObject141c70820 { const void* dispatch; };
extern const char DAT_142e29868[];
void NiPSysModifierFloatCtlr_ctor_2(DispatchObject141c70820* self);

DispatchObject141c70820* NiPSysEmitterDeclinationVarCtlr_ctor(DispatchObject141c70820* self)
{
    NiPSysModifierFloatCtlr_ctor_2(self);
    self->dispatch = DAT_142e29868;
    return self;
}
}   // namespace f4m_141c70820

// @f4 0x141c70840
// NiPSysEmitterDeclinationVarCtlr::NiPSysEmitterDeclinationVarCtlr   nipsysemitterdeclinationvarctlr.cpp:29
namespace f4m_141c70850 {
struct DispatchObject141c70850 { const void* dispatch; };
extern const char DAT_142e29868[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c70850* self);

DispatchObject141c70850* NiPSysEmitterDeclinationVarCtlr_ctor_2(DispatchObject141c70850* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e29868;
    return self;
}
}   // namespace f4m_141c70850

// @f4 0x141c70870
// NiPSysEmitterDeclinationVarCtlr::InterpTargetIsCorrectType   nipsysemitterdeclinationvarctlr.cpp:34
namespace f4m_141c70880 {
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

bool NiPSysEmitterDeclinationVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c70880

// @f4 0x141c70910
// NiPSysEmitterDeclinationVarCtlr::GetTargetFloatValue   nipsysemitterdeclinationvarctlr.cpp:48
namespace f4m_141c70920 {
struct Inner_141c70920
{
    uint8_t unk00[0x40];
    uint32_t value; // 0x40
};

struct Object_141c70920
{
    void NiPSysEmitterDeclinationVarCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c70920* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c70920::NiPSysEmitterDeclinationVarCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c70920

// @f4 0x141c70920
// NiPSysEmitterDeclinationVarCtlr::SetTargetFloatValue   nipsysemitterdeclinationvarctlr.cpp:53
namespace f4m_141c70930 {
// NiPSysEmitterDeclinationVarCtlr_SetTargetFloatValue: sets the float at +0x40 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c70930 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    float    value;  // 40
};

struct Object_141c70930 {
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
    Inner_141c70930* inner;  // 58

    void NiPSysEmitterDeclinationVarCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c70930::NiPSysEmitterDeclinationVarCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c70930

// @f4 0x141c70930
// CreateNS_NiPSysEmitterDeclinationVarCtlr::Create   nipsysemitterdeclinationvarctlr.cpp:73
namespace f4m_141c70940 {
void NiPSysEmitterDeclinationVarCtlr_CreateObject();

void CreateNS_NiPSysEmitterDeclinationVarCtlr_Create(void)
{
    NiPSysEmitterDeclinationVarCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c70940

// @f4 0x141c70940
// NiPSysEmitterDeclinationVarCtlr::~NiPSysEmitterDeclinationVarCtlr
namespace f4m_141c70950 {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterDeclinationVarCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c70950

// @f4 0x141c70950
// NiPSysEmitterDeclinationVarCtlr::`scalar deleting destructor'
namespace f4m_141c70960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterDeclinationVarCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c70960

// @f4 0x141c709b0
// NiPSysEmitterDeclinationVarCtlr::GetRTTI   nipsysemitterdeclinationvarctlr.h:24
namespace f4m_141c709c0 {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterDeclinationVarCtlr_ms_RTTI;

class NiPSysEmitterDeclinationVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterDeclinationVarCtlr::GetRTTI() const
{
    return &NiPSysEmitterDeclinationVarCtlr_ms_RTTI;
}
}   // namespace f4m_141c709c0

// @f4 0x141c709c0
// NiPSysEmitter::SetDeclinationVar   nipsysemitter.inl:51
namespace f4m_141c709d0 {
struct Self141c709d0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - float accessor at offset 0x40
void NiPSysEmitter_SetDeclinationVar(Self141c709d0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c709d0

// @f4 0x142af3310
// `dynamic initializer for 'NiPSysEmitterDeclinationVarCtlr::ms_RTTI''   nipsysemitterdeclinationvarctlr.cpp:20
namespace f4m_142af3320 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterDeclinationVarCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterDeclinationVarCtlr type by name.  src: STRING "NiPSysEmitterDeclinationVarCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterDeclinationVarCtlr_ms_RTTI, "NiPSysEmitterDeclinationVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3320
