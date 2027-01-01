#pragma once
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class ActorValueInfo;
class BGSEquipSlot;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class CombatController;
class CombatInventoryItem;
class CombatInventoryItemGrenade;
class CombatInventoryItemMelee;
class CombatInventoryItemOneHandedBlock;
class CombatInventoryItemRanged;
class CombatInventoryItemResource;
class CombatInventoryItemShield;
class CombatInventoryItemSlot;
class CombatInventoryItemThrown;
class CombatInventoryItemTorch;
class CombatMagicCaster;
class CombatRange;
class EffectItem;
class MagicItem;
class TESAmmo;
class TESForm;
class TESObjectARMO;
class TESObjectLIGH;
template <class T, class U> class CombatInventoryItemMagicT;
template <class T> class BGSObjectInstanceT;

class CombatInventoryItemSlot {
public:
    struct Slots {
        Slots() : usUsedSlots(0), usRequiredSlots(0) {}
        unsigned short usUsedSlots;
        unsigned short usRequiredSlots;
    };
    CombatInventoryItemSlot() : pEquipSlot(0) {}
    CombatInventoryItemSlot(const BGSEquipSlot *apEquipSlot, const Slots &arSlots) : pEquipSlot(apEquipSlot), Slot(arSlots) {}
    const BGSEquipSlot *QEquipSlot() const { return pEquipSlot; }
    unsigned short QUsedSlots() const { return Slot.usUsedSlots; }
    bool CheckConflict(unsigned short ausSlots) const { return (Slot.usUsedSlots &ausSlots) != 0; }
    bool CheckConflict(const CombatInventoryItemSlot &ausSlots) const;
    bool CheckRequiredSlots(unsigned short ausAvailableSlots) const {
        return Slot.usRequiredSlots ? (Slot.usRequiredSlots & ausAvailableSlots) == Slot.usRequiredSlots
                                    : CheckConflict(ausAvailableSlots) || GetSlotCount() == 1;
    }
    unsigned int GetSlotCount() const;
    unsigned int GetSlotIndex(const BGSEquipSlot *apSlot) const;
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    const BGSEquipSlot *pEquipSlot;
    CombatInventoryItemSlot::Slots Slot;
};

class CombatInventoryItemResource {
public:
    CombatInventoryItemResource() : pActorValue(0), fValue(0.0f) {}
    CombatInventoryItemResource(const ActorValueInfo *apInfo, float afValue) : pActorValue(apInfo), fValue(afValue) {}
    const ActorValueInfo *QActorValue() const { return pActorValue; }
    float QValue() const { return fValue; }
protected:
    const ActorValueInfo *pActorValue;
    float fValue;
};

class CombatInventoryItem : public CombatFormObject {
public:
    enum CATEGORY {
        OFFENSIVE,
        RESTORE,
        BUFF,
        DEFENSIVE,
        TACTICAL,
        SUPPORT,
        MISC,
        CATEGORY_COUNT,
    };
    enum TYPE {
        NONE,
        MELEE,
        RANGED,
        BLOCK,
        MAGIC,
        UNUSED,
        STAFF,
        POTION,
        SCROLL,
        TORCH,
        TYPE_COUNT,
    };
    typedef unsigned __int64 ID;
    virtual float GetMinRange() const;
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    virtual float CalculateScore(CombatController *) const = 0;
    virtual CombatInventoryItem *Clone() const = 0;
    virtual bool CheckBusy(CombatController *) const;
    virtual bool CheckShouldEquip(CombatController *apCombatController) const;
    virtual bool GetResource(CombatController *, CombatInventoryItemResource &) const;
    virtual void Equip(CombatController *) const;
    virtual void Unequip(CombatController *) const;
    virtual bool IsValid() const;
    virtual void GetDescription(char *apBuffer, unsigned int auiBufferSize) const;
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
    virtual CombatInventoryItem::TYPE GetEquipType(unsigned int) const;
    virtual CombatInventoryItem::CATEGORY GetCategory() const = 0;
public:
    CombatInventoryItem(const CombatInventoryItem &arItem);
    CombatInventoryItem(const BGSObjectInstance &arItem, float afScore) : Item(arItem), fScore(afScore), Flags(0) {}
    CombatInventoryItem() : Item(0, 0), Flags(0) {}

    // The category, the type and the types for two slots, in four bits each
    CATEGORY QCategory() const { return static_cast<CATEGORY>(Flags.GetValue(0, 0xF)); }
    void SetCategory(CATEGORY aValue) { Flags.SetValue(0, 0xF, aValue); }
    TYPE QType() const { return static_cast<TYPE>(Flags.GetValue(4, 0xF)); }
    void SetType(TYPE aValue) { Flags.SetValue(4, 0xF, aValue); }
    TYPE QEquipType1() const { return static_cast<TYPE>(Flags.GetValue(8, 0xF)); }
    void SetEquipType1(TYPE aValue) { Flags.SetValue(8, 0xF, aValue); }
    TYPE QEquipType2() const { return static_cast<TYPE>(Flags.GetValue(12, 0xF)); }
    void SetEquipType2(TYPE aValue) { Flags.SetValue(12, 0xF, aValue); }

