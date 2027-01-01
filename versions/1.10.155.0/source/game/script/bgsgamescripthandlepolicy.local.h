#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/misc/bgsinventoryitem.h"

class ActiveEffect;
class BGSInventoryItem;
class ExtraDataList;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript {

namespace {

enum HandleType {
    HANDLE_TYPE_FORM_OR_ALIAS,
    HANDLE_TYPE_INVENTORY_ID,
    HANDLE_TYPE_ACTIVE_EFFECT_ID,
    HANDLE_TYPE_INPUT_ENABLE_LAYER_ID,
};

class FindBaseObjVisitor {
    FindBaseObjVisitor(const FindBaseObjVisitor &);
public:
    FindBaseObjVisitor(unsigned short);
    BSContainer::ForEachResult operator()(const ExtraDataList &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    TESForm *QFoundObj() const;
private:
    FindBaseObjVisitor &operator=(const FindBaseObjVisitor &);
    TESForm *pFoundObj;
    TESForm *pCurrentObj;
    unsigned short usTargetInventoryID;
};

class FindRefrObjVisitor {
    FindRefrObjVisitor(const FindRefrObjVisitor &);
public:
    FindRefrObjVisitor(unsigned short);
    BSContainer::ForEachResult operator()(const ExtraDataList &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    TESObjectREFR *QFoundObj() const;
private:
    FindRefrObjVisitor &operator=(const FindRefrObjVisitor &);
    TESObjectREFR *pFoundRef;
    BSContainer::ForEachResult eResult;
    unsigned short usTargetInventoryID;
};

class FindUniqueIDVisitor {
    FindUniqueIDVisitor(const FindUniqueIDVisitor &);
public:
    FindUniqueIDVisitor(const TESObjectREFR *);
    BSContainer::ForEachResult operator()(const ExtraDataList &);
    unsigned short QFoundID() const;
private:
    FindUniqueIDVisitor &operator=(const FindUniqueIDVisitor &);
    const TESObjectREFR *pRefr;
    BSContainer::ForEachResult eResult;
    unsigned short usUniqueID;
};

class AddUniqueIDVisitor : public BGSInventoryItem::StackDataCompareFunctor, public BGSInventoryItem::StackDataWriteFunctor {
    AddUniqueIDVisitor(const AddUniqueIDVisitor &);
public:
    AddUniqueIDVisitor(const TESObjectREFR *, unsigned short, unsigned int);
    virtual bool CompareData(const BGSInventoryItem::Stack &);
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    bool QSuccess() const;
private:
    AddUniqueIDVisitor &operator=(const AddUniqueIDVisitor &);
    const TESObjectREFR *pRefr;
    unsigned int uiNewBaseID;
    unsigned short usNewUniqueID;
    bool bSuccess;
};

class HandlePromoteFunctor {
    HandlePromoteFunctor(const HandlePromoteFunctor &);
public:
    HandlePromoteFunctor();
    BSContainer::ForEachResult operator()(unsigned __int64, bool, bool &);
private:
    HandlePromoteFunctor &operator=(const HandlePromoteFunctor &);
};

class MergeHandlePromoteFunctor {
    MergeHandlePromoteFunctor(const MergeHandlePromoteFunctor &);
public:
    MergeHandlePromoteFunctor(BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> &);
    BSContainer::ForEachResult operator()(unsigned __int64, bool);
private:
    MergeHandlePromoteFunctor &operator=(const MergeHandlePromoteFunctor &);
    BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> &rDest;
};

class FindActiveEffectFunctor {
    FindActiveEffectFunctor(const FindActiveEffectFunctor &);
public:
    FindActiveEffectFunctor(unsigned short);
    ActiveEffect *QEffect() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
private:
    FindActiveEffectFunctor &operator=(const FindActiveEffectFunctor &);
    unsigned short usEffectID;
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
};

}  // namespace

}  // namespace GameScript
