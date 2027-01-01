#include "bscompanion/bscompaniondirectlistener.h"
#include "bssystem/bslistensocket.h"

BSCompanionDirectListener::~BSCompanionDirectListener() {
    ListenSocket.Disconnect();
    ListenSocket.Close();
}
