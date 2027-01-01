#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class BSPathingLocation;
struct CheckQuestTargetPath;
struct TESActivateEvent;

struct CheckQuestTargetPath : public BSTEventSink<TESActivateEvent>, public BSTSingletonImplicit<CheckQuestTargetPath> {
    CheckQuestTargetPath();
    virtual ~CheckQuestTargetPath();
    virtual BSEventNotifyControl ProcessEvent(const TESActivateEvent &, BSTEventSource<TESActivateEvent> *);
    void ComparePlayerPathAgainstQuestTargetPath(bool abIgnoreLocks);
    void SetStart(const BSPathingLocation &arStartLocation);
    void SetEnd(const BSPathingLocation &arEndLocation);
};
