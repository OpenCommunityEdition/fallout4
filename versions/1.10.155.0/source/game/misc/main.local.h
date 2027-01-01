#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bseventflags.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/processlists.h"
#include "game/interface/uimessagedata.h"
#include "shared/speedtree/bstreemanager.h"

class Actor;
class MovementControllerNPC;
class NiCamera;
class TESForm;
class TESWorldSpace;
struct PositionPlayerEvent;
struct TESOpenCloseEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
template <class T, class U> class BSPointerHandle;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace MainStatus { struct StageEvent; }

namespace `anonymous-namespace' {

class MainCullingCamera : public BSTreeManager::IQueryCullingCamera, public BSTSingletonSDM<MainCullingCamera, BSTSingletonSDMOpStaticBuffer> {
    MainCullingCamera(const `anonymous-namespace'::MainCullingCamera &);
public:
    MainCullingCamera();
    virtual NiCamera * GetCamera() const;
private:
    const `anonymous-namespace'::MainCullingCamera & operator=(const `anonymous-namespace'::MainCullingCamera &);
};

struct StageEventSource : public BSTEventSource<MainStatus::StageEvent>, public BSTSingletonImplicit<StageEventSource> {
};

class VMInitThread : public BSThread {
public:
    VMInitThread();
    virtual unsigned int ThreadProc();
    static bool WaitEnd();
    static void Start();
private:
    static `anonymous-namespace'::VMInitThread * pInstance;
    BSEventFlag WorkDoneEvent;  // 0x50
};

class InitGameDataThread : public BSThread {
public:
    InitGameDataThread();
    virtual unsigned int ThreadProc();
    static bool WaitFinished();
    static bool IsActive();
    static void Start();
private:
    static `anonymous-namespace'::InitGameDataThread * pInstance;
    BSEventFlag WorkDone;  // 0x50
};

}  // namespace `anonymous-namespace'

class MovementAvoidBoxEventAdapter : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
};

class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>, public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStopEvent &, BSTEventSource<TESWaitStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStartEvent &, BSTEventSource<TESWaitStartEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent &, BSTEventSource<TESSleepStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent &, BSTEventSource<TESSleepStartEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
};

class CharacterCollisionMessagePlayerAdapter : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
};

class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    struct SwitchToLoadedSetControllerFunctor {
        virtual bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    };
    struct SwitchToUnloadedSetControllerFunctor : public IMovementControllerNPCFunctor {
        virtual ~SwitchToUnloadedSetControllerFunctor();
        virtual BSContainer::ForEachResult operator()(MovementControllerNPC & arController);
    };
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStopEvent &, BSTEventSource<TESWaitStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStartEvent &, BSTEventSource<TESWaitStartEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent &, BSTEventSource<TESSleepStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent &, BSTEventSource<TESSleepStartEvent> *);
private:
    void SwitchToLoadedSet();
    void SwitchToUnloadedSet();
};

class DoorObstacleAdapter : public BSTEventSink<TESOpenCloseEvent> {
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent &, BSTEventSource<TESOpenCloseEvent> *);
};

class InitTESThread : public BSThread {
public:
    virtual unsigned int ThreadProc();
    void WaitFinished();
};

namespace `anonymous-namespace' {

class MessageMenuCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

struct FindStartingWorld {
    FindStartingWorld(TESWorldSpace *, const char *);
    BSContainer::ForEachResult operator()(TESForm *);
    TESWorldSpace * pFindWorld;  // 0x0
    BSFixedString cSearchString;  // 0x8
};

}  // namespace `anonymous-namespace'
