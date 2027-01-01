#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "shared/misc/bgsinventoryitem.h"

class AlchemyItem;
class BGSInventoryItem;
class BGSRefAlias;
class BGSSaveFormBuffer;
class EnchantmentItem;
class RemoveQuestAliasFunctor;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class SaveGameFunctor {
public:
    SaveGameFunctor(BGSSaveFormBuffer * apSaveGameBuffer);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    BGSSaveFormBuffer * pSaveGameBuffer;  // 0x0
};

class RefMatchFunctor : public BGSInventoryItem::StackDataCompareFunctor {
public:
    RefMatchFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    virtual bool CompareData(const BGSInventoryItem::Stack & arStack);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x8
};

class RemoveQuestAliasFunctor : public BGSInventoryItem::StackDataWriteFunctor {
    RemoveQuestAliasFunctor(const RemoveQuestAliasFunctor & arRefAlias);
public:
    RemoveQuestAliasFunctor(const BGSRefAlias & arRefAlias);
protected:
    virtual void WriteDataImpl(TESBoundObject & arBaseObj, BGSInventoryItem::Stack & arStack);
private:
    RemoveQuestAliasFunctor & operator=(const RemoveQuestAliasFunctor &);
    const BGSRefAlias & rRefAlias;  // 0x10
};

class SetTimeLeftFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    SetTimeLeftFunctor(float afTime);
    float QTime() const;
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    void SetTime(float afTime);
private:
    float fTime;  // 0x10
};

class ModTimeLeftFunctor : public SetTimeLeftFunctor {
public:
    ModTimeLeftFunctor(float afDelta);
protected:
    virtual void WriteDataImpl(TESBoundObject & arBaseObj, BGSInventoryItem::Stack & arStack);
private:
    float fDelta;  // 0x18
};

class ProcessWeaponStrikeMagicFunctor : public BGSInventoryItem::StackDataCompareFunctor, public BGSInventoryItem::StackDataWriteFunctor {
public:
    ProcessWeaponStrikeMagicFunctor();
    virtual bool CompareData(const BGSInventoryItem::Stack & arStack);
    EnchantmentItem * QFoundEnchantment() const;
    AlchemyItem * QFoundPoison() const;
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    EnchantmentItem * pEnchantmentOUT;  // 0x18
    AlchemyItem * pPoisonOUT;  // 0x20
};

class SetItemOwnershipFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    SetItemOwnershipFunctor(TESForm * apOwner);
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    TESForm * pOwner;  // 0x10
};

class SetItemOriginalReferenceFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    SetItemOriginalReferenceFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x10
};
