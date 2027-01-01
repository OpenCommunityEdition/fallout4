#include "bscompanion/bscompanionconnection.h"
#include "bscompanion/bscompaniondirectconnection.h"
#include "bscompanion/bscompanionsocket.h"
#include "bscore/bstevent.h"

BSCompanionDirectConnection::BSCompanionDirectConnection(unsigned __int64 socket) : Socket(socket) {}

BSCompanionDirectConnection::~BSCompanionDirectConnection() {}

void BSCompanionDirectConnection::Disconnect() {
    Socket.Disconnect();
}

void BSCompanionDirectConnection::RegisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> *apSink) {
    Socket.RegisterOnDisconnect(apSink);
}

void BSCompanionDirectConnection::UnregisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> *apSink) {
    Socket.UnregisterOnDisconnect(apSink);
}
