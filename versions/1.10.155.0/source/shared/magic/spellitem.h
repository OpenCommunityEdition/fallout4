#pragma once
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgsmenudisplayobject.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

class Actor;
class ActorValueInfo;
class BGSPerk;
class TESBoundObject;
class TESFile;
namespace BSStreamer { class ScrapStreamer; }

class SpellItem : public MagicItem, public BGSEquipType, public BGSMenuDisplayObject, public TESDescription {
public:
    enum SpellFlag {
        __UNUSED_0 = 16,
        PC_STARTSPELL,
        INSTANT_CAST,
        IGNORE_LOS_CHECK,
        IGNORE_RESISTANCE,
        NO_ABSORB,
        __UNUSED_6,
        NO_DUAL_CAST_MODS,
        FLAG_END,
    };
    class Data : public MagicItem::Data {
    public:
        Data();
        void Initialize();
        bool operator==(const SpellItem::Data &) const;
        bool operator!=(const SpellItem::Data &) const;
        SpellItem::Data & operator=(const SpellItem::Data & aCopy);
        MagicSystem::SpellType QSpellType() const;
        MagicSystem::CastingType QCastingType() const;
        float QChargeTime() const;
        MagicSystem::Delivery QDelivery() const;
        float QCastDuration() const;
        float QRange() const;
        BGSPerk * QCastingPerk() const;
        void SetSpellType(MagicSystem::SpellType);
        void SetCastingType(MagicSystem::CastingType aeCastingType);
        void SetChargeTime(float);
        void SetDelivery(MagicSystem::Delivery aeDelivery);
        void SetCastDuration(float);
        void SetRange(float);
        void SetCastingPerk(BGSPerk * apPerk);
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    private:
        MagicSystem::SpellType eSpellType;  // 0x8
        float fChargeTime;  // 0xc
        MagicSystem::CastingType eCastingType;  // 0x10
        MagicSystem::Delivery eDelivery;  // 0x14
        float fCastDuration;  // 0x18
        float fRange;  // 0x1c
        BGSPerk * pCastingPerk;  // 0x20
    };
    SpellItem();
    virtual ~SpellItem();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    bool IsPCStartSpell() const;
    virtual TESBoundObject * GetMenuDisplayObject() const;
    virtual bool IgnoreResistance() const;
    virtual bool IgnoreLOS() const;
    virtual bool GetNoAbsorb() const;
    virtual bool GetNoDualCastModifications() const;
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual void SetCastingType(MagicSystem::CastingType aeCastingType);
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void SetDelivery(MagicSystem::Delivery aeDelivery);
    virtual MagicSystem::Delivery GetDelivery() const;
    virtual const ActorValueInfo * GetAssociatedSkill() const;
    bool QSpellUsageIncreasesSkill() const;
    virtual void AdjustCost(float & arfCost, Actor * apActor) const;
    virtual bool GetSkillUsageData(MagicItem::SkillUsageData & arData) const;
    virtual float GetChargeTime() const;
    virtual float GetFixedCastDuration() const;
    virtual float GetRange() const;
    void SetRange(float);
    bool UsesRange() const;
    virtual bool IsTwoHanded() const;
    BGSPerk * GetCastingPerk() const;
protected:
    virtual CHUNK_ID GetChunkID();
    virtual const MagicItem::Data * GetData() const;
    virtual MagicItem::Data * GetData();
    virtual unsigned __int64 GetDataSize() const;
    virtual void InitFromChunk(TESFile * apFile);
    virtual void LoadMagicItemChunk(TESFile * apFile, CHUNK_ID apChunkID);
    virtual void LoadChunkDataPostProcess(TESFile * apFile);
    virtual void CopyMagicItemData(MagicItem * apCopy);
public:
    static const unsigned int uiTypeID;
private:
    SpellItem::Data data;  // 0x108
};
