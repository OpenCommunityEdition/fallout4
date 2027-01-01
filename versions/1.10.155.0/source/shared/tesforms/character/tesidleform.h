#pragma once
#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"

class NiFormArray;
class TESFile;
class TESIdleForm;
class TESObjectREFR;
struct ConditionCheckParams;
struct IDLE_REPLAY_DELAY;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class BSTSmallArray;
template <class T, int U> class DynamicMemoryManagementPol;

struct IDLE_REPLAY_DELAY {
    const TESIdleForm * pIdleForm;  // 0x0
    float fDelay;  // 0x8
};

struct IDLE_PARENT_IDS {
    unsigned int iparentID;  // 0x0
    unsigned int iprevID;  // 0x4
};

struct IDLE_DATA {
    unsigned char cLoopMin;  // 0x0
    unsigned char cLoopMax;  // 0x1
    unsigned char cFlags;  // 0x2
    unsigned short sReplayDelay;  // 0x4
};

class TESIdleForm : public TESForm {
public:
    TESIdleForm();
    virtual ~TESIdleForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> * apCopyMap);
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool InitParents(bool abForcePrevOnNext);
    void FixNextIdles(NiFormArray * apArray);
    bool CheckParents(NiFormArray * apParentArray);
    TESCondition * GetConditions();
    const TESCondition * GetConditionsConst() const;
    TESIdleForm * GetParentIdle() const;
    void SetParentIdle(TESIdleForm * apIdle);
    TESIdleForm * GetPrevIdle();
    void SetPrevIdle(TESIdleForm * apIdle);
    NiFormArray * GetChildArray();
    NiFormArray * CreateChildArray();
    bool GetFlag(unsigned int aiFlag);
    void SetFlag(unsigned int aiFlag, bool abVal);
    bool GetLooseIdle();
    void SetLooseIdle(bool abVal);
    bool GetNoAttacking();
    void SetNoAttacking(bool);
    bool GetSequence();
    void SetSequence(bool);
    bool GetBlocking();
    void SetBlocking(bool);
    const BSFixedString & QBehaviorGraphName() const;
    void SetBehaviorGraphName(const char *);
    const BSFixedString & QAnimEventName() const;
    const char * GetAnimEventNameString() const;
    void SetAnimEventName(const char * apName);
    const BSFixedString & QAnimFileName() const;
    const char * GetAnimFileNameString() const;
    void SetAnimFileName(const char * apName);
    unsigned char GetLoopMin() const;
    unsigned char GetLoopMax() const;
    unsigned char GetLoops() const;
    unsigned short GetReplayDelay() const;
    void SetLoopMin(unsigned char);
    void SetLoopMax(unsigned char);
    void SetReplayDelay(unsigned short);
    bool CheckIdleEvent() const;
    TESIdleForm * GetIdleToPlay(ConditionCheckParams & arParamData, BSTSmallArray<IDLE_REPLAY_DELAY, 1> * apReplayDelayA);
    TESIdleForm * GetChildIdleToPlay(ConditionCheckParams & arParamData, BSTSmallArray<IDLE_REPLAY_DELAY, 1> * apReplayDelayA);
    bool CheckConditions(TESObjectREFR * apActionRef, TESObjectREFR * apTargetRef, bool abRecurseUp) const;
    unsigned int GetChildCount() const;
    const TESIdleForm * GetChildByIndex(unsigned int auiIndex) const;
    TESIdleForm * GetChildByIndex(unsigned int auiIndex);
    unsigned int GetIndexForChild(TESIdleForm * apChild);
    void InsertChildAtIndex(unsigned int aiIndex, TESIdleForm * apNewChild);
    void InsertChildAfterIdle(TESIdleForm * apPrevIdle, TESIdleForm * apNewChild);
    void RemoveChildAtIndex(unsigned int aiIndex);
    void RemoveChild(TESIdleForm * apChild);
    bool ContainsChild(TESIdleForm * apChild);
    void DetachFromParent();
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char * GetFormEditorID() const;
    virtual bool SetFormEditorID(const char *);
protected:
    NiFormArray * GetIdleArray();
public:
    static const unsigned int uiTypeID;
protected:
    TESCondition Conditions;  // 0x20
    IDLE_DATA data;  // 0x28
    NiFormArray * pChildIdles;  // 0x30
    TESIdleForm * pParentIdle;  // 0x38
    TESIdleForm * pPrevIdle;  // 0x40
    BSFixedString BehaviorGraphName;  // 0x48
    BSFixedString AnimEventName;  // 0x50
    BSFixedString AnimFileName;  // 0x58
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 0x60
};
