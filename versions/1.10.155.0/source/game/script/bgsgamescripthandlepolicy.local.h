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

namespace `anonymous-namespace' {

enum HandleType {
    HANDLE_TYPE_FORM_OR_ALIAS,
    HANDLE_TYPE_INVENTORY_ID,
    HANDLE_TYPE_ACTIVE_EFFECT_ID,
    HANDLE_TYPE_INPUT_ENABLE_LAYER_ID,
};

class FindBaseObjVisitor {
    FindBaseObjVisitor(const GameScript::`anonymous-namespace'::FindBaseObjVisitor &);
public:
    FindBaseObjVisitor(unsigned short);
    BSContainer::ForEachResult operator()(const ExtraDataList &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    TESForm * QFoundObj() const;
private:
    GameScript::`anonymous-namespace'::FindBaseObjVisitor & operator=(const GameScript::`anonymous-namespace'::FindBaseObjVisitor &);
    TESForm * pFoundObj;  // 0x0
    TESForm * pCurrentObj;  // 0x8
    unsigned short usTargetInventoryID;  // 0x10
};

class FindRefrObjVisitor {
    FindRefrObjVisitor(const GameScript::`anonymous-namespace'::FindRefrObjVisitor &);
public:
    FindRefrObjVisitor(unsigned short);
    BSContainer::ForEachResult operator()(const ExtraDataList &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    TESObjectREFR * QFoundObj() const;
private:
    GameScript::`anonymous-namespace'::FindRefrObjVisitor & operator=(const GameScript::`anonymous-namespace'::FindRefrObjVisitor &);
    TESObjectREFR * pFoundRef;  // 0x0
    BSContainer::ForEachResult eResult;  // 0x8
    unsigned short usTargetInventoryID;  // 0xc
};

class FindUniqueIDVisitor {
    FindUniqueIDVisitor(const GameScript::`anonymous-namespace'::FindUniqueIDVisitor &);
public:
    FindUniqueIDVisitor(const TESObjectREFR *);
    BSContainer::ForEachResult operator()(const ExtraDataList &);
    unsigned short QFoundID() const;
private:
    GameScript::`anonymous-namespace'::FindUniqueIDVisitor & operator=(const GameScript::`anonymous-namespace'::FindUniqueIDVisitor &);
    const TESObjectREFR * pRefr;  // 0x0
    BSContainer::ForEachResult eResult;  // 0x8
    unsigned short usUniqueID;  // 0xc
};

class AddUniqueIDVisitor : public BGSInventoryItem::StackDataCompareFunctor, public BGSInventoryItem::StackDataWriteFunctor {
    AddUniqueIDVisitor(const GameScript::`anonymous-namespace'::AddUniqueIDVisitor &);
public:
    AddUniqueIDVisitor(const TESObjectREFR *, unsigned short, unsigned int);
    virtual bool CompareData(const BGSInventoryItem::Stack &);
    virtual void WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &);
    bool QSuccess() const;
private:
    GameScript::`anonymous-namespace'::AddUniqueIDVisitor & operator=(const GameScript::`anonymous-namespace'::AddUniqueIDVisitor &);
    const TESObjectREFR * pRefr;  // 0x18
    unsigned int uiNewBaseID;  // 0x20
    unsigned short usNewUniqueID;  // 0x24
    bool bSuccess;  // 0x26
};

class HandlePromoteFunctor {
    HandlePromoteFunctor(const GameScript::`anonymous-namespace'::HandlePromoteFunctor &);
public:
    HandlePromoteFunctor();
    BSContainer::ForEachResult operator()(unsigned __int64, bool, bool &);
private:
    GameScript::`anonymous-namespace'::HandlePromoteFunctor & operator=(const GameScript::`anonymous-namespace'::HandlePromoteFunctor &);
};

class MergeHandlePromoteFunctor {
    MergeHandlePromoteFunctor(const GameScript::`anonymous-namespace'::MergeHandlePromoteFunctor &);
public:
    MergeHandlePromoteFunctor(BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> &);
    BSContainer::ForEachResult operator()(unsigned __int64, bool);
private:
    GameScript::`anonymous-namespace'::MergeHandlePromoteFunctor & operator=(const GameScript::`anonymous-namespace'::MergeHandlePromoteFunctor &);
    BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> & rDest;  // 0x0
};

class FindActiveEffectFunctor {
    FindActiveEffectFunctor(const GameScript::`anonymous-namespace'::FindActiveEffectFunctor &);
public:
    FindActiveEffectFunctor(unsigned short);
    ActiveEffect * QEffect() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
private:
    GameScript::`anonymous-namespace'::FindActiveEffectFunctor & operator=(const GameScript::`anonymous-namespace'::FindActiveEffectFunctor &);
    unsigned short usEffectID;  // 0x0
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;  // 0x8
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
