#pragma once
#include "bscore/bsassert.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

#undef BS_FILE
#ifdef BS_ALT_INGREDIENTITEM   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Shared/Magic/IngredientItem.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\magic\\IngredientItem.h"
#endif

class ActorValueInfo;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class GameSettingCollection;
class IngredientItem;
class TESFile;
template <class T> class SettingT;

class IngredientItem : public MagicItem, public BGSModelMaterialSwap, public TESIcon, public TESWeightForm, public BGSEquipType, public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESValueForm {
public:
    enum IngredientFlag {
        FLAG_END,
    };
    struct GameData {
        GameData() : usKnownEffectFlags(0), usPlayerUses(0) {}
        unsigned short usKnownEffectFlags;  // 0x0
        unsigned short usPlayerUses;  // 0x2
    };
    IngredientItem();
    virtual ~IngredientItem();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    virtual BGSKeyword * GetDefaultKeyword() const;
    virtual bool IsFood() const { return GetData()->IsFlagSet(1); }
    virtual MagicSystem::SpellType GetSpellType() const { return MagicSystem::WORTCRAFT; }
    virtual MagicSystem::CastingType GetCastingType() const { return MagicSystem::FIRE_AND_FORGET; }
    virtual MagicSystem::Delivery GetDelivery() const { return MagicSystem::SELF; }
    virtual unsigned int GetMaxEffectCount() const { return 4; }
    bool GetIngredientEffectLearned(unsigned int aiEffectIndex) const {
        BSASSERT(114, aiEffectIndex < 4, "Invalid effect index passed to GetIngredientEffectLearned");
        return (gamedata.usKnownEffectFlags & (1 << aiEffectIndex)) != 0;
    }
    unsigned short QKnownEffectFlags() const { return gamedata.usKnownEffectFlags; }
    void SetIngredientEffectLearned(unsigned int aiEffectIndex);
    void LearnAllIngredientEffects();
    unsigned int LearnNextIngredientEffect();
    unsigned int AddIngredientUse(unsigned short asUses);
    static unsigned __int64 GetPairKey(const IngredientItem & arItem1, const IngredientItem & arItem2);
    static bool IsKnownFailure(const IngredientItem & arItem1, const IngredientItem & arItem2);
    static void AddKnownFailure(const IngredientItem & arItem1, const IngredientItem & arItem2);
    static void SaveSharedData(BGSSaveGameBuffer * apSaveGameBuffer);
    static void LoadSharedData(BGSLoadGameBuffer * apLoadGameBuffer);
    static void RevertSharedData(BGSLoadGameBuffer *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual bool GetSkillUsageData(MagicItem::SkillUsageData & arData) const;
    virtual const ActorValueInfo * GetAssociatedSkill() const;
    static float GetSkillUseModifier();
    static void SetSkillUseModifier(float afVal) { fSkillUseModifier = afVal; }
    static const float GetSkillUseModifierUseDefaultValue() { return -1.0f; }
protected:
    virtual CHUNK_ID GetChunkID() { return ENIT_ID; }
    virtual const MagicItem::Data *GetData() const { return &data; }
    virtual MagicItem::Data *GetData() { return &data; }
    virtual unsigned __int64 GetDataSize() const { return 8; }
    virtual void InitFromChunk(TESFile * apFile);
    void SaveMagicItemComponents();
    void SaveMagicItemData();
    virtual void LoadMagicItemChunk(TESFile * apFile, CHUNK_ID apChunkID);
    bool CompareMagicItemData(MagicItem * apCompare);
    virtual void CopyMagicItemData(MagicItem * apCopy);
public:
    static const unsigned int uiMaxEffectCount;
    static SettingT<GameSettingCollection> iIngredientUseEffectThreshold;
    static SettingT<GameSettingCollection> iIngredientAlchemyUses;
    static SettingT<GameSettingCollection> iIngredientWortcraftUses;
    static const unsigned int uiTypeID = INGR_ID;
private:
    static float fSkillUseModifier;
    MagicItem::Data data;  // 0x178
    IngredientItem::GameData gamedata;  // 0x180
};
