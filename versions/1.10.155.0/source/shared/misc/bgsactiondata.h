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
    virtual ActorState *GetActorState() const { return 0; }
    virtual ActionQueue *GetActionQueue() const { return 0; }
    virtual BGSAnimationSequencer *GetAnimationSequencer() const { return 0; }
    void SetRef(TESObjectREFR * apRef);
    const NiPointer<TESObjectREFR> &QRef() const { return spRef; }
    void SetTargetRef(TESObjectREFR * apRef);
    const NiPointer<TESObjectREFR> &QTargetRef() const { return spTargetRef; }
    void SetAction(BGSAction *apAction) { pAction = apAction; }
    BGSAction *QAction() const { return pAction; }
    void SetPriority(ActionInput::ACTIONPRIORITY aePriority) { ePriority = aePriority; }
    ActionInput::ACTIONPRIORITY QPriority() const { return ePriority; }
    void SetActionData(const ActionInput::Data &arActionData) { ActionData.fData = arActionData.fData; }
    const ActionInput::Data &QActionData() const { return ActionData; }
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
    void SetAnimEvent(const BSFixedString &arAnimEvent) { AnimEvent = arAnimEvent; }
    const BSFixedString &QAnimEvent() const { return AnimEvent; }
    void SetTargetAnimEvent(const BSFixedString &arTargetAnimEvt) { TargetAnimEvent = arTargetAnimEvt; }
    const BSFixedString &QTargetAnimEvent() const { return TargetAnimEvent; }
    void ClearAnimEvent();
    void SetResult(int aiInt) { iResult = aiInt; }
    int QResult() const { return iResult; }
    bool IsSequence() const { return pSequence && iResult >= 0; }
    TESIdleForm *QSequence() const { return pSequence; }
    unsigned int QSequenceIndex() const { return uiSequenceIndex; }
    unsigned int NextSequenceIndex() { return ++uiSequenceIndex; }
    void SetAnimObjIdle(const TESIdleForm *apIdle) { pAnimObjIdle = apIdle; }
    const TESIdleForm *QAnimObjIdle() const { return pAnimObjIdle; }
protected:
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
    void SetSequence(TESIdleForm *apSeq, unsigned int auiIndex) {
        pSequence = apSeq;
        uiSequenceIndex = auiIndex;
    }
    void CopyTo(ActionOutput &arDest) const {
        arDest.SetAnimEvent(AnimEvent);
        arDest.iResult = iResult;
        arDest.SetSequence(pSequence, uiSequenceIndex);
    }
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
    virtual bool DoIt() { return false; }
    virtual ~BGSActionData() {}
protected:
    BGSActionData() : ActionInput(ActionInput::AP_IMPERATIVE, nullptr, nullptr, nullptr, 0.0f), uiFlags(0) {}
public:
    BGSActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR * apRef, BGSAction * apAction, TESObjectREFR * apTargetRef, ActionInput::Data aActionData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aActionData), uiFlags(0) {}
    void CopyTo(BGSActionData &arDest) const {
        ActionInput::CopyTo(arDest);
        ActionOutput::CopyTo(arDest);
    }
    bool QOnlyGet() { return uiFlags & 1; }
    bool QOnlyRun() { return (uiFlags >> 1) & 1; }
    void OnlyGet() { uiFlags = 1; }
    void OnlyRun() { uiFlags = 2; }
    void ClearGetRun() { uiFlags &= ~0x3; }
protected:
    unsigned int uiFlags;  // 0x58
};
