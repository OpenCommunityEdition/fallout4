#include "bscore/bsthread.h"
#include "bscore/scrapheap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssocketserver.h"
#include "shared/misc/bgshotloadingsocketserver.h"

extern BSFixedString SocketThreadNameC;

void BGSHotLoadingSocketServer::Initialize() {
    ThreadSocket.Initialize(BSThread::SS_32K, SocketThreadNameC.QString());
    ThreadSocket.SetThreadPriority(-1);
}

void BGSHotLoadingSocketServer::Destroy() {
    ThreadSocket.Close();
    Socket.Disconnect();
}

void BGSHotLoadingSocketServer::CreateThread() {
    ThreadSocket.Initialize(BSThread::SS_32K, SocketThreadNameC.QString());
    ThreadSocket.SetThreadPriority(-1);
}

void BGSHotLoadingSocketServer::TerminateThread() {
    ThreadSocket.Close();
}

unsigned int BGSHotLoadingSocketServer::SocketThread::ThreadProc() {
    ScrapHeap::SetMaxMemory(0x100000);
    pHotLoadingSocketServer->DoSocketThreadProc();
    return 0;
}
