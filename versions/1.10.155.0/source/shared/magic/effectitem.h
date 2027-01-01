#pragma once
#include "shared/ai/tescondition.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicsystemdefs.h"

class Actor;
class ActorValueInfo;
class BGSLoadGameBuffer;
class BGSLocalizedString;
class BGSSaveGameBuffer;
class EffectItem;
class EffectSetting;
class Script;
class TESFile;
class TESForm;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

struct EffectItemData {
    EffectItemData() : fMagnitude(0.0f), iArea(0), iDuration(0) {}
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    float fMagnitude;  // 0x0
    int iArea;  // 0x4
    int iDuration;  // 0x8
};

class EffectItem {
public:
    EffectItem();
    EffectItem(EffectSetting * apEffectSetting, float afMagnitude, int aiDuration, int aiArea);
    EffectItem(const EffectItem * apEffect);
    ~EffectItem();
    bool Load(TESFile * apFile, const char * apSpellName);
    void Copy(const EffectItem * apCopy);
    void InitItem(TESForm * apForm);
    bool Compare(const EffectItem * apCompare) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    EffectSetting * QEffectSetting() const { return pEffectSetting; }
    float GetMagnitude() const;
    bool SetMagnitude(float afMagnitude);
    int GetArea() const;
    bool SetArea(int aiArea);
    int GetDuration() const;
    bool SetDuration(int aiDuration);
    float GetFullDuration() const { return GetDuration() + pEffectSetting->GetTaperDuration(); }
    MagicSystem::CastingType QCastingType() const { return pEffectSetting ? pEffectSetting->QCastingType() : MagicSystem::CASTING_COUNT; }
    MagicSystem::Delivery QDelivery() const { return pEffectSetting ? pEffectSetting->QDelivery() : MagicSystem::DELIVERY_COUNT; }
    int IsAssociatedItemUsed();
    bool IsActorValueUsed() { return pEffectSetting->IsAssociatedActorValueUsed(); }
    bool IsScriptEffect();
    bool CreatesProjectileOnLocation() const { return pEffectSetting->CreatesProjectileOnLocation(); }
    bool UsesAreaForExplosion() const { return !pEffectSetting->IsBarrierEffect(); }
    bool IsDisabled() const { return pEffectSetting->IsDisabled(); }
    bool IsHostile();
    void SetHostile(bool);
    bool IsUsageMonitorEffect();
    const BGSLocalizedString & GetEffectName() const;
    const ActorValueInfo *QAssociatedSkill() const { return pEffectSetting->QAssociatedSkill(); }
    Script * GetScript();
    float GetCost(Actor * apActor) const;
    float QRawCost() const { return fRawCost; }
    TESCondition * GetConditions() { return &Conditions; }
    const TESCondition * GetConditions() const { return &Conditions; }
    void SetConditions(const TESCondition * apCondition);
    void SetEffect(EffectSetting * apEffectSetting);
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & arBuffer, const char * apBeginTagFormat, const char * apEndTagFormat, float aCalcedMagnitude, float aCalcedDuration);
private:
    void RecalculateRawCost();
    void Initialize(EffectSetting * apEffectSetting, float afMagnitude, int aiDuration, int aiArea);
    EffectItemData data;  // 0x0
    EffectSetting * pEffectSetting;  // 0x10
    float fRawCost;  // 0x18
    TESCondition Conditions;  // 0x20
};
