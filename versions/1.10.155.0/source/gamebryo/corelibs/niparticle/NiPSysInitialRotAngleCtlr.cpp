#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c73f30
// NiPSysInitialRotAngleCtlr::CreateClone   nipsysinitialrotanglectlr.cpp:61
namespace f4m_141c73f40 {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const DAT_142e2b208[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class NiCloningProcess;
class NiPSysInitialRotAngleCtlr;
extern void NiPSysModifierFloatCtlr_ctor(NiPSysInitialRotAngleCtlr* controller) throw();
extern void NiPSysModifierFloatCtlr_CopyMembers(NiPSysInitialRotAngleCtlr* source, NiPSysInitialRotAngleCtlr* clone, NiCloningProcess& cloning) throw();

// src: RTTI NiPSysInitialRotAngleCtlr
class NiPSysInitialRotAngleCtlr {
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, block, 0);
    }
    NiPSysInitialRotAngleCtlr()
    {
        NiPSysModifierFloatCtlr_ctor(this);
        vtable = DAT_142e2b208;
    }
    NiPSysInitialRotAngleCtlr* CreateClone(NiCloningProcess& cloning);

    const void* const* vtable;
    char baseData[0x58];
};

// src: RTTI NiPSysInitialRotAngleCtlr, virtual slot 26 (NiObject::CreateClone)
NiPSysInitialRotAngleCtlr* NiPSysInitialRotAngleCtlr::CreateClone(NiCloningProcess& cloning)
{
    ScopedMemoryContext context(0x3e);
    NiPSysInitialRotAngleCtlr* clone = new NiPSysInitialRotAngleCtlr;
    NiPSysModifierFloatCtlr_CopyMembers(this, clone, cloning);
    return clone;
}
}   // namespace f4m_141c73f40

// @f4 0x141c74010
// NiPSysInitialRotAngleCtlr::LoadBinary   nipsysinitialrotanglectlr.cpp:76
namespace f4m_141c74020 {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysInitialRotAngleCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace f4m_141c74020

// @f4 0x141c74020
// NiPSysInitialRotAngleCtlr::LinkObject   nipsysinitialrotanglectlr.cpp:81
namespace f4m_141c74030 {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysInitialRotAngleCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace f4m_141c74030

// @f4 0x141c74030
// NiPSysInitialRotAngleCtlr::RegisterStreamables   nipsysinitialrotanglectlr.cpp:86
namespace f4m_141c74040 {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysInitialRotAngleCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c74040

// @f4 0x141c74040
// NiPSysInitialRotAngleCtlr::SaveBinary   nipsysinitialrotanglectlr.cpp:91
namespace f4m_141c74050 {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysInitialRotAngleCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c74050

// @f4 0x141c74050
// NiPSysInitialRotAngleCtlr::IsEqual   nipsysinitialrotanglectlr.cpp:96
namespace f4m_141c74060 {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysInitialRotAngleCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c74060

// @f4 0x141c74110
// NiPSysInitialRotAngleCtlr::NiPSysInitialRotAngleCtlr   nipsysinitialrotanglectlr.cpp:25
namespace f4m_141c74120 {
struct DispatchObject141c74120 { const void* dispatch; };
extern const char DAT_142e2b208[];
void NiPSysModifierFloatCtlr_ctor_2(DispatchObject141c74120* self);

DispatchObject141c74120* NiPSysInitialRotAngleCtlr_ctor(DispatchObject141c74120* self)
{
    NiPSysModifierFloatCtlr_ctor_2(self);
    self->dispatch = DAT_142e2b208;
    return self;
}
}   // namespace f4m_141c74120

// @f4 0x141c74140
// NiPSysInitialRotAngleCtlr::NiPSysInitialRotAngleCtlr   nipsysinitialrotanglectlr.cpp:29
namespace f4m_141c74150 {
struct DispatchObject141c74150 { const void* dispatch; };
extern const char DAT_142e2b208[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject141c74150* self);

DispatchObject141c74150* NiPSysInitialRotAngleCtlr_ctor_2(DispatchObject141c74150* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = DAT_142e2b208;
    return self;
}
}   // namespace f4m_141c74150

// @f4 0x141c74170
// NiPSysInitialRotAngleCtlr::InterpTargetIsCorrectType   nipsysinitialrotanglectlr.cpp:34
namespace f4m_141c74180 {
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

bool NiPSysInitialRotAngleCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141c74180

// @f4 0x141c74210
// NiPSysInitialRotAngleCtlr::GetTargetFloatValue   nipsysinitialrotanglectlr.cpp:48
namespace f4m_141c74220 {
struct Inner_141c74220
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

struct Object_141c74220
{
    void NiPSysInitialRotAngleCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c74220* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c74220::NiPSysInitialRotAngleCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c74220

// @f4 0x141c74220
// NiPSysInitialRotAngleCtlr::SetTargetFloatValue   nipsysinitialrotanglectlr.cpp:53
namespace f4m_141c74230 {
// NiPSysInitialRotAngleCtlr_SetTargetFloatValue: sets the float at +0x38 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner_141c74230 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    float    value;  // 38
};

struct Object_141c74230 {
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
    Inner_141c74230* inner;  // 58

    void NiPSysInitialRotAngleCtlr_SetTargetFloatValue(float a_value);
};

void Object_141c74230::NiPSysInitialRotAngleCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace f4m_141c74230

// @f4 0x141c74230
// CreateNS_NiPSysInitialRotAngleCtlr::Create   nipsysinitialrotanglectlr.cpp:73
namespace f4m_141c74240 {
void NiPSysInitialRotAngleCtlr_CreateObject();

void CreateNS_NiPSysInitialRotAngleCtlr_Create(void)
{
    NiPSysInitialRotAngleCtlr_CreateObject();
    return;
}
}   // namespace f4m_141c74240

// @f4 0x141c74240
// NiPSysInitialRotAngleCtlr::~NiPSysInitialRotAngleCtlr
namespace f4m_141c74250 {
void NiPSysModifierCtlr_dtor();

void NiPSysInitialRotAngleCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace f4m_141c74250

// @f4 0x141c74250
// NiPSysInitialRotAngleCtlr::`scalar deleting destructor'
namespace f4m_141c74260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysInitialRotAngleCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c74260

// @f4 0x141c742c0
// NiPSysInitialRotAngleCtlr::GetRTTI   nipsysinitialrotanglectlr.h:24
namespace f4m_141c742d0 {
struct NiRTTI;
extern const NiRTTI NiPSysInitialRotAngleCtlr_ms_RTTI;

class NiPSysInitialRotAngleCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotAngleCtlr::GetRTTI() const
{
    return &NiPSysInitialRotAngleCtlr_ms_RTTI;
}
}   // namespace f4m_141c742d0

// @f4 0x141c742d0
// NiPSysRotationModifier::SetInitialRotAngle   nipsysrotationmodifier.inl:53
namespace f4m_141c742e0 {
struct Self141c742e0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
void NiPSysRotationModifier_SetInitialRotAngle(Self141c742e0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c742e0

// @f4 0x142af3850
// `dynamic initializer for 'NiPSysInitialRotAngleCtlr::ms_RTTI''   nipsysinitialrotanglectlr.cpp:20
namespace f4m_142af3860 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotAngleCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotAngleCtlr type by name.  src: STRING "NiPSysInitialRotAngleCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotAngleCtlr_ms_RTTI, "NiPSysInitialRotAngleCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace f4m_142af3860
