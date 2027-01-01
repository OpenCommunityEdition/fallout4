#include "bscompanion/bscompanionconnection.h"
#include "bscompanion/bscompanionsocket.h"
#include "bscore/bstevent.h"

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
