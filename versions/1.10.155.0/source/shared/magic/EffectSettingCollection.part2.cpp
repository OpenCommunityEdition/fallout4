#include "f4_common.h"


// @f4 0x140072d40
// EffectSettingCollection::CreateDefaultEffect   effectsettingcollection.cpp:249
namespace f4m_140072d40 {
class ActorValueInfo;
namespace MagicSystem { enum CastingType { FireAndForget }; enum Delivery { Self }; }
class TESDataHandler;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern TESDataHandler *DAT_1458cf080;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, unsigned __int64, unsigned, bool);

class TESForm {
public:
    struct Table {
        void *base[0x3b];
        bool (*SetEditorID)(TESForm *, const char *);
        void *other[5];
        void (*SetFormID)(TESForm *, unsigned, bool);
    } *table;
};
class EffectSetting : public TESForm {
public:
    char baseData[0x68];
    unsigned flags;
    float baseCost;
    void *associatedItem;
    ActorValueInfo *associatedSkill, *resistVariable;
    char effectData[0x3c];
    float secondaryAVWeight;
    char archetypeData[8];
    ActorValueInfo *primaryAV;
    char artData[0x10];
    MagicSystem::CastingType castingType;
    MagicSystem::Delivery delivery;
    ActorValueInfo *secondaryAV;
    char remaining[0xb0];
    EffectSetting();
    static void *operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size, 0, false);
    }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void EffectSetting_SetEffectName(EffectSetting *, const char *);
extern void EffectSetting_SetEffectArchetype(EffectSetting *, int);
extern bool TESDataHandler_AddFormToDataHandler(TESDataHandler *, TESForm *);
class EffectSettingCollection {
    static EffectSetting *CreateDefaultEffect(unsigned, const char *, const char *, ActorValueInfo *, float,
        ActorValueInfo *, ActorValueInfo *, float, unsigned, ActorValueInfo *, int, MagicSystem::CastingType, MagicSystem::Delivery);
};

// src: PC_PDB_2019 0x140072d40
EffectSetting *EffectSettingCollection::CreateDefaultEffect(unsigned aiFormID, const char *acEditorID,
    const char *apEffectName, ActorValueInfo *apAssociatedSkill, float afBaseCost,
    ActorValueInfo *apPrimaryAV, ActorValueInfo *apSecondaryAV, float afSecondaryAVWeight,
    unsigned aiFlags, ActorValueInfo *apResistVariable, int aiEffectArchetype,
    MagicSystem::CastingType aeCastingType, MagicSystem::Delivery aeDelivery) {
    if (TESForm_GetFormByNumericID(aiFormID))
        return 0;
    EffectSetting *effect = new EffectSetting;
    effect->table->SetFormID(effect, aiFormID, true);
    effect->table->SetEditorID(effect, acEditorID);
    effect->flags = aiFlags;
    EffectSetting_SetEffectName(effect, apEffectName);
    effect->baseCost = afBaseCost;
    effect->primaryAV = apPrimaryAV;
    effect->secondaryAV = apSecondaryAV;
    effect->secondaryAVWeight = apSecondaryAV ? afSecondaryAVWeight : 0.0f;
    effect->associatedSkill = apAssociatedSkill;
    effect->resistVariable = apResistVariable;
    EffectSetting_SetEffectArchetype(effect, aiEffectArchetype);
    effect->castingType = aeCastingType;
    effect->delivery = aeDelivery;
    TESDataHandler_AddFormToDataHandler(DAT_1458cf080, effect);
    return effect;
}
}   // namespace f4m_140072d40
