#pragma once
#include "bscompanion/bscompanionconnection.h"
#include "bscompanion/bscompanionilistener.h"
#include "bscompanion/bscompanionservice.h"
#include "bscore/bscoremessage.h"
#include "bscore/memorycontexttracker.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscompanion\\BSCompanionService.inl"

template <class T>
void BSCompanionService<T>::InitSDM() {
    AutoMemContext memContext(MC_CORE_SYSTEM, true, BS_FILE, 21);
    BSTSingletonSDM<T, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
    BSTSingletonSDM<T, ::BSTSingletonSDMOpStaticBuffer>::QInstance().Initialize();
}

template <class T>
void BSCompanionService<T>::KillSDM() {
    BSTSingletonSDM<T, ::BSTSingletonSDMOpStaticBuffer>::QInstance().Shutdown();
    BSTSingletonSDM<T, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
}

template <class T>
BSCompanionService<T>::BSCompanionService() : pConnection(0), pListener(BSCompanionIListener::Create()), bShouldRun(false) {}

template <class T>
void BSCompanionService<T>::Initialize() {
    BSWARNING(WARN_COMPANION, "BSCompanionService::Initialize");
    bShouldRun = true;
    bShouldCleanConnection = false;
    ServiceThread.Start(ServiceThreadFunc, this, "BSCompanionService::Service");
    ReceiveThread.Start(ReceiveThreadFunc, this, "BSCompanionService::Receive");
    SendThread.Start(SendThreadFunc, this, "BSCompanionService::Send");
}

template <class T>
void BSCompanionService<T>::Shutdown() {
    bShouldRun = false;
    {
        BSAutoLock<BSSpinLock> lock(ConnectionLock);
        if (pConnection && pConnection->IsConnected())
            pConnection->Disconnect();
    }

    // The threads wait for a connection: let them see that there is nothing more to do.
    ReceiveStartSemaphore.Signal();
    SendStartSemaphore.Signal();
    ReceiveThread.Close();
    SendThread.Close();
    ServiceThread.Close();
    delete pListener;
}

template <class T>
void BSCompanionService<T>::Accept() {
    do {
        bool renewed;
        BSCompanionConnection *pConnection = pListener->Accept(renewed);
        if (renewed)
            CloseConnections();
        if (pConnection) {
            if (!ProcessConnection(pConnection))
                delete pConnection;
        }
    } while (bShouldRun);
}

template <class T>
unsigned int BSCompanionService<T>::ServiceThreadFunc(void *apArg) {
    BSCompanionService<T> *pservice = static_cast<BSCompanionService<T> *>(apArg);
    BSASSERT(126, nullptr != pservice, "nullptr != pservice");
    pservice->Accept();
    return 0;
}

template <class T>
unsigned int BSCompanionService<T>::ReceiveThreadFunc(void *apArg) {
    BSCompanionService<T> *pservice = static_cast<BSCompanionService<T> *>(apArg);
    BSASSERT(139, nullptr != pservice, "nullptr != pservice");
    while (pservice->bShouldRun) {
        pservice->ReceiveStartSemaphore.Wait();
        if (!pservice->bShouldRun)
            break;
        BSASSERT(151, nullptr != pservice->pConnection, "nullptr != pservice->pConnection");
        pservice->pConnection->ReceiveRoutine();
        pservice->ReceiveEndSemaphore.Signal();
    }
    return 0;
}

template <class T>
unsigned int BSCompanionService<T>::SendThreadFunc(void *apArg) {
    BSCompanionService<T> *pservice = static_cast<BSCompanionService<T> *>(apArg);
    BSASSERT(172, nullptr != pservice, "nullptr != pservice");
    while (pservice->bShouldRun) {
        pservice->SendStartSemaphore.Wait();
        if (!pservice->bShouldRun)
            break;
        BSASSERT(181, nullptr != pservice->pConnection, "nullptr != pservice->pConnection");
        pservice->pConnection->SendRoutine();
        pservice->SendEndSemaphore.Signal();
    }
    return 0;
}

// Takes over the connection, unless the app is connected already. Then the other side is told so, and the caller has to delete the connection.
template <class T>
bool BSCompanionService<T>::ProcessConnection(BSCompanionConnection *apConnection) {
    BSASSERT(206, apConnection != nullptr, "apConnection != nullptr");
    if (bShouldCleanConnection) {
        ReceiveEndSemaphore.Wait();
        SendEndSemaphore.Wait();
        BSAutoLock<BSSpinLock> lock(ConnectionLock);
        delete pConnection;
        pConnection = nullptr;
        bShouldCleanConnection = false;
    }

    if (pConnection) {
        apConnection->SyncSendMessage(nullptr, 0, BSCompanionConnection::CONNECTION_REFUSED);
        return false;
    }

    {
        BSAutoLock<BSSpinLock> lock(ConnectionLock);
        pConnection = apConnection;
        apConnection->SyncSendMessage(reinterpret_cast<const unsigned char *>(Settings.c_str()), Settings.length(),
                                      BSCompanionConnection::CONNECTION_ACCEPTED);
    }

    OnConnected();
    pConnection->RegisterOnDisconnect(this);
    ReceiveStartSemaphore.Signal();
    SendStartSemaphore.Signal();
    OnClientStarted();
    return true;
}

template <class T>
BSEventNotifyControl BSCompanionService<T>::ProcessEvent(const OnCompanionDisconnected::Event &arEvent,
                                                         BSTEventSource<OnCompanionDisconnected::Event> *apSrc) {
    pConnection->End();
    bShouldCleanConnection = true;
    OnDisconnected();
    return Continue;
}

template <class T>
void BSCompanionService<T>::CloseConnections() {
    if (pConnection) {
        BSAutoLock<BSSpinLock> lock(ConnectionLock);
        if (pConnection)
            pConnection->Disconnect();
    }
}
