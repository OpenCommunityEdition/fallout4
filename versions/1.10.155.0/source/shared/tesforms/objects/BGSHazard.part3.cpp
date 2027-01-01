#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1402ee490
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1402ee4a0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1402ee4a0

// @f4 0x1402ee4f0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1402ee500 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1402ee500

// @f4 0x1402ee9e0
// BGSHazard::~BGSHazard   bgshazard.cpp:115
namespace f4m_1402ee9f0 {
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    const char* pString;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
    virtual void InitializeDataComponent();
};

class TESForm
{
public:
    virtual ~TESForm() throw();
    char pad[0x60];
};

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject() throw();
};

class TESFullName : public BaseFormComponent
{
public:

    BSFixedStringCS fullName;
};

class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel() throw();
    char pad[0x30 - 8];
};

class BGSPreloadable : public BaseFormComponent
{
public:
    virtual ~BGSPreloadable() throw() {}
};

class TESImageSpaceModifiableForm : public BaseFormComponent
{
public:
    virtual ~TESImageSpaceModifiableForm() throw() {}
};

class BGSHazard : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable, public TESImageSpaceModifiableForm
{
public:
    virtual ~BGSHazard() throw();
    char data[0xc0 - 0xb8 + 0x48];
};

// src: PC_PDB_2019 0x1402ee9f0
BGSHazard::~BGSHazard() throw()
{
}
}   // namespace f4m_1402ee9f0

// @f4 0x1402eea50
// BGSHazard::GetData   bgshazard.cpp:121
namespace f4m_1402eea60 {
struct Obj { char m_pad[1]; };
Obj* BGSHazard_GetData(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_1402eea60

// @f4 0x1402eea60
// BGSHazard::InitializeData   bgshazard.cpp:127
namespace f4m_1402eea70 {
// Sets a hazard form's data to its defaults: everything zero except the target interval.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; BGSHazardData after CommonLibF4 TESBoundObjects.h.
class MagicItem;
class TESObjectLIGH;
class BGSImpactDataSet;
class BGSSoundDescriptorForm;

extern float DAT_1436e1ad0;              // the default target interval

struct BGSHazardData
{
    uint32_t limit;
    float radius;
    float lifetime;
    float imageSpaceRadius;
    float targetInterval;
    uint32_t flags;
    MagicItem* spell;
    TESObjectLIGH* light;
    BGSImpactDataSet* impactDataSet;
    BGSSoundDescriptorForm* sound;
    float fullEffectRadius;
    float taperWeight;
    float taperCurve;
};

// src: RTTI (BGSHazard)
class BGSHazard
{
public:
    void BGSHazard_InitializeData();

    unsigned char unknown000[0xC0];
    BGSHazardData data;
};

void BGSHazard::BGSHazard_InitializeData()
{
    data.limit = 0;
    data.radius = 0.0f;
    data.lifetime = 0.0f;
    data.imageSpaceRadius = 0.0f;
    data.targetInterval = DAT_1436e1ad0;
    data.taperWeight = 0.0f;
    data.taperCurve = 0.0f;
    data.fullEffectRadius = 0.0f;
    data.flags = 0;
    data.spell = 0;
    data.light = 0;
    data.sound = 0;
    data.impactDataSet = 0;
}
}   // namespace f4m_1402eea70

// @f4 0x1402eeec0
// BGSHazard::GetDecalTextureSet   bgshazard.cpp:256
namespace f4m_1402eeed0 {
uint64_t BGSImpactDataSet_GetImpactData(uint64_t);

uint64_t BGSHazard_GetDecalTextureSet(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BGSImpactDataSet_GetImpactData(value1);
        if (!(callResult1 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x68);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1402eeed0

// @f4 0x1402eef10
// BGSHazard::TestHavokLayer   bgshazard.cpp:233
namespace f4m_1402eef20 {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void BGSDebris_TestHavokLayer(void* self);

extern "C" void BGSHazard_TestHavokLayer(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (BSFixedString_QLength(p + 0x80)) {
        void** obj = reinterpret_cast<void**>(p + 0x78);
        void** vtable = reinterpret_cast<void**>(*obj);
        typedef void* (__fastcall *VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(vtable[7])(obj);
        BGSDebris_TestHavokLayer(result);
    }
}
}   // namespace f4m_1402eef20

// @f4 0x1402ef620
// BGSHazard::`scalar deleting destructor'
namespace f4m_1402ef630 {
// BGSHazard_scalar_deleting_destructor: BGSHazard, virtual function slot 0 (the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class BGSHazard
{
public:
    virtual BGSHazard* BGSHazard_scalar_deleting_destructor(unsigned int a_flags);

    void BGSHazard_dtor();
};

BGSHazard* BGSHazard::BGSHazard_scalar_deleting_destructor(unsigned int a_flags)
{
    BGSHazard_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1402ef630
