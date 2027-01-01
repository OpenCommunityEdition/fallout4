#pragma once
#ifdef BETAVERSION
class BGSProcedureTreeDebugInfoContext;
#endif

class Actor;
class BGSListForm;
class BGSPackageDataList;
class BGSPackageFlagOverrides;
class BGSProcessContext;
class BGSVisitProceduresInitActorLocation;
class BSFixedString;
class BSTArrayHeapAllocator;
class IPackageDataTypeCheck;
class IProcedure;
class IProcedureTreeExecState;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <int T, int U> class BSUntypedPointerHandle;

class IProcedure {
public:
    virtual ~IProcedure() {}
    virtual void Copy(IProcedure *) {}
    virtual bool Compare(IProcedure *) { return true; }
    virtual void Save() {}
    virtual void Load(TESFile *) {}
    virtual void InitItem(TESForm *) = 0;
    virtual bool Validate(BGSProcessContext &) const = 0;
    virtual bool ValidateExecState(const IProcedureTreeExecState &) const = 0;
    virtual IProcedureTreeExecState * CreateExecState() const = 0;
    virtual void InitExecState(BGSProcessContext &) const {}
    virtual void InitActorLocation(BGSProcessContext &, BGSVisitProceduresInitActorLocation &) const = 0;
    virtual void InitActorAnimPose(BGSProcessContext &) const = 0;
    virtual void Process(BGSProcessContext &) const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext &) const = 0;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * GetEscortTargets(BGSProcessContext &) const = 0;
    virtual bool CheckGuardWarnTargets(BGSProcessContext &, BGSListForm &) const = 0;
    virtual bool GetWarningToLeave(BGSProcessContext &) const = 0;
    virtual unsigned int GetNumParamsExpected() const = 0;
    virtual const IPackageDataTypeCheck & QExpectedParamType(unsigned int) const = 0;
    virtual const char * QExpectedParamName(unsigned int) const = 0;
    virtual bool GetParamRequired(unsigned int) const = 0;
    virtual bool GetCanSucceed() const = 0;
    virtual bool GetSuccessCompletesPackage() const = 0;
    virtual bool GetContinueWhenDone() const = 0;
    virtual bool GetSandbox() const = 0;
    virtual bool GetCombatProcedure() const = 0;
    virtual bool IsForceGreet() const = 0;
    virtual bool GetAllowPreferredSpeed() const = 0;
    virtual const BGSPackageFlagOverrides * GetFlagOverrides() const = 0;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides *) = 0;
    virtual void SetParameterListToPointerMode(const BGSPackageDataList &, bool) = 0;
    virtual const BSFixedString & QType() const = 0;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext &) const = 0;
#endif
    IProcedure() {}
};
