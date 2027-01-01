#include "f4_common.h"
#include <math.h>

// @f4 0x1405a26d0
// TESActorBase::SetBaseActorValue   tesactorbase.cpp:101
namespace f4m_1405a26e0 {
class ActorValueInfo;

// The actor value singleton: one ActorValueInfo pointer per hard-coded actor value.
class ActorValue
{
public:
    void* pVTable;
    void* pUnused08;
    ActorValueInfo* pAggression;            // 0x10
    ActorValueInfo* pPrecedingAssistance[5];
    ActorValueInfo* pAssistance;            // 0x40
    ActorValueInfo* pPrecedingConfidence[10];
    ActorValueInfo* pConfidence;            // 0x98
    ActorValueInfo* pPrecedingMorality[23];
    ActorValueInfo* pMorality;              // 0x158
    ActorValueInfo* pPrecedingEnergy[54];
    ActorValueInfo* pEnergy;                // 0x310
};

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue& BSTSingletonImplicit_QInstance();

class TESAIForm
{
public:
    virtual ~TESAIForm();
    uint64_t uiAIData;
    uint32_t uiNoiseInfo;
    uint32_t uiUnused14;
    void* pAIPackList;
    void* pAIPackListNext;

    void TESAIForm_SetAggression(uint8_t aucAggression, bool abSet);   // SetAggression
    void TESAIForm_SetAssistance(uint8_t aucAssistance);               // SetAssistance
    void TESAIForm_SetConfidence(uint8_t aucConfidence, bool abSet);   // SetConfidence
    void TESAIForm_SetEnergy(uint8_t aucEnergy, bool abSet);       // SetEnergy
    void TESAIForm_SetMorality(uint8_t aucMorality, bool abSet);     // SetMorality
};

class TESFullName
{
public:
    virtual ~TESFullName();
    const char* pFullName;
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

class BGSDestructibleObjectForm
{
public:
    virtual ~BGSDestructibleObjectForm();
    void* pData;
};

class BGSSkinForm
{
public:
    virtual ~BGSSkinForm();
    void* pFormSkin;
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    void* pKeywords;
    uint32_t uiNumKeywords;
    uint32_t uiUnused14;
    void* pUnused18;
};

class BGSAttackDataForm
{
public:
    virtual ~BGSAttackDataForm();
    void* pAttackDataMap;
};

class BGSPerkRankArray
{
public:
    virtual ~BGSPerkRankArray();
    void* pPerkRanks;
    uint32_t uiPerkRankCount;
};

class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    void* pProperties;

    void BGSPropertySheet_SetPropertyValue(const ActorValueInfo& arInfo, float afValue);   // SetPropertyValue
};

class TESActorBase :
    public TESAIForm,
    public TESFullName,
    public ActorValueOwner,
    public BGSDestructibleObjectForm,
    public BGSSkinForm,
    public BGSKeywordForm,
    public BGSAttackDataForm,
    public BGSPerkRankArray,
    public BGSPropertySheet
{
public:
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 0x1405a26e0
void TESActorBase::SetBaseActorValue(const ActorValueInfo& arInfo, float afValue)
{
    if (&arInfo == BSTSingletonImplicit_QInstance().pAggression)
    {
        TESAIForm_SetAggression(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_QInstance().pAssistance)
    {
        TESAIForm_SetAssistance(static_cast<uint8_t>(afValue));
    }
    else if (&arInfo == BSTSingletonImplicit_QInstance().pConfidence)
    {
        TESAIForm_SetConfidence(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_QInstance().pEnergy)
    {
        TESAIForm_SetEnergy(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_QInstance().pMorality)
    {
        TESAIForm_SetMorality(static_cast<uint8_t>(afValue), true);
    }
    else
    {
        BGSPropertySheet::BGSPropertySheet_SetPropertyValue(arInfo, floorf(afValue));
    }
}
}   // namespace f4m_1405a26e0
