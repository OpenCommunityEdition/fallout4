#include <winsock2.h>
#include "bssystem/bslistensocket.h"
#include "bssystem/bssocket.h"

void BSListenSocket::Create() {
    Socket = socket(2, 1, 6);
}
