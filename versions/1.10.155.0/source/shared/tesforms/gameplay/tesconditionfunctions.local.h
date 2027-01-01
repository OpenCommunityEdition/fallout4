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

namespace `anonymous-namespace' {

class FindAliasWithScript : public TESObjectREFRDef::IAliasFunctor {
    FindAliasWithScript(const `anonymous-namespace'::FindAliasWithScript &);
public:
    FindAliasWithScript(const TESQuest *, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, const BSFixedString &, const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
    bool GetFound(float &) const;
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    `anonymous-namespace'::FindAliasWithScript & operator=(const `anonymous-namespace'::FindAliasWithScript &);
    const TESQuest * pScopeQuest;  // 0x8
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pScriptType;  // 0x10
    BSFixedString sVarName;  // 0x18
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x20
    float fFoundValue;  // 0x28
    bool bFoundAlias;  // 0x2c
};

class GetItemCountFunctor {
public:
    GetItemCountFunctor(TESForm *);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned int QCount() const;
private:
    BSScrapArray<TESBoundObject *> DataA;  // 0x0
    unsigned int uiCount;  // 0x20
};

struct CheckIfItemIsEquippedFunctor {
private:
    CheckIfItemIsEquippedFunctor(const `anonymous-namespace'::CheckIfItemIsEquippedFunctor &);
public:
    CheckIfItemIsEquippedFunctor(TESObjectREFR &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::CheckIfItemIsEquippedFunctor & operator=(const `anonymous-namespace'::CheckIfItemIsEquippedFunctor &);
public:
    float fReturn;  // 0x0
    TESObjectREFR & rRef;  // 0x8
};

struct IsRefAtLocationFunctor {
    IsRefAtLocationFunctor(TESObjectREFR *);
    BSContainer::ForEachResult operator()(TESForm *);
    TESObjectREFR * pRefObject;  // 0x0
    float fReturn;  // 0x8
};

}  // namespace `anonymous-namespace'
