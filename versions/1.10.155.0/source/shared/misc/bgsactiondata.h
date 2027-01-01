#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class ActionInput;
class ActionOutput;
class ActionQueue;
class ActorState;
class BGSAction;
class BGSActionData;
class BGSAnimationSequencer;
class TESIdleForm;
class TESObjectREFR;

class ActionInput {
public:
    enum ACTIONPRIORITY {
        AP_IMPERATIVE,
        AP_QUEUE,
        AP_TRY,
    };
    struct Data {
        Data(float abData) : fData(abData) {}
        Data(unsigned int abData) : uiData(abData) {}
        Data(int abData) : iData(abData) {}
        Data(bool abData) : uiData(abData) {}
        union {
            float fData;  // 0x0
            int iData;  // 0x0
            unsigned int uiData;  // 0x0
        };
    };
    virtual ~ActionInput();
    virtual ActorState * GetActorState() const;
    virtual ActionQueue * GetActionQueue() const;
    virtual BGSAnimationSequencer * GetAnimationSequencer() const;
    void SetRef(TESObjectREFR * apRef);
    const NiPointer<TESObjectREFR> & QRef() const;
    void SetTargetRef(TESObjectREFR * apRef);
    const NiPointer<TESObjectREFR> & QTargetRef() const;
    void SetAction(BGSAction * apAction);
    BGSAction * QAction() const;
    void SetPriority(ActionInput::ACTIONPRIORITY aePriority);
    ActionInput::ACTIONPRIORITY QPriority() const;
    void SetActionData(const ActionInput::Data & arActionData);
    const ActionInput::Data & QActionData() const;
protected:
    ActionInput(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR * apRef, BGSAction * apAction, TESObjectREFR * apTargetRef, ActionInput::Data aActionData);
    void CopyTo(ActionInput & arDest) const;
private:
    NiPointer<TESObjectREFR> spRef;  // 0x8
    NiPointer<TESObjectREFR> spTargetRef;  // 0x10
    BGSAction * pAction;  // 0x18
    ActionInput::ACTIONPRIORITY ePriority;  // 0x20
    ActionInput::Data ActionData;  // 0x24
};

class ActionOutput {
public:
    enum ACTION_RESULTS {
        AR_NOT_ALLOWED = -1,
    };
    void SetAnimEvent(const BSFixedString & arAnimEvent);
    const BSFixedString & QAnimEvent() const;
    void SetTargetAnimEvent(const BSFixedString & arTargetAnimEvt);
    const BSFixedString & QTargetAnimEvent() const;
    void ClearAnimEvent();
    void SetResult(int aiInt);
    int QResult() const;
    bool IsSequence() const;
    TESIdleForm * QSequence() const;
    unsigned int QSequenceIndex() const;
    unsigned int NextSequenceIndex();
    void SetAnimObjIdle(const TESIdleForm * apIdle);
    const TESIdleForm * QAnimObjIdle() const;
protected:
    ActionOutput();
    void SetSequence(TESIdleForm * apSeq, unsigned int auiIndex);
    void CopyTo(ActionOutput & arDest) const;
private:
    BSFixedString AnimEvent;  // 0x0
    BSFixedString TargetAnimEvent;  // 0x8
    int iResult;  // 0x10
    TESIdleForm * pSequence;  // 0x18
    const TESIdleForm * pAnimObjIdle;  // 0x20
    unsigned int uiSequenceIndex;  // 0x28
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    enum ACTION_DATA_FLAGS {
        ADF_NONE,
        ADF_GET,
        ADF_RUN,
        ADF_GETRUN_MASK,
    };
    virtual BGSActionData * CreateCopy() const;
    virtual bool DoIt();
    virtual ~BGSActionData();
protected:
    BGSActionData();
public:
    BGSActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR * apRef, BGSAction * apAction, TESObjectREFR * apTargetRef, ActionInput::Data aActionData);
    void CopyTo(BGSActionData & arDest) const;
    bool QOnlyGet();
    bool QOnlyRun();
    void OnlyGet();
    void OnlyRun();
    void ClearGetRun();
protected:
    unsigned int uiFlags;  // 0x58
};
