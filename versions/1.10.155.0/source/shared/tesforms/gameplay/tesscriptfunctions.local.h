#pragma once
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "shared/sharedenums.h"

class Actor;
class BGSInventoryItem;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class ExtraDataList;
class ScriptLocals;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
class hkbNode;
struct CALCED_OBJECT;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

struct AddToContainerFunctor {
private:
    AddToContainerFunctor(const AddToContainerFunctor &);
public:
    AddToContainerFunctor(int, BSScrapArray<CALCED_OBJECT> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    AddToContainerFunctor &operator=(const AddToContainerFunctor &);
public:
    BSScrapArray<CALCED_OBJECT> &rTempCont;
    int iCount;
};

struct AddToRemoveAFunctor {
private:
    AddToRemoveAFunctor(const AddToRemoveAFunctor &);
public:
    AddToRemoveAFunctor(BSTArray<TESForm *, BSTArrayHeapAllocator> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    AddToRemoveAFunctor &operator=(const AddToRemoveAFunctor &);
public:
    BSTArray<TESForm *, BSTArrayHeapAllocator> &rRemoveA;
};

struct CheckFlagFunctor {
private:
    CheckFlagFunctor(const CheckFlagFunctor &);
public:
    CheckFlagFunctor(TESObjectREFR &, float &, ScriptLocals &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    CheckFlagFunctor &operator=(const CheckFlagFunctor &);
public:
    TESObjectREFR &rRefObject;
    ScriptLocals &rScriptLocals;
    float &rReturnValue;
};

}

class GatherDataFunctor {
public:
    GatherDataFunctor(TESBoundObject *apObj);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
    bool QHasObject() const;
    bool QObjectIsEquipped() const;
    unsigned short QItemCount() const;
private:
    TESBoundObject *pObj;
    bool bHasObject;
    bool bObjectIsEquipped;
    unsigned short usCount;
};

class DisplayInventoryFunctor {
public:
    DisplayInventoryFunctor(Actor *apActor, int aiFlags);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
    BSContainer::ForEachResult operator()(const ExtraDataList &arItem);
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> OutfitString;
    Actor *pActor;
    int iFlags;
};

namespace {

class GraphVarTypeQuery : public BSAnimGraphVisit::BShkbVisitor {
public:
    GraphVarTypeQuery(const char *, int);
    hkbVariableInfo::VariableType QType() const;
private:
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *);
    hkbVariableInfo::VariableType TypeInfo;
    const char *pVarName;
};

struct SetAnimationGraphVarFunctor {
    SetAnimationGraphVarFunctor(const char *, const char *, const char *, const char *);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
    BSFixedString VarName;
    const char *pVarVal;
    const char *pVarValOpt1;
    const char *pVarValOpt2;
    bool bSuccessful;
};

struct ModifyMapMarkerFunctor {
    ModifyMapMarkerFunctor();
    BSContainer::ForEachResult operator()(TESForm *);
    BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > MarkersA;
    int iShowAll;
    int iTurnOn;
    int iEnableTravel;
};

}
