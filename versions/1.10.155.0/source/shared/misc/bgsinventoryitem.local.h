#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryitem.h"

class AlchemyItem;
class EnchantmentItem;
class ExtraDataList;
class TESBoundObject;
class TESForm;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class GetCountFunctor {
public:
    GetCountFunctor();
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arStack);
    unsigned int QCount() const;
private:
    unsigned int uiCount;  // 0x0
};

namespace `anonymous-namespace' {

class GetWeightFunctor {
public:
    GetWeightFunctor(TESBoundObject *);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
    float QTotal() const;
private:
    TESBoundObject * pObject;  // 0x0
    float fWeight;  // 0x8
};

class GetValueFunctor {
public:
    GetValueFunctor(TESBoundObject *);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
    int QTotal() const;
private:
    TESBoundObject * pObject;  // 0x0
    int iValue;  // 0x8
};

}  // namespace `anonymous-namespace'

class IsFlagSetFunctor {
public:
    IsFlagSetFunctor(BGSInventoryItem::Stack::Flag aeFlag);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arStack);
    bool QResult() const;
private:
    BGSInventoryItem::Stack::Flag eFlag;  // 0x0
    BSContainer::ForEachResult eResult;  // 0x4
};

class MatchEquippedAndFavoriteDataFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    MatchEquippedAndFavoriteDataFunctor(BGSInventoryItem::Stack * apSourceStack);
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spSourceStack;  // 0x10
};

class FindExtraFunctor {
public:
    FindExtraFunctor(EXTRA_DATA_TYPE aeExtra);
    BSContainer::ForEachResult operator()(const ExtraDataList & arExtra);
    bool QFound() const;
private:
    unsigned char cExtra;  // 0x0
    bool bFound;  // 0x1
};

class IsFavoriteFunctor : public BGSInventoryItem::StackDataCompareFunctor {
public:
    IsFavoriteFunctor(unsigned int auiTargetStack);
    virtual bool CompareData(const BGSInventoryItem::Stack & arStack);
private:
    unsigned int uiTargetStack;  // 0x8
};

class SetFavoriteFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    SetFavoriteFunctor(char acIndex);
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    char cIndex;  // 0x10
};

class RemoveFavoriteFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    RemoveFavoriteFunctor();
protected:
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
};

class GetItemOwnershipFunctor {
public:
    GetItemOwnershipFunctor();
    BSContainer::ForEachResult operator()(const ExtraDataList & arExtra);
    TESForm * QOwnershipForm() const;
private:
    TESForm * pOwnershipForm;  // 0x0
};

class GetStealValueFunctor {
public:
    GetStealValueFunctor(bool abDefaultStolen, TESForm * apOwner, int aiItemValue, int aiAmountCounter);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arStack);
    int QTotal() const;
private:
    bool bDefaultStolen;  // 0x0
    TESForm * pOwner;  // 0x8
    int iItemValue;  // 0x10
    int iAmountCounter;  // 0x14
    int iTotal;  // 0x18
};

class SetPoisonFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    SetPoisonFunctor(AlchemyItem * apPoison, unsigned int auiUses);
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    AlchemyItem * pPoison;  // 0x10
    unsigned int uiUses;  // 0x18
};

class SetEnchantmentFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    SetEnchantmentFunctor(EnchantmentItem * apEnch, unsigned short ausCharge);
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
private:
    EnchantmentItem * pEnch;  // 0x10
    unsigned short usCharge;  // 0x18
};
