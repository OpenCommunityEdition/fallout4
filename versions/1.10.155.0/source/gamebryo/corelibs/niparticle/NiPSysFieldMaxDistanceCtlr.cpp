#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c72390
// NiPSysFieldMaxDistanceCtlr::CreateClone   nipsysfieldmaxdistancectlr.cpp:61
namespace f4m_141c723a0 {
// NiPSysFieldMaxDistanceCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2aa68;  // NiPSysFieldMaxDistanceCtlr vtable

struct NiCloningProcess;

struct ContextSave_FUN_141c723a0
{
	explicit ContextSave_FUN_141c723a0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysFieldMaxDistanceCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysFieldMaxDistanceCtlr_CreateClone(NiPSysFieldMaxDistanceCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c723a0 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysFieldMaxDistanceCtlr), 0, false);
	NiPSysFieldMaxDistanceCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysFieldMaxDistanceCtlr*)memory;
		clone->vtbl = &DAT_142e2aa68;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c723a0

// @f4 0x141c72470
// NiPSysFieldMaxDistanceCtlr::LoadBinary   nipsysfieldmaxdistancectlr.cpp:76
namespace f4m_141c72480 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysFieldMaxDistanceCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c72480

// @f4 0x141c72480
// NiPSysFieldMaxDistanceCtlr::LinkObject   nipsysfieldmaxdistancectlr.cpp:81
namespace f4m_141c72490 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysFieldMaxDistanceCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c72490

// @f4 0x141c72490
// NiPSysFieldMaxDistanceCtlr::RegisterStreamables   nipsysfieldmaxdistancectlr.cpp:86
namespace f4m_141c724a0 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysFieldMaxDistanceCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c724a0

// @f4 0x141c724a0
// NiPSysFieldMaxDistanceCtlr::SaveBinary   nipsysfieldmaxdistancectlr.cpp:91
namespace f4m_141c724b0 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysFieldMaxDistanceCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c724b0

// @f4 0x141c724b0
// NiPSysFieldMaxDistanceCtlr::IsEqual   nipsysfieldmaxdistancectlr.cpp:96
namespace f4m_141c724c0 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysFieldMaxDistanceCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c724c0

// @f4 0x141c72570
// NiPSysFieldMaxDistanceCtlr::NiPSysFieldMaxDistanceCtlr   nipsysfieldmaxdistancectlr.cpp:25
namespace f4m_141c72580 {
struct DispatchObject141c72580 { const void* dispatch; };
extern const char DAT_142e2aa68[];
void NiPSysModifierFloatCtlr_ctor_2(DispatchObject141c72580* self);

DispatchObject141c72580* NiPSysFieldMaxDistanceCtlr_ctor(DispatchObject141c72580* self)
{
    NiPSysModifierFloatCtlr_ctor_2(self);
    self->dispatch = DAT_142e2aa68;
    return self;
}
}   // namespace f4m_141c72580

// @f4 0x141c725a0
// NiPSysFieldMaxDistanceCtlr::NiPSysFieldMaxDistanceCtlr   nipsysfieldmaxdistancectlr.cpp:29
namespace f4m_141c725b0 {
struct DispatchObject141c725b0 { const void* dispatch; };
extern const char DAT_142e2aa68[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c725b0* self);

DispatchObject141c725b0* NiPSysFieldMaxDistanceCtlr_ctor_2(DispatchObject141c725b0* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e2aa68;
    return self;
}
}   // namespace f4m_141c725b0

