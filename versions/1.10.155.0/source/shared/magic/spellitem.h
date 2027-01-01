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
        Data() { Initialize(); }
        void Initialize() {
            MagicItem::Data::Initialize();
            eSpellType = MagicSystem::SPELL;
            fChargeTime = 0.0f;
            eCastingType = MagicSystem::CASTING_COUNT;
            eDelivery = MagicSystem::DELIVERY_COUNT;
            fCastDuration = 0.0f;
            fRange = 0.0f;
            pCastingPerk = 0;
        }
        bool operator==(const SpellItem::Data &) const;
        bool operator!=(const SpellItem::Data &) const;
        SpellItem::Data &operator=(const SpellItem::Data &aCopy) {
            MagicItem::Data::operator=(aCopy);
            eSpellType = aCopy.eSpellType;
            eCastingType = aCopy.eCastingType;
            fChargeTime = aCopy.fChargeTime;
            eDelivery = aCopy.eDelivery;
            fCastDuration = aCopy.fCastDuration;
            fRange = aCopy.fRange;
            pCastingPerk = aCopy.pCastingPerk;
            return *this;
        }
        MagicSystem::SpellType QSpellType() const { return eSpellType; }
        MagicSystem::CastingType QCastingType() const { return eCastingType; }
        float QChargeTime() const { return fChargeTime; }
        MagicSystem::Delivery QDelivery() const { return eDelivery; }
        float QCastDuration() const { return fCastDuration; }
        float QRange() const { return fRange; }
        BGSPerk *QCastingPerk() const { return pCastingPerk; }
        void SetSpellType(MagicSystem::SpellType);
        void SetCastingType(MagicSystem::CastingType aeCastingType) { eCastingType = aeCastingType; }
        void SetChargeTime(float);
        void SetDelivery(MagicSystem::Delivery aeDelivery) { eDelivery = aeDelivery; }
        void SetCastDuration(float);
        void SetRange(float);
        void SetCastingPerk(BGSPerk *apPerk) { pCastingPerk = apPerk; }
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
    bool IsPCStartSpell() const { return GetData()->IsFlagSet(17); }
    virtual TESBoundObject * GetMenuDisplayObject() const;
    virtual bool IgnoreResistance() const;
    virtual bool IgnoreLOS() const;
    virtual bool GetNoAbsorb() const;
    virtual bool GetNoDualCastModifications() const;
    virtual MagicSystem::SpellType GetSpellType() const { return data.QSpellType(); }
    virtual void SetCastingType(MagicSystem::CastingType aeCastingType);
    virtual MagicSystem::CastingType GetCastingType() const { return data.QCastingType(); }
    virtual void SetDelivery(MagicSystem::Delivery aeDelivery);
    virtual MagicSystem::Delivery GetDelivery() const { return data.QDelivery(); }
    virtual const ActorValueInfo * GetAssociatedSkill() const;
    bool QSpellUsageIncreasesSkill() const;
    virtual void AdjustCost(float & arfCost, Actor * apActor) const;
    virtual bool GetSkillUsageData(MagicItem::SkillUsageData & arData) const;
    virtual float GetChargeTime() const;
    virtual float GetFixedCastDuration() const { return GetCastingType() == MagicSystem::CONCENTRATION ? data.QCastDuration() : 0.0f; }
    virtual float GetRange() const;
    void SetRange(float);
    bool UsesRange() const;
    virtual bool IsTwoHanded() const;
    BGSPerk *GetCastingPerk() const { return data.QCastingPerk(); }
protected:
    virtual CHUNK_ID GetChunkID() { return SPIT_ID; }
    virtual const MagicItem::Data *GetData() const { return &data; }
    virtual MagicItem::Data *GetData() { return &data; }
    virtual unsigned __int64 GetDataSize() const { return 40; }
    virtual void InitFromChunk(TESFile * apFile);
    virtual void LoadMagicItemChunk(TESFile * apFile, CHUNK_ID apChunkID);
    virtual void LoadChunkDataPostProcess(TESFile * apFile);
    virtual void CopyMagicItemData(MagicItem * apCopy);
public:
    static const unsigned int uiTypeID = SPEL_ID;
private:
    SpellItem::Data data;  // 0x108
};
