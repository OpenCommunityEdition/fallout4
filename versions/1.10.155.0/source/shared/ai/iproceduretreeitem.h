#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#ifdef BETAVERSION
class BGSProcedureTreeDebugInfoContext;
#endif

class BGSLoadFormBuffer;
class BGSPackageDataList;
class BGSPackageFlagOverrides;
class BGSProcedureCleanUpContext;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSTopicSubtypeUnion;
class BSFixedString;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedure;
class IProcedureTreeExecState;
class IProcedureTreeItem;
class IProcedureTreeVisitor;
class TESFile;
class TESForm;

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
    virtual void CleanUp(BGSProcedureCleanUpContext &) {}
    virtual void RecycleChildren() = 0;
    virtual const BGSTopicSubtypeUnion *GetDialogueTopicSelection() const { return 0; }
    virtual const IAIWorldLocation *GetHoldPositionLocation() const { return 0; }
    virtual const BSFixedString & QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *) {}
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *) {}
    virtual void InitLoadGame(BGSLoadFormBuffer *) {}
    IProcedureTreeExecState() {}
};

class BGSProcedureTreeExecStateFactory : public BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256> {
public:
    static void DestroySafe(IProcedureTreeExecState *apExecState) {
        if (apExecState)
            Destroy(apExecState->QType(), apExecState);
    }
};

class IProcedureTreeVisitor {
public:
    virtual void VisitTreeNode(const IProcedureTreeItem *) {}
    virtual void EndVisitTreeNode(const IProcedureTreeItem *) {}
    virtual void VisitProcedure(const IProcedure *) {}
    virtual bool IsDone() { return false; }
};

class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem() {}
    virtual void Copy(const IProcedureTreeItem *, TESForm *) = 0;
    virtual void InitItem(TESForm *) = 0;
    virtual void Load(TESFile *) = 0;
    virtual void Process(BGSProcessContext &) const = 0;
    virtual void SetParameterListToPointerMode(const BGSPackageDataList &, bool) = 0;
    virtual const BSFixedString & QType() const = 0;
    virtual IProcedureTreeExecState * CreateExecState() const = 0;
    virtual bool GetSuccessCompletesPackage() const { return false; }
    virtual bool GetCombatProcedure() const { return false; }
    virtual bool Validate(BGSProcessContext &) const = 0;
    virtual bool GetCanSucceed() const = 0;
    virtual bool GetAllowPreferredSpeed() const { return false; }
    virtual void ReceiveVisitor(IProcedureTreeVisitor &) const = 0;
    virtual const BGSPackageFlagOverrides * GetFlagOverrides() const = 0;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides *) = 0;
    virtual bool CanHaveFlagOverrides() const = 0;
    virtual bool ValidateExecState(const IProcedureTreeExecState &) const = 0;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext &) const = 0;
#endif
    IProcedureTreeItem() {}
};