    ID QID() const { return GetID(QItem()); }
    BGSObjectInstance QItem() const { return Item; }
    float QScore() const { return fScore; }
    void SetScore(float afScore) { fScore = afScore; }
    const CombatInventoryItemSlot &QSlot() const { return Slot; }
    void Initialize(const CombatInventoryItemSlot &arSlot);
    TYPE QEquipType(unsigned int auiSlotIndex) const {
        return auiSlotIndex == 0 ? QEquipType1() : auiSlotIndex == 1 ? QEquipType2() : NONE;
    }
    float GetMinEquipTime() const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static ID GetID(const BGSObjectInstance &arItem) {
        return (static_cast<ID>(arItem.QObject()->GetFormID()) << 32) ^ reinterpret_cast<ID>(arItem.QInstanceDataPtr().GetPtr());
    }
protected:
    BGSObjectInstance Item;
    float fScore;
    CombatFlagsT<int> Flags;
    CombatInventoryItemSlot Slot;
};

class CombatInventoryItemComposite : public CombatInventoryItem {
public:
    CombatInventoryItemComposite() {}
    CombatInventoryItemComposite(const BGSObjectInstance &arPrimaryItem, TESForm *apSecondaryItem, float afScore)
        : CombatInventoryItem(arPrimaryItem, afScore), pSecondaryItem(apSecondaryItem) {}
    TESForm *QSecondaryItem() const { return pSecondaryItem; }
    virtual bool IsValid() const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void GetDescription(char *apBuffer, unsigned int auiBufferSize) const;
protected:
    TESForm *pSecondaryItem;
};

class CombatInventoryItemMelee : public CombatInventoryItem {
public:
    CombatInventoryItemMelee(const BGSObjectInstance &arItem, float afScore, float afMaxRange);
    CombatInventoryItemMelee() {}
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    static float CalculateScore(CombatController *apCombatController, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
    virtual float CalculateScore(CombatController *apCombatController) const;
    virtual CombatInventoryItemMelee *Clone() const;
    virtual bool CheckBusy(CombatController *apCombatController) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemMelee");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
    virtual CombatInventoryItem::TYPE GetEquipType(unsigned int auiSlotIndex) const;
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    float fMaxRange;
};

class CombatInventoryItemRanged : public CombatInventoryItemComposite {
public:
    CombatInventoryItemRanged(const BGSObjectInstance &arItem, TESForm *apAmmo, float afScore, const CombatRange &arRange);
    CombatInventoryItemRanged() : Range(0.0f, 0.0f) {}
    TESAmmo *QAmmo() const;
    virtual float GetMinRange() const;
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    static float CalculateScore(CombatController *apCombatController, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, TESAmmo *apAmmo,
                                float afMaxRange);
    static float CalculateScore(CombatController *apCombatController, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, TESAmmo *apAmmo);
    virtual float CalculateScore(CombatController *apCombatController) const;
    virtual CombatInventoryItemRanged *Clone() const;
    virtual bool CheckBusy(CombatController *apCombatController) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemRanged");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
    virtual CombatInventoryItem::TYPE GetEquipType(unsigned int auiSlotIndex) const;
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    CombatRange Range;
    float fOptimalRange;
};

class CombatInventoryItemThrown : public CombatInventoryItemRanged {
public:
    CombatInventoryItemThrown(const BGSObjectInstance &arItem, TESForm *apAmmo, float afScore, const CombatRange &arRange);
    CombatInventoryItemThrown() {}
    virtual float GetEquipRange() const;
    virtual CombatInventoryItemThrown *Clone() const;
    virtual bool CheckBusy(CombatController *apCombatController) const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemThrown");
        return uiclassType;
    }
};

