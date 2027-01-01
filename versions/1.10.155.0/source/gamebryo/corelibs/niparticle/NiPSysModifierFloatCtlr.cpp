#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141c7feb0
// NiPSysModifierFloatCtlr::CopyMembers   nipsysmodifierfloatctlr.cpp:110
namespace f4m_141c7fec0 {
void NiPSysModifierCtlr_CopyMembers();

void NiPSysModifierFloatCtlr_CopyMembers(void)
{
    NiPSysModifierCtlr_CopyMembers();
    return;
}
}   // namespace f4m_141c7fec0

// @f4 0x141c7fec0
// NiPSysModifierFloatCtlr::LoadBinary   nipsysmodifierfloatctlr.cpp:119
namespace f4m_141c7fed0 {
// NiPSysModifierFloatCtlr::LoadBinary (vtable slot 27): loads the base modifier-controller
// data; files older than 10.1.0.104 also carry an interpolator link id.

struct NiPSysModifierFloatCtlr;

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
};

void NiPSysModifierCtlr_LoadBinary(NiPSysModifierFloatCtlr* self, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

void NiPSysModifierFloatCtlr_LoadBinary(NiPSysModifierFloatCtlr* self, NiStream* stream)
{
	NiPSysModifierCtlr_LoadBinary(self, stream);
	if (stream->fileVersion < 0x0A010068)
		NiStream_ReadLinkID(stream);
}
}   // namespace f4m_141c7fed0

// @f4 0x141c7ff00
// NiPSysModifierFloatCtlr::LinkObject   nipsysmodifierfloatctlr.cpp:129
namespace f4m_141c7ff10 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Ref{virtual void v0();virtual void DeleteThis();long count;Ref* NiFloatInterpolator_ctor(void*);};struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;unsigned version;void* NiStream_GetObjectFromLinkID();};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Ref* reference;void NiPSysModifierCtlr_LinkObject(Stream*);void NiPSysModifierFloatCtlr_LinkObject(Stream*);};void Object::NiPSysModifierFloatCtlr_LinkObject(Stream* stream){NiPSysModifierCtlr_LinkObject(stream);if(stream->version>=0xa010068)return;void* source=stream->NiStream_GetObjectFromLinkID();if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);Ref* result=(Ref*)DAT_1438cc980.MemoryManager_Allocate(0x30,0,false);if(result)result=result->NiFloatInterpolator_ctor(source);Ref* old=reference;if(old!=result){if(result)_InterlockedIncrement(&result->count);reference=result;if(old && !_InterlockedDecrement(&old->count))old->DeleteThis();}}
}   // namespace f4m_141c7ff10

// @f4 0x141c7ffb0
// NiPSysModifierFloatCtlr::RegisterStreamables   nipsysmodifierfloatctlr.cpp:141
namespace f4m_141c7ffc0 {
void NiPSysModifierCtlr_RegisterStreamables();

void NiPSysModifierFloatCtlr_RegisterStreamables(void)
{
    NiPSysModifierCtlr_RegisterStreamables();
    return;
}
}   // namespace f4m_141c7ffc0

// @f4 0x141c7ffc0
// NiPSysModifierFloatCtlr::SaveBinary   nipsysmodifierfloatctlr.cpp:146
namespace f4m_141c7ffd0 {
void NiPSysModifierCtlr_SaveBinary();

void NiPSysModifierFloatCtlr_SaveBinary(void)
{
    NiPSysModifierCtlr_SaveBinary();
    return;
}
}   // namespace f4m_141c7ffd0

// @f4 0x141c7ffd0
// NiPSysModifierFloatCtlr::IsEqual   nipsysmodifierfloatctlr.cpp:151
namespace f4m_141c7ffe0 {
void NiPSysModifierCtlr_IsEqual();

void NiPSysModifierFloatCtlr_IsEqual(void)
{
    NiPSysModifierCtlr_IsEqual();
    return;
}
}   // namespace f4m_141c7ffe0

