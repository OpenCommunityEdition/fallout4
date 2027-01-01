#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/tescondition.h"
#ifdef BETAVERSION
class BGSProcedureTreeDebugInfoContext;
#endif

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\ai\\BGSProcedureTree.h"

class BGSLoadFormBuffer;
class BGSPackageDataList;
class BGSPackageFlagOverrides;
class BGSProcedureCleanUpContext;
class BGSProcedureTreeBranch;
class BGSProcedureTreeConditionalItem;
class BGSProcedureTreeOneChildExecState;
class BGSProcedureTreeProcedure;
class BGSProcedureTreeRandom;
class BGSProcedureTreeRandomExecState;
class BGSProcedureTreeSequence;
class BGSProcedureTreeSequenceExecState;
class BGSProcedureTreeSimultaneous;
class BGSProcedureTreeSimultaneousExecState;
class BGSProcedureTreeStacked;
class BGSProcedureTreeStackedExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSTopicSubtypeUnion;
class BSTArrayHeapAllocator;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedure;
class IProcedureTreeExecState;
class IProcedureTreeItem;
class IProcedureTreeVisitor;
class TESFile;
class TESForm;
template <class T> class BSTArrayConstIterator;

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    BGSProcedureTreeConditionalItem() {}
    virtual ~BGSProcedureTreeConditionalItem() {}
    virtual void Copy(const IProcedureTreeItem * apSource, TESForm * apOwner);
    virtual void InitItem(TESForm * apOwner);
    virtual void Load(TESFile * apFile);
    virtual IProcedureTreeExecState * CreateExecState() const;
    TESCondition &QCondition() { return Condition; }
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
private:
    TESCondition Condition;  // 0x8
};

