#pragma once
#include "bscompanion/bscompanionthread.h"
#include "bscore/bssemaphore.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"

class BSCompanionConnection;
class BSCompanionIListener;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace OnCompanionDisconnected { struct Event; }

template <class T>
class BSCompanionService : public BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<OnCompanionDisconnected::Event> {
    // TODO OnConnected: DEPENDENT OnConnected()
    // TODO OnDisconnected: DEPENDENT OnDisconnected()
    // TODO OnClientStarted: DEPENDENT OnClientStarted()
    // TODO InitSDM: DEPENDENT InitSDM()
    // TODO KillSDM: DEPENDENT KillSDM()
    // TODO BSCompanionService: DEPENDENT BSCompanionService()
    // TODO ~BSCompanionService: DEPENDENT ~BSCompanionService()
    // TODO Initialize: DEPENDENT Initialize()
    // TODO Shutdown: DEPENDENT Shutdown()
    // TODO CloseConnections: DEPENDENT CloseConnections()
    // TODO Accept: DEPENDENT Accept()
    // TODO IsConnected: DEPENDENT IsConnected()
protected:
    virtual BSEventNotifyControl ProcessEvent(const OnCompanionDisconnected::Event & arEvent, BSTEventSource<OnCompanionDisconnected::Event> * apSrc);
    // TODO ServiceThreadFunc: DEPENDENT ServiceThreadFunc(DEPENDENT *)
    // TODO ReceiveThreadFunc: DEPENDENT ReceiveThreadFunc(DEPENDENT *)
    // TODO SendThreadFunc: DEPENDENT SendThreadFunc(DEPENDENT *)
    // TODO ProcessConnection: DEPENDENT ProcessConnection(BSCompanionConnection *)
    // TODO Settings: its type differs between instantiations, such as ?
    // TODO bShouldRun: its type differs between instantiations, such as bool
    // TODO bShouldCleanConnection: its type differs between instantiations, such as ?
    BSSpinLock ConnectionLock;
    BSCompanionConnection * pConnection;
private:
    BSCompanionIListener * pListener;
    BSCompanionThread ServiceThread;
    BSCompanionThread ReceiveThread;
    BSSemaphore ReceiveStartSemaphore;
    BSSemaphore ReceiveEndSemaphore;
    BSCompanionThread SendThread;
    BSSemaphore SendStartSemaphore;
    BSSemaphore SendEndSemaphore;
};
