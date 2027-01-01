#include <winsock2.h>
#include "bssystem/bsudpsocket.h"

BSUDPSocket::BSUDPSocket() {
    Socket = socket(2, 2, 17);
    SetOptions();
    Bind();
}

void BSUDPSocket::Initialize() {
    Socket = socket(2, 2, 17);
    SetOptions();
    Bind();
}

void BSUDPSocket::Create() {
    Socket = socket(2, 2, 17);
}
