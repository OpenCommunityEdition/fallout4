#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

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
