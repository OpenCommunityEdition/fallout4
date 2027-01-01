#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c80800
// NiPSysModifierBoolCtlr::CopyMembers   nipsysmodifierboolctlr.cpp:109
namespace f4m_141c80810 {
void NiPSysModifierCtlr_CopyMembers();

void NiPSysModifierBoolCtlr_CopyMembers(void)
{
    NiPSysModifierCtlr_CopyMembers();
    return;
}
}   // namespace f4m_141c80810

// @f4 0x141c80810
// NiPSysModifierBoolCtlr::LoadBinary   nipsysmodifierboolctlr.cpp:118
namespace f4m_141c80820 {
struct Stream
{
    uint8_t streamState[0x200];
    uint32_t version;
};

void NiPSysModifierCtlr_LoadBinary(void* record, Stream* stream);
void NiStream_ReadLinkID(Stream* stream);

void NiPSysModifierBoolCtlr_LoadBinary(void* record, Stream* stream)
{
    NiPSysModifierCtlr_LoadBinary(record, stream);
    if (stream->version < 0x0a010068)
        return NiStream_ReadLinkID(stream);
}
}   // namespace f4m_141c80820

// @f4 0x141c80850
// NiPSysModifierBoolCtlr::LinkObject   nipsysmodifierboolctlr.cpp:128
namespace f4m_141c80860 {
// Reference: saved FNV nipsysmodifieractivectlr.cpp; sibling worker-1 task-0865 retained separately read-only as sibling-0865-reference.cpp. Target allocation/constructor independently checked.
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Ref{virtual void v0();virtual void DeleteThis();long count;Ref* NiBoolTimelineInterpolator_ctor(void*);};struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;unsigned version;void* NiStream_GetObjectFromLinkID();};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Ref* reference;void NiPSysModifierCtlr_LinkObject(Stream*);void NiPSysModifierBoolCtlr_LinkObject(Stream*);};void Object::NiPSysModifierBoolCtlr_LinkObject(Stream* stream){NiPSysModifierCtlr_LinkObject(stream);if(stream->version>=0xa010068)return;void* source=stream->NiStream_GetObjectFromLinkID();if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Ref* result=(Ref*)DAT_1438cc980.MemoryManager_Allocate(0x38,0,false);if(result)result=result->NiBoolTimelineInterpolator_ctor(source);Ref* old=reference;if(old!=result){if(result)_InterlockedIncrement(&result->count);reference=result;if(old && !_InterlockedDecrement(&old->count))old->DeleteThis();}}
}   // namespace f4m_141c80860

// @f4 0x141c80900
// NiPSysModifierBoolCtlr::RegisterStreamables   nipsysmodifierboolctlr.cpp:139
namespace f4m_141c80910 {
void NiPSysModifierCtlr_RegisterStreamables();

void NiPSysModifierBoolCtlr_RegisterStreamables(void)
{
    NiPSysModifierCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c80910

// @f4 0x141c80910
// NiPSysModifierBoolCtlr::SaveBinary   nipsysmodifierboolctlr.cpp:144
namespace f4m_141c80920 {
void NiPSysModifierCtlr_SaveBinary();

void NiPSysModifierBoolCtlr_SaveBinary(void)
{
    NiPSysModifierCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c80920

// @f4 0x141c80920
// NiPSysModifierBoolCtlr::IsEqual   nipsysmodifierboolctlr.cpp:149
namespace f4m_141c80930 {
void NiPSysModifierCtlr_IsEqual();

void NiPSysModifierBoolCtlr_IsEqual(void)
{
    NiPSysModifierCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c80930

// @f4 0x141c80930
// NiPSysModifierBoolCtlr::Update   nipsysmodifierboolctlr.cpp:73
namespace f4m_141c80940 {
// src: RTTI (NiPSysModifierActiveCtlr, virtual function slot 42)
extern float NiInterpController_INVALID_TIME;

struct NiPSysModifierActiveCtlr {
    void* vtable;          // 0x00
    uint32_t unk08;        // 0x08
    uint32_t unk0C;        // 0x0c
    uint16_t flags;        // 0x10
    uint8_t pad12[0x1e];   // 0x12..0x2f
    float value30;         // 0x30
    void* ptr38;           // 0x38
    uint8_t pad40[0x8];    // 0x40..0x47
    void* ptr48;           // 0x48
};

bool NiTimeController_DontDoUpdate(void* self, float value);

void NiPSysModifierBoolCtlr_Update(NiPSysModifierActiveCtlr* self, void* arg)
{
    unsigned char active = (self->flags >> 5) & 1;
    if (active) {
        self->value30 = NiInterpController_INVALID_TIME;
    } else {
        if (NiTimeController_DontDoUpdate(self, *reinterpret_cast<float*>(arg))) {
            void* obj = self->ptr48;
            if (!obj) return;
            void** vt = *reinterpret_cast<void***>(obj);
            if (!reinterpret_cast<unsigned char(*)(void*)>(vt[0x1c8 / 8])(obj)) return;
        }
    }

    void* obj = self->ptr48;
    if (!obj) return;
    void** vt = *reinterpret_cast<void***>(obj);
    unsigned char local;
    if (reinterpret_cast<unsigned char(*)(void*, float, void*, void*)>(vt[0x168 / 8])(obj, self->value30, self->ptr38, &local)) {
        void** vt2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, unsigned int)>(vt2[0x210 / 8])(self, local);
    }
}
}   // namespace f4m_141c80940

// @f4 0x141c809c0
// NiPSysModifierBoolCtlr::CreatePoseInterpolator   nipsysmodifierboolctlr.cpp:36
namespace f4m_141c809d0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* NiBoolInterpolator_ctor(void* self, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141c809d0 {
    void** vtable;
};

extern "C" void* NiPSysModifierBoolCtlr_CreatePoseInterpolator(Cls_141c809d0* self)
{
    uint8_t local;
    reinterpret_cast<void(*)(Cls_141c809d0*, uint8_t*)>(self->vtable[0x41])(self, &local);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false);
    if (mem != nullptr) {
        return NiBoolInterpolator_ctor(mem, local);
    }
    return nullptr;
}
}   // namespace f4m_141c809d0

// @f4 0x141c80a30
// NiPSysModifierBoolCtlr::SynchronizePoseInterpolator   nipsysmodifierboolctlr.cpp:47
namespace f4m_141c80a40 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t NiBoolInterpolator_ms_RTTI[];
void NiBoolInterpolator_SetPoseValue(uint64_t, uint64_t);

void NiPSysModifierBoolCtlr_SynchronizePoseInterpolator(int64_t *argument1,int64_t *argument2)

{
  bool value1;
  int64_t value2;
  int64_t *value3;
  uint8_t auStackX_8 [8];
  
  if (argument2 == (int64_t *)0x0) {
    value3 = (int64_t *)0x0;
  }
  else {
    for (value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2)); value2 != 0;
        value2 = *(int64_t *)(value2 + 8)) {
      if (value2 == reinterpret_cast<uintptr_t>(NiBoolInterpolator_ms_RTTI)) {
        value1 = true;
        goto finish;
      }
    }
    value1 = false;
finish:
    value3 = (int64_t *)0x0;
    if (value1) {
      value3 = argument2;
    }
  }
  (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x208)))((uint64_t)(argument1), (uint64_t)(auStackX_8));
  NiBoolInterpolator_SetPoseValue((uint64_t)(value3),(uint64_t)(auStackX_8[0]));
  return;
}
}   // namespace f4m_141c80a40

