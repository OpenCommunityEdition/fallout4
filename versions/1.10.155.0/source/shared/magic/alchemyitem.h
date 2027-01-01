#pragma once
#include "shared/formcomponents/bgscraftingusesound.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgslocalizedstring.h"

class ActorValueInfo;
class BGSKeyword;
class BGSSoundDescriptorForm;
class SpellItem;
class TESFile;
namespace BSStreamer { class ScrapStreamer; }

class AlchemyItem : public MagicItem, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon, public TESWeightForm, public BGSEquipType, public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public BGSCraftingUseSound, public TESDescription {
public:
    enum AlchemyFlag {
        MEDICINE = 16,
        POISON,
        FLAG_END,
    };
    class Data : public MagicItem::Data {
    public:
        Data() { Initialize(); }
        void Initialize() {
            MagicItem::Data::Initialize();
            pAddictionItem = 0;
            fAddictionChance = 0.0f;
            pConsumptionSound = 0;
        }
        bool operator==(const AlchemyItem::Data &) const;
        bool operator!=(const AlchemyItem::Data &) const;
        AlchemyItem::Data &operator=(const AlchemyItem::Data &aCopy) {
            MagicItem::Data::operator=(aCopy);
            pAddictionItem = aCopy.pAddictionItem;
            fAddictionChance = aCopy.fAddictionChance;
            pConsumptionSound = aCopy.pConsumptionSound;
            strAddictionName = aCopy.strAddictionName;
            return *this;
        }
        SpellItem *QAddictionItem() const { return pAddictionItem; }
        float QAddictionChance() const { return fAddictionChance; }
        const BGSLocalizedString &QAddictionName() const { return strAddictionName; }
        BGSSoundDescriptorForm *QConsumptionSound() const { return pConsumptionSound; }
        void SetAddictionItem(SpellItem *apAddictionItem) { pAddictionItem = apAddictionItem; }
        void SetAddictionChance(float);
        void SetAddictionName(const char *);
        void SetConsumptionSound(BGSSoundDescriptorForm *apConsumptionSound) { pConsumptionSound = apConsumptionSound; }
        void LoadAddictionName(TESFile &arFile) { strAddictionName.LoadChunk(arFile); }
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    private:
        SpellItem * pAddictionItem;  // 0x8
        float fAddictionChance;  // 0x10
        BGSSoundDescriptorForm * pConsumptionSound;  // 0x18
        BGSLocalizedString strAddictionName;  // 0x20
    };
    AlchemyItem();
    virtual ~AlchemyItem();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    virtual BGSKeyword * GetDefaultKeyword() const;
    virtual bool IsFood() const { return GetData()->IsFlagSet(1) && !IsPoison(); }
    virtual bool IsMedicine() const { return GetData()->IsFlagSet(16); }
    virtual MagicSystem::SpellType GetSpellType() const { return MagicSystem::POTION; }
    virtual MagicSystem::CastingType GetCastingType() const { return MagicSystem::FIRE_AND_FORGET; }
    virtual MagicSystem::Delivery GetDelivery() const { return MagicSystem::SELF; }
    virtual bool IsPoison() const { return GetData()->IsFlagSet(17); }
    void SetPoison(bool);
    void SetAddictionItem(SpellItem *apObject) { data.SetAddictionItem(apObject); }
    SpellItem *QAddictionItem() const { return data.QAddictionItem(); }
    void SetAddictionChance(float);
    float QAddictionChance() const { return data.QAddictionChance(); }
    void SetAddictionName(const char *);
    const char *QAddictionName() const { return data.QAddictionName().QString(); }
    BGSSoundDescriptorForm *QConsumptionSound() const { return data.QConsumptionSound(); }
    void SetConsumptionSound(BGSSoundDescriptorForm *apObject) { data.SetConsumptionSound(apObject); }
    virtual const ActorValueInfo * GetAssociatedSkill() const;
protected:
    virtual CHUNK_ID GetChunkID() { return ENIT_ID; }
    virtual const MagicItem::Data *GetData() const { return &data; }
    virtual MagicItem::Data *GetData() { return &data; }
    virtual unsigned __int64 GetDataSize() const { return 40; }
    virtual void InitFromChunk(TESFile * apFile);
    virtual void LoadMagicItemChunk(TESFile * apFile, CHUNK_ID apChunkID);
    virtual void CopyMagicItemData(MagicItem * apCopy);
public:
    static const unsigned int uiTypeID = ALCH_ID;
private:
    AlchemyItem::Data data;  // 0x1a8
    TESIcon MessageIcon;  // 0x1d0
};
