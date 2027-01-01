#pragma once
#include "bscore/bstarray.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iprocedure.h"

class Actor;
class BGSListForm;
class BGSPackageDataList;
class BGSPackageFlagOverrides;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureDoneExecState;
class BGSProcessContext;
class BGSVisitProceduresInitActorLocation;
class BSFixedString;
class BSTArrayHeapAllocator;
class IAIWorldLocation;
class IPackageData;
class IPackageDataAIWorldLocationHandle;
class IPackageDataTypeCheck;
class IProcedureTreeExecState;
class TESFile;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class BGSPackageFlagOverrides {
public:
    struct PACKAGE_FLAG_OVERRIDE_DATA {
        unsigned int iPackageFlagsOverrideToTrue;  // 0x0
        unsigned int iPackageFlagsOverrideToFalse;  // 0x4
        unsigned short iInterruptFlagsOverrideToTrue;  // 0x8
        unsigned short iInterruptFlagsOverrideToFalse;  // 0xa
    };
    struct PACKAGE_FLAG_OVERRIDE_DATA2 {
        unsigned int iPackageFlagsOverrideToTrue;  // 0x0
        unsigned int iPackageFlagsOverrideToFalse;  // 0x4
        unsigned short iInterruptFlagsOverrideToTrue;  // 0x8
        unsigned short iInterruptFlagsOverrideToFalse;  // 0xa
        unsigned char ucPreferredSpeed;  // 0xc
    };
    BGSPackageFlagOverrides();
    void Load(TESFile * apFile);
    void Load_DEPRECATED(TESFile * apFile);
    unsigned int iPackageFlagsOverrideToTrue;  // 0x0
    unsigned int iPackageFlagsOverrideToFalse;  // 0x4
    unsigned short iInterruptFlagsOverrideToTrue;  // 0x8
    unsigned short iInterruptFlagsOverrideToFalse;  // 0xa
    unsigned char ucPreferredSpeed;  // 0xc
};

class BGSProcedureBase : public IProcedure {
public:
    class ParameterArray {
    public:
        union Parameter {
            union {
                unsigned char ucUID;  // 0x0
                IPackageData * pPointer;  // 0x0
            };
        };
        struct PROCEDURE_PARAMETER_DATA_OLD {
            unsigned int iParamIndex;  // 0x0
        };
        struct PROCEDURE_PARAMETER_DATA {
            unsigned char ucUID;  // 0x0
        };
        ParameterArray();
        void Copy(const BGSProcedureBase::ParameterArray & apSource);
        bool Compare(const BGSProcedureBase::ParameterArray & apCompare) const;
        unsigned int QNumParams() const;
        IPackageData * GetParam(unsigned int aiIndex, BGSPackageDataList & aPackageDataList) const;
        const IPackageData * GetParam(unsigned int aiIndex, const BGSPackageDataList & aPackageDataList) const;
        void Load(TESFile * apFile, unsigned int aiNumParams);
        void SetPointerMode(const BGSPackageDataList & aPackageDataList);
        void SetIndexMode(const BGSPackageDataList & aPackageDataList);
        void PresizeAndNull(unsigned int aiSize);
        void SetParam(unsigned int aiIndex, IPackageData * apData);
        void SetParamByUID(unsigned int aiIndex, unsigned char aucUID);
    private:
        BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator> ParametersA;  // 0x0
        bool bPointerMode;  // 0x18
    };
    enum Flags {
        PROC_SUCCESSCOMPLETESPACKAGE = 1,
    };
    virtual bool GetMentalOnly() const;
    virtual bool CanHaveFlagOverrides() const;
    virtual void SetSuccessCompletesPackage(bool abVal);
    BGSProcedureBase();
    virtual ~BGSProcedureBase();
    virtual void Load(TESFile * apFile);
    virtual void InitItem(TESForm *);
    virtual void SetParameterListToPointerMode(const BGSPackageDataList & aPackageDataList, bool bmode);
    virtual bool Validate(BGSProcessContext & arContext) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual void InitExecState(BGSProcessContext &) const;
    virtual void InitActorLocation(BGSProcessContext &, BGSVisitProceduresInitActorLocation &) const;
    virtual void InitActorAnimPose(BGSProcessContext &) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext &) const;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * GetEscortTargets(BGSProcessContext &) const;
    virtual bool CheckGuardWarnTargets(BGSProcessContext &, BGSListForm &) const;
    virtual bool GetWarningToLeave(BGSProcessContext &) const;
    virtual void Process(BGSProcessContext &) const = 0;
    virtual bool GetCanSucceed() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetContinueWhenDone() const;
    virtual bool GetSandbox() const;
    virtual bool GetCombatProcedure() const;
    virtual bool IsForceGreet() const;
    virtual bool GetAllowPreferredSpeed() const;
    IPackageDataAIWorldLocationHandle * AllocateLocation(BGSProcessContext & arContext, unsigned int aiParamIndex, const IAIWorldLocation *& arpLocation) const;
    virtual const BGSPackageFlagOverrides * GetFlagOverrides() const;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides * apOverrides);
    BGSProcedureBase::ParameterArray & QParameters();
    unsigned int QNumParamsProvided() const;
    static bool MountOrDismountHorse(BGSProcessContext & arContext, bool abMount);
protected:
    BGSProcedureBase::ParameterArray Parameters;  // 0x8
    unsigned int uiFlags;  // 0x28
    BGSPackageFlagOverrides * pFlagOverrides;  // 0x30
};

template <class T, class U>
class BGSProcedureTyped : public BGSProcedureBase {
    virtual const BSFixedString & QExpectedParamTypeName(unsigned int iparamIndex) const;
public:
    virtual const BSFixedString & QType() const;
    static const BSFixedString & QTypeS();
    virtual unsigned int GetNumParamsExpected() const = 0;
private:
    virtual const IPackageDataTypeCheck & QExpectedParamType(unsigned int iparamIndex) const;
    virtual const char * QExpectedParamName(unsigned int iparamIndex) const;
    virtual bool GetParamRequired(unsigned int iparamIndex) const;
protected:
    static BSFixedString ProcedureTypeName;
};

class BGSProcedureDoneExecState : public BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState> {
    virtual ~BGSProcedureDoneExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext &);
    virtual void RecycleChildren();
};

class BGSProcedureDone : public BGSProcedureTyped<BGSProcedureBase, &kProcedureDoneParamTypes> {
public:
    BGSProcedureDone();
    virtual ~BGSProcedureDone();
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};