class CombatInventoryItemGrenade : public CombatInventoryItemThrown {
public:
    CombatInventoryItemGrenade(const BGSObjectInstance &arItem, TESForm *apAmmo, float afScore, const CombatRange &arRange);
    CombatInventoryItemGrenade() {}
    virtual float GetEquipRange() const;
    virtual CombatInventoryItemGrenade *Clone() const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemGrenade");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

class CombatInventoryItemShield : public CombatInventoryItem {
public:
    CombatInventoryItemShield(const BGSObjectInstance &arItem, float afScore, float afMaxRange);
    CombatInventoryItemShield() {}
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    static float CalculateScore(CombatController *apCombatController, const BGSObjectInstanceT<TESObjectARMO> &arShield);
    virtual float CalculateScore(CombatController *apCombatController) const;
    virtual CombatInventoryItemShield *Clone() const;
    virtual bool CheckBusy(CombatController *apCombatController) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemShield");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    float fMaxRange;
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItemShield {
public:
    CombatInventoryItemOneHandedBlock(TESForm *apItem, float afScore, float afMaxRange);
    CombatInventoryItemOneHandedBlock() {}
    virtual float CalculateScore(CombatController *) const;
    virtual CombatInventoryItemOneHandedBlock *Clone() const;
    virtual bool CheckShouldEquip(CombatController *apCombatController) const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemOneHandedBlock");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

class CombatInventoryItemTorch : public CombatInventoryItem {
public:
    CombatInventoryItemTorch(TESForm *apItem, float afScore, float afMaxRange);
    CombatInventoryItemTorch() {}
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    static float CalculateScore(CombatController *, TESObjectLIGH *);
    virtual float CalculateScore(CombatController *apCombatController) const;
    virtual CombatInventoryItemTorch *Clone() const;
    virtual bool CheckBusy(CombatController *apCombatController) const;
    virtual bool CheckShouldEquip(CombatController *apCombatController) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemTorch");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
    virtual CombatInventoryItem::TYPE GetEquipType(unsigned int) const;
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    float fMaxRange;
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual CombatMagicCaster *CreateCaster() = 0;
    virtual MagicItem *GetMagic() const;
    CombatInventoryItemMagic(TESForm *apItem, float afScore);
    CombatInventoryItemMagic() : Range(0.0f, 0.0f) {}
    virtual bool CheckShouldEquip(CombatController *) const;
    virtual bool GetResource(CombatController *apCombatController, CombatInventoryItemResource &arResource) const;
    virtual float GetMinRange() const;
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    void SetRanges(const CombatRange &arRange) { Range = arRange; }
    static float CalculateScore(CombatController *apCombatController, MagicItem *apMagic, CombatInventoryItem::TYPE aeType,
                                float afMaxRange);
    static float CalculateScore(CombatController *apCombatController, MagicItem *apMagic, CombatInventoryItem::TYPE aeType);
    virtual float CalculateScore(CombatController *apCombatController) const;
    static float CalculateScoreMult(CombatController *, MagicItem *, CombatInventoryItem::TYPE, float);
    void SetEffect(EffectItem *apEffect) { pEffect = apEffect; }
    EffectItem *QEffect() const { return pEffect; }
    void SetDuration(float afDuration) { fDuration = afDuration; }
    float QDuration() const { return fDuration; }
    void SetMagnitude(float afMagnitude) { fMagnitude = afMagnitude; }
    float QMagnitude() const { return fMagnitude; }
    void SetCost(float afCost) { fCost = afCost; }
    float QCost() const { return fCost; }
    virtual bool CheckBusy(CombatController *apCombatController) const;
    virtual bool IsValid() const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemMagic");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
    virtual CombatInventoryItem::TYPE GetEquipType(unsigned int auiSlotIndex) const;
    EffectItem *pEffect;
    float fDuration;
    float fMagnitude;
    float fCost;
    CombatRange Range;
};

class CombatInventoryItemStaff : public CombatInventoryItemMagic {
public:
    CombatInventoryItemStaff(TESForm *apItem, float afScore) : CombatInventoryItemMagic(apItem, afScore) {}
    CombatInventoryItemStaff() {}
    virtual MagicItem *GetMagic() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemStaff");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
};

class CombatInventoryItemPotion : public CombatInventoryItemMagic {
public:
    CombatInventoryItemPotion(TESForm *apItem, float afScore) : CombatInventoryItemMagic(apItem, afScore) {}
    CombatInventoryItemPotion() {}
    virtual bool CheckBusy(CombatController *) const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemPotion");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
};

class CombatInventoryItemScroll : public CombatInventoryItemMagic {
public:
    CombatInventoryItemScroll(TESForm *apItem, float afScore) : CombatInventoryItemMagic(apItem, afScore) {}
    CombatInventoryItemScroll() {}
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatInventoryItemScroll");
        return uiclassType;
    }
protected:
    virtual CombatInventoryItem::TYPE GetType() const;
};

// A magic item of class T that is cast by a CombatMagicCaster of class U.
template <class T, class U>
class CombatInventoryItemMagicT : public T {
public:
    CombatInventoryItemMagicT() {}
    CombatInventoryItemMagicT(TESForm *apItem, float afScore) : T(apItem, afScore) {}

    virtual CombatMagicCaster *CreateCaster() { return new U(this); }
    virtual CombatInventoryItemMagicT<T, U> *Clone() const { return new CombatInventoryItemMagicT<T, U>(*this); }

    virtual bool CheckShouldEquip(CombatController *apCombatController) const {
        return T::CheckShouldEquip(apCombatController) && U::CheckShouldEquip(apCombatController, this);
    }
    virtual void Equip(CombatController *apCombatController) const { U::Equip(apCombatController, this); }
    virtual void Unequip(CombatController *apCombatController) const { U::Unequip(apCombatController, this); }

    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType =
            CombatObjectBase::GenerateClassType("CombatInventoryItemMagicT") ^ T::GetClassType() ^ U::GetClassType();
        return uiclassType;
    }

protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const { return U::GetCategory(this); }
};
