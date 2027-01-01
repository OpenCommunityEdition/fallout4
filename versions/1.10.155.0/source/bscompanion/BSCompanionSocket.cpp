#include <string.h>
#include "bscompanion/bscompanionconnection.h"
#include "bscompanion/bscompanionsocket.h"
#include "bscore/bstevent.h"
#include "bssystem/bssocket.h"
#include "bssystem/bssocketerror.h"

BSCompanionSocket::BSCompanionSocket(unsigned __int64 socket) : bisConnected(socket != 0xffffffffffffffff) {
    Socket = socket;
}

BSCompanionSocket::~BSCompanionSocket() {
    if (bisConnected)
        Disconnect();
}

void BSCompanionSocket::RegisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> *apSink) {
    onDisconnectedEventSource.RegisterSink(apSink);
}

void BSCompanionSocket::UnregisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> *apSink) {
    onDisconnectedEventSource.UnregisterSink(apSink);
}

void BSCompanionSocket::NotifyOnDisconnect() {
    onDisconnectedEventSource.Notify(OnCompanionDisconnected::Event());
}

void BSCompanionSocket::DoDisconnect() {
    bisConnected = false;
    onDisconnectedEventSource.Notify(OnCompanionDisconnected::Event());
}

BSSocketError BSCompanionSocket::Send(const unsigned char *apBufferC, unsigned __int64 auiBufferSize) {
    BSSocketError err = BSSocket::Send(apBufferC, auiBufferSize);
    if (err == BSSocketError::NOTCONN || err == BSSocketError::CONNRESET || err == BSSocketError::TIMEDOUT) {
        bisConnected = false;
        OnCompanionDisconnected::Event ev;
        memset(&ev, 0, 1);
        onDisconnectedEventSource.Notify(ev);
    }
    return err;
}
