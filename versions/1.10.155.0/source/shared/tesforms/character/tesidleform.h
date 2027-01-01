#pragma once
#include "shared/misc/niformarray.h"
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
    const TESIdleForm *pIdleForm;
    float fDelay;
};

struct IDLE_PARENT_IDS {
    unsigned int iparentID;
    unsigned int iprevID;
};

struct IDLE_DATA {
    unsigned char cLoopMin;
    unsigned char cLoopMax;
    unsigned char cFlags;
    unsigned short sReplayDelay;
};

class TESIdleForm : public TESForm {
public:
    TESIdleForm();
    virtual ~TESIdleForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual TESForm *CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> *apCopyMap);
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    bool InitParents(bool abForcePrevOnNext);
    void FixNextIdles(NiFormArray *apArray);
    bool CheckParents(NiFormArray *apParentArray);
    TESCondition *GetConditions() { return &Conditions; }
    const TESCondition *GetConditionsConst() const { return &Conditions; }
    TESIdleForm *GetParentIdle() const { return pParentIdle; }
    void SetParentIdle(TESIdleForm *apIdle) { pParentIdle = apIdle; }
    TESIdleForm *GetPrevIdle() { return pPrevIdle; }
    void SetPrevIdle(TESIdleForm *apIdle) { pPrevIdle = apIdle; }
    NiFormArray *GetChildArray() { return pChildIdles; }
    NiFormArray *CreateChildArray() { return pChildIdles ? pChildIdles : pChildIdles = new NiFormArray; }
    bool GetFlag(unsigned int aiFlag) { return (data.cFlags & aiFlag) != 0; }
    void SetFlag(unsigned int aiFlag, bool abVal) {
        if (abVal)
            data.cFlags |= aiFlag;
        else
            data.cFlags &= ~aiFlag;
    }
    bool GetLooseIdle() { return data.cFlags & 1; }
    void SetLooseIdle(bool abVal) {
        if (abVal)
            data.cFlags |= 0x1;
        else
            data.cFlags &= ~0x1;
    }
    bool GetNoAttacking();
    void SetNoAttacking(bool);
    bool GetSequence() { return (data.cFlags >> 1) & 1; }
    void SetSequence(bool);
    bool GetBlocking() { return (data.cFlags >> 3) & 1; }
    void SetBlocking(bool);
    const BSFixedString &QBehaviorGraphName() const { return BehaviorGraphName; }
    void SetBehaviorGraphName(const char *);
    const BSFixedString &QAnimEventName() const { return AnimEventName; }
    const char *GetAnimEventNameString() const {
        const char *pname = AnimEventName.QString();
        return pname ? pname : "";
    }
    void SetAnimEventName(const char *apName) { AnimEventName = BSFixedString(apName); }
    const BSFixedString &QAnimFileName() const { return AnimFileName; }
    const char *GetAnimFileNameString() const;
    void SetAnimFileName(const char *apName) { AnimFileName = BSFixedString(apName); }
    unsigned char GetLoopMin() const;
    unsigned char GetLoopMax() const;
    unsigned char GetLoops() const;
    unsigned short GetReplayDelay() const { return data.sReplayDelay; }
    void SetLoopMin(unsigned char);
    void SetLoopMax(unsigned char);
    void SetReplayDelay(unsigned short);
    bool CheckIdleEvent() const;
    TESIdleForm *GetIdleToPlay(ConditionCheckParams &arParamData, BSTSmallArray<IDLE_REPLAY_DELAY, 1> *apReplayDelayA);
    TESIdleForm *GetChildIdleToPlay(ConditionCheckParams &arParamData, BSTSmallArray<IDLE_REPLAY_DELAY, 1> *apReplayDelayA);
    bool CheckConditions(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, bool abRecurseUp) const;
    unsigned int GetChildCount() const;
    const TESIdleForm *GetChildByIndex(unsigned int auiIndex) const;
    TESIdleForm *GetChildByIndex(unsigned int auiIndex);
    unsigned int GetIndexForChild(TESIdleForm *apChild);
    void InsertChildAtIndex(unsigned int aiIndex, TESIdleForm *apNewChild);
    void InsertChildAfterIdle(TESIdleForm *apPrevIdle, TESIdleForm *apNewChild);
    void RemoveChildAtIndex(unsigned int aiIndex);
    void RemoveChild(TESIdleForm *apChild);
    bool ContainsChild(TESIdleForm *apChild);
    void DetachFromParent();
#ifndef BETAVERSION
    virtual unsigned int GetFormEditorIDLength() const { return cFormEditorID.QLength(); }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString() ? cFormEditorID.QString() : ""; }
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
protected:
    NiFormArray *GetIdleArray();
public:
    // This idle and all those under it.
    template <class Functor>
    void ForEachIdle(Functor &arFunc) const {
        BSContainer::ForEachResult eretval = arFunc(this);
        if (eretval == BSContainer::Continue && pChildIdles) {
            for (unsigned int uiindex = 0; uiindex < pChildIdles->GetSize(); ++uiindex) {
                const TESIdleForm *pchild = static_cast<const TESIdleForm *>(pChildIdles->GetAt(uiindex));
                if (pchild)
                    pchild->ForEachIdle(arFunc);
            }
        }
    }
public:
    static const unsigned int uiTypeID = IDLE_ID;
protected:
    TESCondition Conditions;
    IDLE_DATA data;
    NiFormArray *pChildIdles;
    TESIdleForm *pParentIdle;
    TESIdleForm *pPrevIdle;
    BSFixedString BehaviorGraphName;
    BSFixedString AnimEventName;
    BSFixedString AnimFileName;
#ifndef BETAVERSION
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
#endif
};
