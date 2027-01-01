#include <winsock2.h>
#include "bssystem/bslistensocket.h"
#include "bssystem/bssocket.h"

void BSListenSocket::InitSDM() {
    BSSocket::InitSDM();
}

void BSListenSocket::KillSDM() {
    BSSocket::KillSDM();
}

void BSListenSocket::Create() {
    Socket = socket(2, 1, 6);
}
