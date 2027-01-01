#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class ActorMediator;
class BGSActionData;
struct BSAnimationGraphEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class ActorMediator : public BSTSingletonSDM<ActorMediator, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<BSAnimationGraphEvent> {
public:
    ActorMediator();
    virtual ~ActorMediator();
    bool DoAction(BGSActionData & arData);
    void SetEventCallback(BSEventNotifyControl (*apCallback)(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *)) {
        pCallback = apCallback;
    }
    static void InitEventTraceActorID();
    static void SetEventTraceActorID(unsigned int auiActorID);
private:
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent & arEvent, BSTEventSource<BSAnimationGraphEvent> * apSource);
    bool DoActionGetEvent(BGSActionData & arData);
    bool DoActionRunEvent(BGSActionData & arData);
    BSEventNotifyControl (*pCallback)(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);  // 0x10
};
