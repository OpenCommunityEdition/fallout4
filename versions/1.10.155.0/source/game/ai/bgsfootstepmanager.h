#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class BGSFootstepManager;
class BSFixedString;
struct BGSFootstepEvent;
struct BSAnimationGraphEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace MainStatus { struct StageEvent; }

class BGSFootstepManager : public BSTEventSource<BGSFootstepEvent>, public BSTEventSink<MainStatus::StageEvent>, public BSTSingletonSDM<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer> {
public:
    BGSFootstepManager();
    virtual ~BGSFootstepManager();
    virtual BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent & arEvent, BSTEventSource<MainStatus::StageEvent> * apSource);
    bool IsFootstepEvent(const BSAnimationGraphEvent & arEvtC) const;
    bool IsValidMidairFootstep(const BSFixedString & arTag) const;
};