// @f4 0x141c725d0
// NiPSysFieldMaxDistanceCtlr::InterpTargetIsCorrectType   nipsysfieldmaxdistancectlr.cpp:34
namespace f4m_141c725e0 {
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

bool NiPSysFieldMaxDistanceCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c725e0

// @f4 0x141c72670
// NiPSysFieldMaxDistanceCtlr::GetTargetFloatValue   nipsysfieldmaxdistancectlr.cpp:48
namespace f4m_141c72680 {
struct Inner_141c72680
{
    uint8_t unk00[0x44];
    uint32_t value; // 0x44
};

struct Object_141c72680
{
    void NiPSysFieldMaxDistanceCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c72680* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c72680::NiPSysFieldMaxDistanceCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c72680

// @f4 0x141c72680
// NiPSysFieldMaxDistanceCtlr::SetTargetFloatValue   nipsysfieldmaxdistancectlr.cpp:53
namespace f4m_141c72690 {
// Sets the controlled field's maximum distance, and its square.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Active).
class NiPSysModifier : public NiObject
{
public:
    unsigned char unknown010[0x18];
    bool active;   // 028
};

// src: RTTI (NiPSysFieldModifier); the field as the NIF format names it (src: nif.xml (NifTools), Max Distance), with
// its square after it (our own words).
class NiPSysFieldModifier : public NiPSysModifier
{
public:
    unsigned char unknown030[0x14];
    float maxDistance;          // 044
    float maxDistanceSquared;   // 048
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysFieldMaxDistanceCtlr; base NiPSysModifierFloatCtlr)
class NiPSysFieldMaxDistanceCtlr : public NiPSysModifierCtlr
{
public:
    void NiPSysFieldMaxDistanceCtlr_SetTargetFloatValue(float value);
};

void NiPSysFieldMaxDistanceCtlr::NiPSysFieldMaxDistanceCtlr_SetTargetFloatValue(float value)
{
    NiPSysFieldModifier* field = static_cast<NiPSysFieldModifier*>(modifier);
    field->maxDistance = value;
    field->maxDistanceSquared = value * value;
}
}   // namespace f4m_141c72690

// @f4 0x141c726a0
// CreateNS_NiPSysFieldMaxDistanceCtlr::Create   nipsysfieldmaxdistancectlr.cpp:73
namespace f4m_141c726b0 {
void NiPSysFieldMaxDistanceCtlr_CreateObject();

void CreateNS_NiPSysFieldMaxDistanceCtlr_Create(void)
{
    NiPSysFieldMaxDistanceCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c726b0

// @f4 0x141c726b0
// NiPSysFieldMaxDistanceCtlr::~NiPSysFieldMaxDistanceCtlr
namespace f4m_141c726c0 {
void NiPSysModifierCtlr_dtor();

void NiPSysFieldMaxDistanceCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c726c0

// @f4 0x141c726c0
// NiPSysFieldMaxDistanceCtlr::`scalar deleting destructor'
namespace f4m_141c726d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysFieldMaxDistanceCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c726d0

// @f4 0x141c72730
// NiPSysFieldMaxDistanceCtlr::GetRTTI   nipsysfieldmaxdistancectlr.h:24
namespace f4m_141c72740 {
struct NiRTTI;
extern const NiRTTI NiPSysFieldMaxDistanceCtlr_ms_RTTI;

class NiPSysFieldMaxDistanceCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldMaxDistanceCtlr::GetRTTI() const
{
    return &NiPSysFieldMaxDistanceCtlr_ms_RTTI;
}
}   // namespace f4m_141c72740

// @f4 0x141c72740
// NiPSysFieldModifier::SetMaxDistance   nipsysfieldmodifier.inl:61
namespace f4m_141c72750 {
// Stand-in for the object whose tracked value and its square are cached.
// src: reasoned from the accessed field offsets (0x44 / 0x48).
struct ValueCache {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;   // +0x40
    float value;      // +0x44: last assigned value
    float squared;    // +0x48: square of the last value
};

// Stores the value and caches its square.  src: NiPSysFieldModifier_SetMaxDistance (address).
void NiPSysFieldModifier_SetMaxDistance(ValueCache* self, float value)
{
    self->value = value;
    self->squared = value * value;
}
}   // namespace f4m_141c72750

// @f4 0x142af3690
// `dynamic initializer for 'NiPSysFieldMaxDistanceCtlr::ms_RTTI''   nipsysfieldmaxdistancectlr.cpp:20
namespace f4m_142af36a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldMaxDistanceCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldMaxDistanceCtlr type by name.  src: STRING "NiPSysFieldMaxDistanceCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldMaxDistanceCtlr_ms_RTTI, "NiPSysFieldMaxDistanceCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af36a0
