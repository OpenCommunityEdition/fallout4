#include <winsock2.h>
#include "bssystem/bsfixedstring.h"
#include "bssystem/bslistensocket.h"
#include "bssystem/bssocket.h"

void BSListenSocket::InitSDM() {
    BSSocket::InitSDM();
}

void BSListenSocket::KillSDM() {
    BSSocket::KillSDM();
}

BSListenSocket::BSListenSocket(unsigned short aPort, int aAcceptTimeout, int aSendTimeout, int aReceiveTimeout) {
    Port = aPort;
    AcceptTimeoutMs = aAcceptTimeout;
    SendTimeoutMs = aSendTimeout;
    ReceiveTimeoutMs = aReceiveTimeout;
    Initialize();
}

BSListenSocket::BSListenSocket(const BSFixedString &arsname, unsigned short aPort, int aAcceptTimeout, int aSendTimeout,
    int aReceiveTimeout) : Name(arsname) {
    SendTimeoutMs = aSendTimeout;
    Port = aPort;
    ReceiveTimeoutMs = aReceiveTimeout;
    AcceptTimeoutMs = aAcceptTimeout;
    Initialize();
}

void BSListenSocket::Create() {
    Socket = socket(2, 1, 6);
}

void BSListenSocket::Renew() {
    Disconnect();
    Close();
    Initialize();
}