// @f4 0x141c7ffe0
// NiPSysModifierFloatCtlr::Update   nipsysmodifierfloatctlr.cpp:74
namespace f4m_141c7fff0 {
// src: PC_PDB_2019 0x141c7fff0
// Gamebryo/CoreLibs/NiParticle/NiPSysModifierFloatCtlr.cpp: samples the float interpolator at the scaled time and
// hands the value to the modifier.

// NiTimeController::INVALID_TIME (-FLT_MAX).
extern const float NiInterpController_INVALID_TIME;

class NiObjectNET;

// src: PC_PDB_2019 (NiUpdateData)
class NiUpdateData
{
public:
    float fTime;                 // 00
    void* pCamera;               // 08
    unsigned int Flags;          // 10
    unsigned int RenderObjects;  // 14
    unsigned int FadeNodeDepth;  // 18
};

// src: PC_PDB_2019 (NiInterpolator, reduced: vslots 44 and 57)
class NiInterpolator
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);   // 44
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56();
    virtual bool AlwaysUpdate() const;                                                // 57
};

// src: PC_PDB_2019 (NiTimeController, reduced)
class NiTimeController
{
public:
    enum
    {
        MANAGERCONTROLLED_MASK = 0x0020,
        MANAGERCONTROLLED_POS = 5
    };

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Update(NiUpdateData& UpdateData);   // 42
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();

    bool GetManagerControlled() const
    {
        return ((m_uFlags & MANAGERCONTROLLED_MASK) >> MANAGERCONTROLLED_POS) != 0;
    }

    bool DontDoUpdate(float fTime);

    // src: PC_PDB_2019 (NiRefObject)
    volatile long m_uiRefCount;        // 08
    // src: PC_PDB_2019 (NiObject: 8-byte member slot)
    unsigned int m_uiNiObjectPad;      // 0c
    unsigned short m_uFlags;           // 10
    float m_fFrequency;                // 14
    float m_fPhase;                    // 18
    float m_fLoKeyTime;                // 1c
    float m_fHiKeyTime;                // 20
    float m_fStartTime;                // 24
    float m_fLastTime;                 // 28
    float m_fWeightedLastTime;         // 2c
    float m_fScaledTime;               // 30
    NiObjectNET* m_pkTarget;           // 38
    NiTimeController* m_spNext;        // 40
};

class NiInterpController : public NiTimeController
{
};

// src: PC_PDB_2019 (NiSingleInterpController, reduced)
class NiSingleInterpController : public NiInterpController
{
public:
    NiInterpolator* m_spInterpolator;  // 48
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
};

// src: PC_PDB_2019 (NiPSysModifierFloatCtlr)
class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr
{
public:
    virtual void Update(NiUpdateData& UpdateData);
    virtual void SetModifierValue(float fValue) = 0;   // 66
};

void NiPSysModifierFloatCtlr::Update(NiUpdateData& UpdateData)
{
    if (GetManagerControlled())
    {
        m_fScaledTime = NiInterpController_INVALID_TIME;
    }
    else if (DontDoUpdate(UpdateData.fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, fValue))
        {
            SetModifierValue(fValue);
        }
    }
}
}   // namespace f4m_141c7fff0

// @f4 0x141c800e0
// NiPSysModifierFloatCtlr::SynchronizePoseInterpolator   nipsysmodifierfloatctlr.cpp:48
namespace f4m_141c800f0 {
// Gamebryo's run-time type information: a name and the base class's entry.
class NiRTTI {
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkObjRTTI = GetRTTI();
        while (pkObjRTTI) {
            if (pkObjRTTI == pkRTTI)
                return true;
            pkObjRTTI = pkObjRTTI->GetBaseRTTI();
        }
        return false;
    }

    uint32_t m_uiRefCount;
};

class NiInterpolator : public NiObject {
public:
    float m_fLastTime;
};

// NiFloatInterpolator::ms_RTTI
extern const NiRTTI NiFloatInterpolator_ms_RTTI;

class NiFloatInterpolator : public NiInterpolator {
public:
    void SetPoseValue(float fPoseValue);

    static NiFloatInterpolator* DynamicCast(NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        bool bKind = pkObject->IsKindOf(&NiFloatInterpolator_ms_RTTI);
        return bKind ? (NiFloatInterpolator*)pkObject : 0;
    }
};

class NiPSysModifierCtlr {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void GetTargetFloatValue(float& fValue);
};

// src: PC_PDB_2019 (96 bytes)
class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr {
public:
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
};