class BGSProcedureTreeProcedure : public BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem> {
public:
    BGSProcedureTreeProcedure();
    virtual ~BGSProcedureTreeProcedure();
    virtual void Copy(const IProcedureTreeItem * apCopy, TESForm * apOwner);
    virtual void Load(TESFile * apFile);
    virtual void InitItem(TESForm * apForm);
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool Validate(BGSProcessContext & arContext) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual void SetParameterListToPointerMode(const BGSPackageDataList & aPackageDataList, bool bmode);
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual bool GetCanSucceed() const;
    virtual bool GetAllowPreferredSpeed() const;
    virtual void ReceiveVisitor(IProcedureTreeVisitor & arVisitor) const;
    virtual const BGSPackageFlagOverrides * GetFlagOverrides() const;
    virtual bool CanHaveFlagOverrides() const { return true; }
    virtual void SetFlagOverrides(BGSPackageFlagOverrides * apOverrides);
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetCombatProcedure() const;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
    void SetProcedure(IProcedure * apProcedure);
private:
    IProcedure * pProcedure;  // 0x10
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    struct PROCEDURE_TREE_BRANCH_DATA {
        unsigned int uiChildrenCount;  // 0x0
        unsigned int uiFlags;  // 0x4
    };
    enum Flags {
        PTB_REPEAT_WHEN_COMPLETE = 1,
        PTB_COMPLETE_WHEN_ALL_CHILDREN_COMPLETE,
    };
    typedef BSTArrayConstIterator<IProcedureTreeItem *> TreeItemIter;
    virtual void AddChild(IProcedureTreeItem * apChild) { ChildrenA.Add(apChild); }
    BGSProcedureTreeBranch() : uiFlags(0) {}
    virtual ~BGSProcedureTreeBranch();
    virtual void Copy(const IProcedureTreeItem * apCopy, TESForm * apOwner);
    virtual void Load(TESFile * apFile);
    virtual void InitItem(TESForm * apForm);
    virtual void SetParameterListToPointerMode(const BGSPackageDataList & aPackageDataList, bool bmode);
    BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator> & QChildren();
    virtual bool GetCanSucceed() const;
    virtual const BGSPackageFlagOverrides *GetFlagOverrides() const { return 0; }
    virtual bool CanHaveFlagOverrides() const { return false; }
    virtual void SetFlagOverrides(BGSPackageFlagOverrides *) {}
    bool QRepeatWhenComplete() const { return uiFlags & 1; }
    bool QCompleteWhenAllChildrenComplete() const { return (uiFlags >> 1) & 1; }
    virtual bool Validate(BGSProcessContext &) const { return true; }
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual void ReceiveVisitor(IProcedureTreeVisitor & arVisitor) const;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
protected:
    BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator> ChildrenA;  // 0x10
    unsigned int uiFlags;  // 0x28
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState {
public:
    virtual unsigned int QNodeIndex() const = 0;
    BGSProcedureTreeOneChildExecState() : pChildState(0) {}
    virtual ~BGSProcedureTreeOneChildExecState() {
        BGSProcedureTreeExecStateFactory::DestroySafe(pChildState);
        pChildState = 0;
    }
    virtual void CleanUp(BGSProcedureCleanUpContext &arContext) {
        if (pChildState)
            pChildState->CleanUp(arContext);
    }
    virtual void RecycleChildren() {
        BGSProcedureTreeExecStateFactory::DestroySafe(pChildState);
        pChildState = 0;
    }
    const IProcedureTreeExecState *QChildState() const { return pChildState; }
    IProcedureTreeExecState *QChildState() { return pChildState; }
    void SetChildState(IProcedureTreeExecState * apChildState, BGSProcessContext & arContext);
    virtual const BGSTopicSubtypeUnion *GetDialogueTopicSelection() const {
        return pChildState ? pChildState->GetDialogueTopicSelection() : 0;
    }
    virtual const IAIWorldLocation *GetHoldPositionLocation() const { return pChildState ? pChildState->GetHoldPositionLocation() : 0; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    IProcedureTreeExecState * pChildState;  // 0x8
};

class BGSProcedureTreeSequence : public BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch> {
    virtual void Process(BGSProcessContext & arContext) const;
};

class BGSProcedureTreeSequenceExecState : public BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState> {
public:
    BGSProcedureTreeSequenceExecState() : iNodeIndex(0) {}
    virtual unsigned int QNodeIndex() const { return iNodeIndex; }
    void SetNodeIndex(unsigned int aiNodeIndex) { iNodeIndex = aiNodeIndex; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    unsigned int iNodeIndex;  // 0x10
};

class BGSProcedureTreeStacked : public BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch> {
    virtual void Process(BGSProcessContext & arContext) const;
};

class BGSProcedureTreeStackedExecState : public BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState> {
public:
    BGSProcedureTreeStackedExecState() : iNodeIndex(0) {}
    virtual unsigned int QNodeIndex() const { return iNodeIndex; }
    void SetNodeIndex(unsigned int aiNodeIndex) { iNodeIndex = aiNodeIndex; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    unsigned int iNodeIndex;  // 0x10
};

class BGSProcedureTreeSimultaneous : public BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch> {
public:
    BGSProcedureTreeSimultaneous() : pFlagOverrides(0), bRequireAllChildrenToComplete(false) {}
    virtual void Process(BGSProcessContext & arContext) const;
    virtual const BGSPackageFlagOverrides *GetFlagOverrides() const { return pFlagOverrides; }
    virtual void SetFlagOverrides(BGSPackageFlagOverrides * apOverrides);
    virtual bool CanHaveFlagOverrides() const { return true; }
    virtual void Load(TESFile * apFile);
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual bool GetCanSucceed() const;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
    void SetRequireAllChildrenToComplete(bool);
protected:
    BGSPackageFlagOverrides * pFlagOverrides;  // 0x30
    bool bRequireAllChildrenToComplete;  // 0x38
};

class BGSProcedureTreeSimultaneousExecState : public BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState> {
public:
    struct ChildInfo {
        struct EqualityFunctor {
            bool operator()(const BGSProcedureTreeSimultaneousExecState::ChildInfo &arInfo, unsigned int aiIndex) const {
                return arInfo.iIndex == aiIndex;
            }
        };
        ChildInfo() : iIndex(0), pExecState(0) {}
        bool operator>(const BGSProcedureTreeSimultaneousExecState::ChildInfo &arOther) const { return iIndex > arOther.iIndex; }
        void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData) const;
        void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
        void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
        unsigned int iIndex;  // 0x0
        IProcedureTreeExecState * pExecState;  // 0x8
    };
    struct ChildInfoEqualityFunctor {
        bool operator()(const BGSProcedureTreeSimultaneousExecState::ChildInfo &, unsigned int) const;
    };
    BGSProcedureTreeSimultaneousExecState() {}
    virtual ~BGSProcedureTreeSimultaneousExecState() { RecycleChildren(); }
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    virtual const BGSTopicSubtypeUnion * GetDialogueTopicSelection() const;
    virtual const IAIWorldLocation * GetHoldPositionLocation() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator> ChildInfoA;  // 0x8
};

class BGSProcedureTreeRandom : public BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch> {
public:
    virtual void Process(BGSProcessContext & arContext) const;
    BGSProcedureTreeRandom() : bTryEachBeforeRepeating(true) {}
    virtual IProcedureTreeExecState * CreateExecState() const;
private:
    bool bTryEachBeforeRepeating;  // 0x30
};

class BGSProcedureTreeRandomExecState : public BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState> {
public:
    BGSProcedureTreeRandomExecState();
    void CreateNewPermutation();
    virtual unsigned int QNodeIndex() const {
        BSASSERT(532, iPermutationArrayIndex < iPermutationA.QSize(), "BGSProcedureTreeRandomExecState - accessing index out of bounds ");
        return iPermutationA[iPermutationArrayIndex];
    }
    unsigned int QIsDone() const { return iPermutationArrayIndex >= iPermutationA.QSize(); }
    void NextNode() { ++iPermutationArrayIndex; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    unsigned int iPermutationArrayIndex;  // 0x10
    BSTArray<unsigned int, BSTArrayHeapAllocator> iPermutationA;  // 0x18
};
