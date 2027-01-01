#include <windows.h>
#include <winsock2.h>
#include "bssystem/bsfixedstring.h"
#include "bssystem/bslistensocket.h"
#include "bssystem/bssocket.h"
#include "bssystem/bssocketerror.h"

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

BSSocketError BSListenSocket::Accept(unsigned __int64 &arSocket) const {
    BSSocketError err = BSSocketError::NONE;
    fd_set fds;
    timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = MsToUSecs(AcceptTimeoutMs);
    fds.fd_count = 1;
    fds.fd_array[0] = Socket;
    if (select(1, &fds, 0, 0, &tv) > 0) {
        unsigned __int64 clientSocket = accept(Socket, 0, 0);
        if (clientSocket != 0xffffffffffffffff) {
            arSocket = clientSocket;
            err = BSSocketError::NONE;
            return err;
        }
    }
    arSocket = 0xffffffffffffffff;
    err = BSSocketError::FromPlatformCode(-1);
    return err;
}

void BSListenSocket::Renew() {
    Disconnect();
    Close();
    Initialize();
}