// src: PC_PDB_2019 0x141c800f0
void NiPSysModifierFloatCtlr::SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short)
{
    NiFloatInterpolator* pkFloatInterp = NiFloatInterpolator::DynamicCast(pkInterp);
    float fValue;
    GetTargetFloatValue(fValue);
    pkFloatInterp->SetPoseValue(fValue);
}
}   // namespace f4m_141c800f0

// @f4 0x141c80170
// NiPSysModifierFloatCtlr::CreateBlendInterpolator   nipsysmodifierfloatctlr.cpp:65
namespace f4m_141c80180 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendFloatInterpolator_ctor(void* slot, uint8_t flag, float value, uint8_t extra);

void NiPSysModifierFloatCtlr_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendFloatInterpolator_ctor(slot, flag, value, extra);
}
}   // namespace f4m_141c80180

// @f4 0x141c801e0
// NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr   nipsysmodifierfloatctlr.cpp:28
namespace f4m_141c801f0 {
// addr: 0x141c801f0
// src: reasoned name (vtable ??_7NiPSysModifierFloatCtlr@@6B@, symbol map)

extern void* BSFixedString_ctor(void* p, const char* s);
extern void BSFixedString_dtor(void* p);
extern void NiPSysModifierCtlr_ctor(void* self, void* str);
extern void* DAT_142e2d288;

void* NiPSysModifierFloatCtlr_ctor(void* self, const char* name)
{
    void* str;
    NiPSysModifierCtlr_ctor(self, BSFixedString_ctor(&str, name));
    BSFixedString_dtor(&str);
    *(void**)self = &DAT_142e2d288;
    return self;
}
}   // namespace f4m_141c801f0

// @f4 0x141c80230
// NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr   nipsysmodifierfloatctlr.cpp:32
namespace f4m_141c80240 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiPSysModifierCtlr_ctor_2(ConstructedObject* object);

extern const char DAT_142e2d288;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiPSysModifierFloatCtlr_ctor_2(ConstructedObject* object)
{
    NiPSysModifierCtlr_ctor_2(object);
    object->vtable = &DAT_142e2d288;
    return object;
}
}   // namespace f4m_141c80240

// @f4 0x141c80260
// NiPSysModifierFloatCtlr::InterpolatorIsCorrectType   nipsysmodifierfloatctlr.cpp:97
namespace f4m_141c80270 {
// NiPSysModifierFloatCtlr_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c80270 {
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
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object_141c80270 {
    uint64_t unk00;  // 00

    void NiPSysModifierFloatCtlr_InterpolatorIsCorrectType(Inner_141c80270* a_object);
};

void Object_141c80270::NiPSysModifierFloatCtlr_InterpolatorIsCorrectType(Inner_141c80270* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c80270

// @f4 0x141c80270
// NiPSysModifierFloatCtlr::`scalar deleting destructor'
namespace f4m_141c80280 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Particle-system modifier float controller (NiPSysModifierFloatCtlr).
struct ParticleModifierFloatController
{
    ParticleModifierFloatController* NiPSysModifierFloatCtlr_scalar_deleting_destructor(uint32_t flags);
};

void NiPSysModifierCtlr_dtor(ParticleModifierFloatController* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ParticleModifierFloatController* ParticleModifierFloatController::NiPSysModifierFloatCtlr_scalar_deleting_destructor(uint32_t flags)
{
    NiPSysModifierCtlr_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141c80280

// @f4 0x141c802d0
// NiPSysModifierFloatCtlr::GetRTTI   nipsysmodifierfloatctlr.h:23
namespace f4m_141c802e0 {
struct NiRTTI;
extern const NiRTTI NiPSysModifierFloatCtlr_ms_RTTI;

class NiPSysModifierFloatCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierFloatCtlr::GetRTTI() const
{
    return &NiPSysModifierFloatCtlr_ms_RTTI;
}
}   // namespace f4m_141c802e0

// @f4 0x142af4060
// `dynamic initializer for 'NiPSysModifierFloatCtlr::ms_RTTI''   nipsysmodifierfloatctlr.cpp:23
namespace f4m_142af4070 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierFloatCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierFloatCtlr type by name.  src: STRING "NiPSysModifierFloatCtlr"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierFloatCtlr_ms_RTTI, "NiPSysModifierFloatCtlr", &NiPSysModifierCtlr_ms_RTTI);
}
}   // namespace f4m_142af4070
