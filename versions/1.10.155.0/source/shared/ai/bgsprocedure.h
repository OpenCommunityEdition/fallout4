#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\ai\\BGSProcedure.h"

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
    BGSPackageFlagOverrides()
        : iPackageFlagsOverrideToTrue(0), iPackageFlagsOverrideToFalse(0), iInterruptFlagsOverrideToTrue(0),
          iInterruptFlagsOverrideToFalse(0), ucPreferredSpeed(0) {}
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
        ParameterArray() : bPointerMode(false) {}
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
    virtual bool GetMentalOnly() const { return false; }
    virtual bool CanHaveFlagOverrides() const { return true; }
    virtual void SetSuccessCompletesPackage(bool abVal) {
        if (abVal)
            uiFlags |= PROC_SUCCESSCOMPLETESPACKAGE;
        else
            uiFlags &= ~PROC_SUCCESSCOMPLETESPACKAGE;
    }
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase() { delete pFlagOverrides; }
    virtual void Load(TESFile * apFile);
    virtual void InitItem(TESForm *);
    virtual void SetParameterListToPointerMode(const BGSPackageDataList & aPackageDataList, bool bmode);
    virtual bool Validate(BGSProcessContext & arContext) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual void InitExecState(BGSProcessContext &) const {}
    virtual void InitActorLocation(BGSProcessContext &arProcessContext, BGSVisitProceduresInitActorLocation &arVisitProceduresInitActorLocation) const {
        InitExecState(arProcessContext);
    }
    virtual void InitActorAnimPose(BGSProcessContext &) const {}
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext &) const {
        return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle<21, 5>::hNull);
    }
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *GetEscortTargets(BGSProcessContext &) const {
        return 0;
    }
    virtual bool CheckGuardWarnTargets(BGSProcessContext &, BGSListForm &) const { return false; }
    virtual bool GetWarningToLeave(BGSProcessContext &) const { return false; }
    virtual void Process(BGSProcessContext &) const = 0;
    virtual bool GetCanSucceed() const { return true; }
    virtual bool GetSuccessCompletesPackage() const { return uiFlags & 1; }
    virtual bool GetContinueWhenDone() const { return false; }
    virtual bool GetSandbox() const { return false; }
    virtual bool GetCombatProcedure() const { return false; }
    virtual bool IsForceGreet() const { return false; }
    virtual bool GetAllowPreferredSpeed() const { return true; }
    IPackageDataAIWorldLocationHandle * AllocateLocation(BGSProcessContext & arContext, unsigned int aiParamIndex, const IAIWorldLocation *& arpLocation) const;
    virtual const BGSPackageFlagOverrides *GetFlagOverrides() const { return pFlagOverrides; }
    virtual void SetFlagOverrides(BGSPackageFlagOverrides * apOverrides);
    BGSProcedureBase::ParameterArray &QParameters() { return Parameters; }
    unsigned int QNumParamsProvided() const;
    static bool MountOrDismountHorse(BGSProcessContext & arContext, bool abMount);

    template <class DataType>
    DataType *GetParam(BGSProcessContext &arContext, unsigned int auiParamIndex) const {
        return BSBetaDyncast<DataType *>(Parameters.GetParam(auiParamIndex, arContext.QPackageData()));
    }

    // The value of a parameter, or a default if the package has none.
    template <class DataType, class ValueType>
    ValueType GetParam(BGSProcessContext &arContext, unsigned int auiParamIndex, ValueType aDefault) const {
        DataType *pdata = GetParam<DataType>(arContext, auiParamIndex);
        return pdata ? pdata->QData() : aDefault;
    }

protected:
    BGSProcedureBase::ParameterArray Parameters;  // 0x8
    unsigned int uiFlags;  // 0x28
    BGSPackageFlagOverrides * pFlagOverrides;  // 0x30
};

template <class T, const BGSProcedureParamInfo *ParamTypes>
class BGSProcedureTyped : public T {
    virtual const BSFixedString &QExpectedParamTypeName(unsigned int iparamIndex) const;
public:
    virtual const BSFixedString &QType() const { return ProcedureTypeName; }
    static const BSFixedString &QTypeS() { return ProcedureTypeName; }
    virtual unsigned int GetNumParamsExpected() const = 0;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
private:
    virtual const IPackageDataTypeCheck &QExpectedParamType(unsigned int iparamIndex) const;
    virtual const char *QExpectedParamName(unsigned int iparamIndex) const;
    virtual bool GetParamRequired(unsigned int iparamIndex) const;
protected:
    static BSFixedString ProcedureTypeName;
};

template <class T, const BGSProcedureParamInfo *ParamTypes>
const IPackageDataTypeCheck &BGSProcedureTyped<T, ParamTypes>::QExpectedParamType(unsigned int iparamIndex) const {
    BSASSERT(337, iparamIndex < GetNumParamsExpected(), "BGSProcedureTyped<?>::QExpectedParamType() index out of range");
    return *ParamTypes[iparamIndex].pTypeCheck;
}

template <class T, const BGSProcedureParamInfo *ParamTypes>
const char *BGSProcedureTyped<T, ParamTypes>::QExpectedParamName(unsigned int iparamIndex) const {
    BSASSERT(343, iparamIndex < GetNumParamsExpected(), "BGSProcedureTyped<?>::QExpectedParamName() index out of range");
    return ParamTypes[iparamIndex].pParamName;
}

template <class T, const BGSProcedureParamInfo *ParamTypes>
const BSFixedString &BGSProcedureTyped<T, ParamTypes>::QExpectedParamTypeName(unsigned int iparamIndex) const {
    BSASSERT(349, iparamIndex < GetNumParamsExpected(), "BGSProcedureTyped<?>::QExpectedParamTypeName() index out of range");
    return ParamTypes[iparamIndex].pTypeCheck->GetTypeName();
}

template <class T, const BGSProcedureParamInfo *ParamTypes>
bool BGSProcedureTyped<T, ParamTypes>::GetParamRequired(unsigned int iparamIndex) const {
    BSASSERT(355, iparamIndex < GetNumParamsExpected(), "BGSProcedureTyped<?>::GetParamRequired() index out of range");
    return ParamTypes[iparamIndex].bRequired;
}

template <class T, const BGSProcedureParamInfo *ParamTypes>
BSFixedString BGSProcedureTyped<T, ParamTypes>::ProcedureTypeName;

class BGSProcedureDoneExecState : public BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState> {
    virtual ~BGSProcedureDoneExecState() {}
    virtual void CleanUp(BGSProcedureCleanUpContext &) {}
    virtual void RecycleChildren() {}
};

extern const BGSProcedureParamInfo kProcedureDoneParamTypes[];

class BGSProcedureDone : public BGSProcedureTyped<BGSProcedureBase, kProcedureDoneParamTypes> {
public:
    BGSProcedureDone() {}
    virtual ~BGSProcedureDone() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};
