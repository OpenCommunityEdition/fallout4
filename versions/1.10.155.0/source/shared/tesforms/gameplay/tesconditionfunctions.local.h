#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class BGSInventoryItem;
class BGSRefAlias;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
class TESQuest;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; class ObjectTypeInfo; }

namespace {

class FindAliasWithScript : public TESObjectREFRDef::IAliasFunctor {
    FindAliasWithScript(const FindAliasWithScript &);
public:
    FindAliasWithScript(const TESQuest *, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, const BSFixedString &, const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
    bool GetFound(float &) const;
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    FindAliasWithScript &operator=(const FindAliasWithScript &);
    const TESQuest *pScopeQuest;
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pScriptType;
    BSFixedString sVarName;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    float fFoundValue;
    bool bFoundAlias;
};

class GetItemCountFunctor {
public:
    GetItemCountFunctor(TESForm *);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned int QCount() const;
private:
    BSScrapArray<TESBoundObject *> DataA;
    unsigned int uiCount;
};

struct CheckIfItemIsEquippedFunctor {
private:
    CheckIfItemIsEquippedFunctor(const CheckIfItemIsEquippedFunctor &);
public:
    CheckIfItemIsEquippedFunctor(TESObjectREFR &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    CheckIfItemIsEquippedFunctor &operator=(const CheckIfItemIsEquippedFunctor &);
public:
    float fReturn;
    TESObjectREFR &rRef;
};

struct IsRefAtLocationFunctor {
    IsRefAtLocationFunctor(TESObjectREFR *);
    BSContainer::ForEachResult operator()(TESForm *);
    TESObjectREFR *pRefObject;
    float fReturn;
};

}
