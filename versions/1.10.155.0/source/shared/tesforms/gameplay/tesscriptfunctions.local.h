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

namespace `anonymous-namespace' {

struct AddToContainerFunctor {
private:
    AddToContainerFunctor(const `anonymous-namespace'::AddToContainerFunctor &);
public:
    AddToContainerFunctor(int, BSScrapArray<CALCED_OBJECT> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::AddToContainerFunctor & operator=(const `anonymous-namespace'::AddToContainerFunctor &);
public:
    BSScrapArray<CALCED_OBJECT> & rTempCont;  // 0x0
    int iCount;  // 0x8
};

struct AddToRemoveAFunctor {
private:
    AddToRemoveAFunctor(const `anonymous-namespace'::AddToRemoveAFunctor &);
public:
    AddToRemoveAFunctor(BSTArray<TESForm *, BSTArrayHeapAllocator> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::AddToRemoveAFunctor & operator=(const `anonymous-namespace'::AddToRemoveAFunctor &);
public:
    BSTArray<TESForm *, BSTArrayHeapAllocator> & rRemoveA;  // 0x0
};

struct CheckFlagFunctor {
private:
    CheckFlagFunctor(const `anonymous-namespace'::CheckFlagFunctor &);
public:
    CheckFlagFunctor(TESObjectREFR &, float &, ScriptLocals &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::CheckFlagFunctor & operator=(const `anonymous-namespace'::CheckFlagFunctor &);
public:
    TESObjectREFR & rRefObject;  // 0x0
    ScriptLocals & rScriptLocals;  // 0x8
    float & rReturnValue;  // 0x10
};

}  // namespace `anonymous-namespace'

class GatherDataFunctor {
public:
    GatherDataFunctor(TESBoundObject * apObj);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    bool QHasObject() const;
    bool QObjectIsEquipped() const;
    unsigned short QItemCount() const;
private:
    TESBoundObject * pObj;  // 0x0
    bool bHasObject;  // 0x8
    bool bObjectIsEquipped;  // 0x9
    unsigned short usCount;  // 0xa
};

class DisplayInventoryFunctor {
public:
    DisplayInventoryFunctor(Actor * apActor, int aiFlags);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const ExtraDataList & arItem);
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> OutfitString;  // 0x0
    Actor * pActor;  // 0x10
    int iFlags;  // 0x18
};

namespace `anonymous-namespace' {

class GraphVarTypeQuery : public BSAnimGraphVisit::BShkbVisitor {
public:
    GraphVarTypeQuery(const char *, int);
    hkbVariableInfo::VariableType QType() const;
private:
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *);
    hkbVariableInfo::VariableType TypeInfo;  // 0x18
    const char * pVarName;  // 0x20
};

struct SetAnimationGraphVarFunctor {
    SetAnimationGraphVarFunctor(const char *, const char *, const char *, const char *);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
    BSFixedString VarName;  // 0x0
    const char * pVarVal;  // 0x8
    const char * pVarValOpt1;  // 0x10
    const char * pVarValOpt2;  // 0x18
    bool bSuccessful;  // 0x20
};

struct ModifyMapMarkerFunctor {
    ModifyMapMarkerFunctor();
    BSContainer::ForEachResult operator()(TESForm *);
    BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > MarkersA;  // 0x0
    int iShowAll;  // 0x20
    int iTurnOn;  // 0x24
    int iEnableTravel;  // 0x28
};

}  // namespace `anonymous-namespace'
