#include "bscompanion/bscompanionconnection.h"
#include "bscompanion/bscompaniondirectconnection.h"
#include "bscompanion/bscompanionsocket.h"
#include "bscore/bsassert.h"
#include "bscore/bstevent.h"
#include "bssystem/bssocketerror.h"

#undef BS_FILE
#define BS_FILE "BSCompanionDirectConnection.cpp"

BSCompanionDirectConnection::BSCompanionDirectConnection(unsigned __int64 socket) : Socket(socket) {}

BSCompanionDirectConnection::~BSCompanionDirectConnection() {}

void BSCompanionDirectConnection::ReceiveCore(unsigned char *apData, unsigned __int64 aLength, unsigned __int64 &arBytesReceived) {
    BSSocketError kReceive = Socket.Receive(apData, aLength, arBytesReceived);
    if (arBytesReceived > 0 && BSSocketError::NONE.QPlatformCode() != kReceive.QPlatformCode() &&
        BSSocketError::TIMEDOUT.QPlatformCode() != kReceive.QPlatformCode() &&
        BSSocketError::WOULDBLOCK.QPlatformCode() != kReceive.QPlatformCode())
        IsConnected();
}

void BSCompanionDirectConnection::Disconnect() {
    Socket.Disconnect();
}

void BSCompanionDirectConnection::RegisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> *apSink) {
    BSASSERT(82, apSink != 0, "apSink != nullptr");
    Socket.RegisterOnDisconnect(apSink);
}

void BSCompanionDirectConnection::UnregisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> *apSink) {
    BSASSERT(90, apSink != 0, "apSink != nullptr");
    Socket.UnregisterOnDisconnect(apSink);
}
