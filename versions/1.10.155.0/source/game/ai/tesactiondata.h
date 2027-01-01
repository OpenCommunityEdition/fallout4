#pragma once
#include "shared/misc/bgsactiondata.h"

class ActionQueue;
class ActorState;
class BGSAction;
class BGSAnimationSequencer;
class TESObjectREFR;

class TESActionData : public BGSActionData {
protected:
    TESActionData() {}
public:
    TESActionData(ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR *apRef, BGSAction *apAction, TESObjectREFR *apTargetRef = nullptr, ActionInput::Data aActionData = 0.0f)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aActionData) {}
    virtual BGSActionData * CreateCopy() const;
    virtual ActorState * GetActorState() const;
    virtual ActionQueue * GetActionQueue() const;
    virtual BGSAnimationSequencer * GetAnimationSequencer() const;
    virtual bool DoIt();
protected:
    void CopyTo(BGSActionData &arDest) const { BGSActionData::CopyTo(arDest); }
};
