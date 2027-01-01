#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/ai/tesconditiondef.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"

class BGSKeyword;
class BGSRefAlias;
class TESConditionItem;
class TESFile;
class TESForm;
class TESGlobal;
class TESObjectREFR;
struct CONDITION_ITEM_DATA;
struct ConditionCheckParams;
struct ConditionItemObjectDesc;
struct FUNCTION_DATA;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

enum CONDITIONITEMOBJECT {
    CIO_SELF,
    CIO_TARGET,
    CIO_REF,
    CIO_COMBATTARGET,
    CIO_LINKEDREF,
    CIO_QUESTALIAS,
    CIO_PACKDATA,
    CIO_EVENTDATA,
    CIO_COMMANDTARGET,
    CIO_EVENT_CAMERA_REF,
    CIO_MY_KILLER,
    CIO_COUNT,
};

struct ConditionItemObjectDesc {
    const char * cNameA;  // 0x0
    char cAbbrev;  // 0x8
};

struct FUNCTION_DATA {
    FUNCTION_DATA(const FUNCTION_DATA &);
    FUNCTION_DATA() : iFunction(0) {
        pParam[0] = 0;
        pParam[1] = 0;
    }
    FUNCTION_DATA & operator=(const FUNCTION_DATA &);
    ~FUNCTION_DATA();
    static const unsigned int uiFunctionDataParamsC;
    unsigned short iFunction;  // 0x0
    void * pParam[2];  // 0x8
};

struct CONDITION_ITEM_DATA {
    CONDITION_ITEM_DATA() : pGlobal(0), uiDataID(-1), iFlags(0), eObject(CIO_SELF) {}
    void Copy(const CONDITION_ITEM_DATA & arCopyFrom);
    bool Compare(const CONDITION_ITEM_DATA & arCompare) const;
    CONDITIONITEMOBJECT QObject() const { return static_cast<CONDITIONITEMOBJECT>(eObject); }
    void SetObject(CONDITIONITEMOBJECT aeObj) { eObject = aeObj; }
    char QFlags() const { return iFlags; }
    void SetFlags(char aiNewFlags) { iFlags = aiNewFlags; }
    BGSKeyword * GetLinkedKeyword() const;
    union {
        TESGlobal * pGlobal;  // 0x0
        float fValue;  // 0x0
    };
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRunOnRef;  // 0x8
    unsigned int uiDataID;  // 0xc
    FUNCTION_DATA FunctionData;  // 0x10
    char iFlags;  // 0x28
protected:
    unsigned char eObject;  // 0x29
};

class TESConditionItem {
public:
    TESConditionItem();
    ~TESConditionItem();
    TESConditionItem * QNext() { return pNext; }
    const TESConditionItem *const QNext() const { return pNext; }
    TESConditionItem ** QNextAddr() { return &pNext; }
    void SetNext(TESConditionItem * apNext) { pNext = apNext; }
    void Save();
    void Load(TESFile * apFile);
    void InitItem(TESForm * apOwner);
    void Copy(const TESConditionItem * apCopy, TESForm * apOwner);
    bool Compare(const TESConditionItem * apCompare) const;
    bool GetOr() const { return (Data.iFlags & 1) ? true : false; }
    void SetOr(bool abOr) {
        if (abOr)
            Data.iFlags |= 1;
        else
            Data.iFlags &= ~1;
    }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRunOnRef() const;
    void SetRunOnRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    unsigned int GetRunOnAlias() const { return Data.QObject() == CIO_QUESTALIAS ? Data.uiDataID : 0xFFFFFFFF; }
    CONDITIONITEMOBJECT GetObjectA() const { return Data.QObject(); }
    void SetObject(CONDITIONITEMOBJECT aeCheck);
    SCRIPT_OUTPUT GetConditionFunction() const { return static_cast<SCRIPT_OUTPUT>(Data.FunctionData.iFunction); }
    void SetConditionFunction(SCRIPT_OUTPUT aiFunc) {
        memset(&Data.FunctionData, 0, sizeof(Data.FunctionData));
        Data.FunctionData.iFunction = aiFunc;
    }
    const FUNCTION_DATA & GetConditionFunctionData() const { return Data.FunctionData; }
    void SetDefaultDataForFunction(SCRIPT_OUTPUT aiFunc, TESForm * apCondOwner);
    bool HasAliasParams() const { return (Data.QFlags() & 2) != 0; }
    void SetHasAliasParams(bool abVal);
    bool HasPackDataParams() const { return (Data.QFlags() & 8) != 0; }
    void SetHasPackDataParams(bool abVal);
    bool GetSwapsSubjectAndTarget() const { return (Data.QFlags() & 0x10) != 0; }
    void SetSwapsSubjectAndTarget(bool);
    CONDITION_PARAM_TYPE GetConditionParamType() const;
    bool GetValueIsGlobal() const { return (Data.QFlags() & 4) != 0; }
    void SetValueIsGlobal(bool abIsGlobal);
    float GetComparisonValue() const;
    TESGlobal * GetComparisonValueGlobal() const;
    void SetComparisonValueFloat(float afValue);
    void SetComparisonValueGlobal(TESGlobal * apGlobal);
    ENUM_COMPARISON_CONDITION GetComparisonCondition() const {
        return static_cast<ENUM_COMPARISON_CONDITION>(static_cast<unsigned char>(Data.QFlags()) >> 5);
    }
    void SetComparisonCondition(ENUM_COMPARISON_CONDITION aiCond);
    bool IsTrue(float aParamData) const;
    bool IsTrue(ConditionCheckParams & aParamData) const;
    bool IsTrue(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef) const;
    bool IsTrue(TESObjectREFR *, TESObjectREFR *, BGSRefAlias *) const;
    FUNCTION_DATA * GetConditionFunctionDataWritable();
protected:
    const CONDITION_ITEM_DATA * GetData() const { return &Data; }
public:
    static ConditionItemObjectDesc ObjectDescA[11];
private:
    TESConditionItem * pNext;  // 0x0
    CONDITION_ITEM_DATA Data;  // 0x8
};
