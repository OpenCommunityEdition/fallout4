#pragma once
#include <string>
#include "bscompanion/bscompanionautodiscover.h"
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

// The server of the companion app. It has a thread to listen, one to receive and one to send.
template <class T>
class BSCompanionService : public BSTSingletonSDM<T, ::BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<OnCompanionDisconnected::Event> {
protected:
    virtual void OnConnected() { BSCompanionAutodiscover::SetIsBusy(true); }
    virtual void OnDisconnected() { BSCompanionAutodiscover::SetIsBusy(false); }
    virtual void OnClientStarted() {}

public:
    static void InitSDM();
    static void KillSDM();

    BSCompanionService();
    virtual ~BSCompanionService() {}

    void Initialize();
    void Shutdown();
    void CloseConnections();

protected:
    void Accept();
    bool IsConnected() const { return pConnection && !bShouldCleanConnection; }
    virtual BSEventNotifyControl ProcessEvent(const OnCompanionDisconnected::Event &arEvent, BSTEventSource<OnCompanionDisconnected::Event> *apSrc);

private:
    static unsigned int ServiceThreadFunc(void *apService);
    static unsigned int ReceiveThreadFunc(void *apService);
    static unsigned int SendThreadFunc(void *apService);
    bool ProcessConnection(BSCompanionConnection *apConnection);

protected:
    BSSpinLock ConnectionLock;
    BSCompanionConnection *pConnection;
    std::string Settings;

private:
    BSCompanionIListener *pListener;
    BSCompanionThread ServiceThread;
    volatile bool bShouldRun;
    BSCompanionThread ReceiveThread;
    BSSemaphore ReceiveStartSemaphore;
    BSSemaphore ReceiveEndSemaphore;
    BSCompanionThread SendThread;
    BSSemaphore SendStartSemaphore;
    BSSemaphore SendEndSemaphore;
    volatile bool bShouldCleanConnection;
};

#include "bscompanion/bscompanionservice.inl"
