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
        Data();
        void Initialize();
        bool operator==(const AlchemyItem::Data &) const;
        bool operator!=(const AlchemyItem::Data &) const;
        AlchemyItem::Data & operator=(const AlchemyItem::Data & aCopy);
        SpellItem * QAddictionItem() const;
        float QAddictionChance() const;
        const BGSLocalizedString & QAddictionName() const;
        BGSSoundDescriptorForm * QConsumptionSound() const;
        void SetAddictionItem(SpellItem * apAddictionItem);
        void SetAddictionChance(float);
        void SetAddictionName(const char *);
        void SetConsumptionSound(BGSSoundDescriptorForm * apConsumptionSound);
        void LoadAddictionName(TESFile & arFile);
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
    virtual bool IsFood() const;
    virtual bool IsMedicine() const;
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual MagicSystem::Delivery GetDelivery() const;
    virtual bool IsPoison() const;
    void SetPoison(bool);
    void SetAddictionItem(SpellItem * apObject);
    SpellItem * QAddictionItem() const;
    void SetAddictionChance(float);
    float QAddictionChance() const;
    void SetAddictionName(const char *);
    const char * QAddictionName() const;
    BGSSoundDescriptorForm * QConsumptionSound() const;
    void SetConsumptionSound(BGSSoundDescriptorForm * apObject);
    virtual const ActorValueInfo * GetAssociatedSkill() const;
protected:
    virtual CHUNK_ID GetChunkID();
    virtual const MagicItem::Data * GetData() const;
    virtual MagicItem::Data * GetData();
    virtual unsigned __int64 GetDataSize() const;
    virtual void InitFromChunk(TESFile * apFile);
    virtual void LoadMagicItemChunk(TESFile * apFile, CHUNK_ID apChunkID);
    virtual void CopyMagicItemData(MagicItem * apCopy);
public:
    static const unsigned int uiTypeID;
private:
    AlchemyItem::Data data;  // 0x1a8
    TESIcon MessageIcon;  // 0x1d0
};
