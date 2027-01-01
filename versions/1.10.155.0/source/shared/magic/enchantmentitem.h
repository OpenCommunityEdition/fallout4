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
        Data();
        void Initialize();
        bool operator==(const EnchantmentItem::Data &) const;
        bool operator!=(const EnchantmentItem::Data &) const;
        EnchantmentItem::Data & operator=(const EnchantmentItem::Data & aCopy);
        MagicSystem::SpellType QSpellType() const;
        MagicSystem::CastingType QCastingType() const;
        int QChargeOverride() const;
        MagicSystem::Delivery QDelivery() const;
        float QChargeTime() const;
        EnchantmentItem * QBaseEnchantment() const;
        BGSListForm * QWornRestrictions() const;
        void SetSpellType(MagicSystem::SpellType);
        void SetCastingType(MagicSystem::CastingType aeCastingType);
        void SetChargeOverride(int);
        void SetDelivery(MagicSystem::Delivery aeDelivery);
        void SetChargeTime(float);
        void SetBaseEnchantment(EnchantmentItem * apBaseEnchantment);
        void SetWornRestrictions(BGSListForm * apWornRestrictions);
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
    bool IsExtendDuration() const;
    void SetExtendDuration(bool);
    bool IsValidEnchantForObject(TESForm * apOwner);
    bool IsValidEnchantmentForWeapon() const;
    bool IsValidEnchantmentForWorn() const;
    bool CanAddEffect(EffectSetting * apEffect);
    static bool EnchantmentItemFilterValidationFunction(EffectSetting * apCheckEffect, void * apValidationItem);
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void SetCastingType(MagicSystem::CastingType aeCastingType);
    virtual void SetDelivery(MagicSystem::Delivery aeDelivery);
    virtual MagicSystem::Delivery GetDelivery() const;
    virtual const ActorValueInfo * GetAssociatedSkill() const;
    virtual float GetChargeTime() const;
    int GetCharge();
    void SetChargeOverride(int);
    int QChargeOverride() const;
    void SetBaseEnchantment(EnchantmentItem * apBaseEnchantment);
    EnchantmentItem * QBaseEnchantment() const;
    void SetWornRestrictions(BGSListForm * apWornRestrictions);
    BGSListForm * QWornRestrictions() const;
    static void ModEnchantments(TBO_InstanceData & arData, const BGSMod::Property::Mod & arMod, const TESBoundObject * apObj, unsigned char acRank);
protected:
    virtual CHUNK_ID GetChunkID();
    virtual const MagicItem::Data * GetData() const;
    virtual MagicItem::Data * GetData();
    virtual unsigned __int64 GetDataSize() const;
    virtual void InitFromChunk(TESFile * apFile);
    virtual void CopyMagicItemData(MagicItem * apCopy);
public:
    static const unsigned int uiTypeID;
private:
    EnchantmentItem::Data data;  // 0xd0
};