// @f4 0x141c80ac0
// NiPSysModifierBoolCtlr::CreateBlendInterpolator   nipsysmodifierboolctlr.cpp:64
namespace f4m_141c80ad0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendBoolInterpolator_ctor(void* slot, uint8_t flag, float value, uint8_t extra);

void NiPSysModifierBoolCtlr_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendBoolInterpolator_ctor(slot, flag, value, extra);
}
}   // namespace f4m_141c80ad0

// @f4 0x141c80b30
// NiPSysModifierBoolCtlr::NiPSysModifierBoolCtlr   nipsysmodifierboolctlr.cpp:27
namespace f4m_141c80b40 {
struct FixedString
{
    const char* text;
};

struct ParticleModifierController
{
    const void* dispatch;
};

extern const void* DAT_142e2d698[];

FixedString* BSFixedString_ctor(FixedString* copy, const FixedString& name);
void BSFixedString_dtor(FixedString* name);
void NiPSysModifierCtlr_ctor(ParticleModifierController* controller, FixedString* name);

ParticleModifierController* NiPSysModifierBoolCtlr_ctor(ParticleModifierController* controller, const FixedString& modifierName)
{
    FixedString name;
    NiPSysModifierCtlr_ctor(controller, BSFixedString_ctor(&name, modifierName));
    BSFixedString_dtor(&name);
    controller->dispatch = DAT_142e2d698;
    return controller;
}
}   // namespace f4m_141c80b40

// @f4 0x141c80b80
// NiPSysModifierBoolCtlr::NiPSysModifierBoolCtlr   nipsysmodifierboolctlr.cpp:31
namespace f4m_141c80b90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2d698[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysModifierBoolCtlr_ctor_2();
};
// Base class constructor.
void NiPSysModifierCtlr_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysModifierBoolCtlr_ctor_2()
{
    NiPSysModifierCtlr_ctor_2(this);
    vftable = DAT_142e2d698;
    return this;
}
}   // namespace f4m_141c80b90

// @f4 0x141c80bb0
// NiPSysModifierBoolCtlr::InterpolatorIsCorrectType   nipsysmodifierboolctlr.cpp:96
namespace f4m_141c80bc0 {
// NiPSysModifierBoolCtlr_InterpolatorIsCorrectType: calls virtual function 46 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c80bc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();  // 170
};

struct Object_141c80bc0 {
    uint64_t unk00;  // 00

    void NiPSysModifierBoolCtlr_InterpolatorIsCorrectType(Inner_141c80bc0* a_object);
};

void Object_141c80bc0::NiPSysModifierBoolCtlr_InterpolatorIsCorrectType(Inner_141c80bc0* a_object)
{
    a_object->Unk2E();
}
}   // namespace f4m_141c80bc0

// @f4 0x141c80bc0
// NiPSysModifierBoolCtlr::`scalar deleting destructor'
namespace f4m_141c80bd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysModifierBoolCtlr_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_141c80bd0

// @f4 0x141c80c20
// NiPSysModifierBoolCtlr::GetRTTI   nipsysmodifierboolctlr.h:23
namespace f4m_141c80c30 {
struct NiRTTI;
extern const NiRTTI NiPSysModifierBoolCtlr_ms_RTTI;

class NiPSysModifierBoolCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierBoolCtlr::GetRTTI() const
{
    return &NiPSysModifierBoolCtlr_ms_RTTI;
}
}   // namespace f4m_141c80c30

// @f4 0x142af4140
// `dynamic initializer for 'NiPSysModifierBoolCtlr::ms_RTTI''   nipsysmodifierboolctlr.cpp:22
namespace f4m_142af4150 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierBoolCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierBoolCtlr type by name.  src: STRING "NiPSysModifierBoolCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierBoolCtlr_ms_RTTI, "NiPSysModifierBoolCtlr", &NiPSysModifierCtlr_ms_RTTI);
}
}   // namespace f4m_142af4150
