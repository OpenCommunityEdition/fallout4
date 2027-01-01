#pragma once
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

class ActorValueInfo;
class BGSListForm;
class EffectSetting;
class EnchantmentItem;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESForm;
namespace BGSMod { namespace Property { class Mod; }}
namespace BSStreamer { class ScrapStreamer; }

class EnchantmentItem : public MagicItem {
public:
    enum EnchantmentFlag {
        FLAG_END,
    };
    class Data : public MagicItem::Data {
    public:
        Data() { Initialize(); }
        void Initialize() {
            MagicItem::Data::Initialize();
            iChargeOverride = -1;
            eSpellType = MagicSystem::ENCHANTMENT;
            eCastingType = MagicSystem::CASTING_COUNT;
            eDelivery = MagicSystem::DELIVERY_COUNT;
            fChargeTime = 0.0f;
            pBaseEnchantment = 0;
            pWornRestrictions = 0;
        }
        bool operator==(const EnchantmentItem::Data &) const;
        bool operator!=(const EnchantmentItem::Data &) const;
        EnchantmentItem::Data &operator=(const EnchantmentItem::Data &aCopy) {
            MagicItem::Data::operator=(aCopy);
            eSpellType = aCopy.eSpellType;
            eCastingType = aCopy.eCastingType;
            iChargeOverride = aCopy.iChargeOverride;
            eDelivery = aCopy.eDelivery;
            fChargeTime = aCopy.fChargeTime;
            pBaseEnchantment = aCopy.pBaseEnchantment;
            pWornRestrictions = aCopy.pWornRestrictions;
            return *this;
        }
        MagicSystem::SpellType QSpellType() const { return eSpellType; }
        MagicSystem::CastingType QCastingType() const { return eCastingType; }
        int QChargeOverride() const { return iChargeOverride; }
        MagicSystem::Delivery QDelivery() const { return eDelivery; }
        float QChargeTime() const { return fChargeTime; }
        EnchantmentItem *QBaseEnchantment() const { return pBaseEnchantment; }
        BGSListForm *QWornRestrictions() const { return pWornRestrictions; }
        void SetSpellType(MagicSystem::SpellType);
        void SetCastingType(MagicSystem::CastingType aeCastingType) { eCastingType = aeCastingType; }
        void SetChargeOverride(int);
        void SetDelivery(MagicSystem::Delivery aeDelivery) { eDelivery = aeDelivery; }
        void SetChargeTime(float);
        void SetBaseEnchantment(EnchantmentItem *apBaseEnchantment) { pBaseEnchantment = apBaseEnchantment; }
        void SetWornRestrictions(BGSListForm *apWornRestrictions) { pWornRestrictions = apWornRestrictions; }
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    private:
        MagicSystem::CastingType eCastingType;  // 0x8
        int iChargeOverride;  // 0xc
        MagicSystem::Delivery eDelivery;  // 0x10
        MagicSystem::SpellType eSpellType;  // 0x14
        float fChargeTime;  // 0x18
        EnchantmentItem * pBaseEnchantment;  // 0x20
        BGSListForm * pWornRestrictions;  // 0x28
    };
    EnchantmentItem();
    virtual ~EnchantmentItem();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    bool IsExtendDuration() const { return GetData()->IsFlagSet(2); }
    void SetExtendDuration(bool);
    bool IsValidEnchantForObject(TESForm * apOwner);
    bool IsValidEnchantmentForWeapon() const {
        return GetCastingType() == MagicSystem::FIRE_AND_FORGET && GetDelivery() == MagicSystem::TOUCH;
    }
    bool IsValidEnchantmentForWorn() const {
        return GetCastingType() == MagicSystem::CONSTANT_EFFECT && GetDelivery() == MagicSystem::SELF;
    }
    bool CanAddEffect(EffectSetting * apEffect);
    static bool EnchantmentItemFilterValidationFunction(EffectSetting * apCheckEffect, void * apValidationItem);
    virtual MagicSystem::SpellType GetSpellType() const { return data.QSpellType(); }
    virtual MagicSystem::CastingType GetCastingType() const { return data.QCastingType(); }
    virtual void SetCastingType(MagicSystem::CastingType aeCastingType);
    virtual void SetDelivery(MagicSystem::Delivery aeDelivery);
    virtual MagicSystem::Delivery GetDelivery() const { return data.QDelivery(); }
    virtual const ActorValueInfo * GetAssociatedSkill() const;
    virtual float GetChargeTime() const;
    int GetCharge();
    void SetChargeOverride(int);
    int QChargeOverride() const { return data.QChargeOverride(); }
    void SetBaseEnchantment(EnchantmentItem *apBaseEnchantment) { data.SetBaseEnchantment(apBaseEnchantment); }
    EnchantmentItem *QBaseEnchantment() const { return data.QBaseEnchantment(); }
    void SetWornRestrictions(BGSListForm *apWornRestrictions) { data.SetWornRestrictions(apWornRestrictions); }
    BGSListForm *QWornRestrictions() const { return data.QWornRestrictions(); }
    static void ModEnchantments(TBO_InstanceData & arData, const BGSMod::Property::Mod & arMod, const TESBoundObject * apObj, unsigned char acRank);
protected:
    virtual CHUNK_ID GetChunkID() { return ENIT_ID; }
    virtual const MagicItem::Data *GetData() const { return &data; }
    virtual MagicItem::Data *GetData() { return &data; }
    virtual unsigned __int64 GetDataSize() const { return 48; }
    virtual void InitFromChunk(TESFile * apFile);
    virtual void CopyMagicItemData(MagicItem * apCopy);
public:
    static const unsigned int uiTypeID = ENCH_ID;
private:
    EnchantmentItem::Data data;  // 0xd0
};
