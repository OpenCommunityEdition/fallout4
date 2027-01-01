#pragma once
#include "bscore/bssimplelist.h"
#include "shared/magic/magicsystemdefs.h"

class ActorValueInfo;
class EffectSetting;
class EffectSettingCollection;

class EffectSettingCollection : public BSSimpleList<EffectSetting *> {
public:
    static BSSimpleList<EffectSetting *> * GetEffectSettings(const BSSimpleList<EffectSetting *> & aExclusionList, bool abSortByEffectName);
    static BSSimpleList<EffectSetting *> * GetEffectSettings(EffectSetting * apFilter, bool abAnyFlags, unsigned int aiFlagsNotSet, bool abSortByEffectName);
    static EffectSetting * GetEffectSetting(const char * apEffectID);
    static bool IsEffectDisabled(const char * apEffectID);
    static void DisableEffect(const char * apEffectID);
    static void EnableEffect(const char * apEffectID);
    static int SortByName(EffectSetting * apEffect1, EffectSetting * apEffect2);
    void ClearData();
    static void AddEffect(EffectSetting * apSetting);
    static void RemoveEffect(EffectSetting * apSetting);
    static void ClearKnownEffects();
    static void Reset();
    static void InitItems();
    static void CreateDefaultEffects();
    static EffectSetting * GetUsageMonitorEffectSetting();
    static bool IsUsageMonitorEffectSetting(EffectSetting *);
private:
    EffectSettingCollection();
    ~EffectSettingCollection();
    static EffectSetting * CreateDefaultEffect(unsigned int aiFormID, const char * acEditorID, const char * apEffectName, ActorValueInfo * apAssociatedSkill, float afBaseCost, ActorValueInfo * apPrimaryAV, ActorValueInfo * apSecondaryAV, float afSecondaryAVWeight, unsigned int aiFlags, ActorValueInfo * apResistVariable, int aiEffectArchetype, MagicSystem::CastingType aeCastingType, MagicSystem::Delivery aeDelivery);
    static EffectSettingCollection Instance;
};
