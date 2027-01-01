#pragma once
#include "bscore/bstevent.h"
#include "bssystem/bssocket.h"

class BSSocketError;
template <class T> class BSTEventSink;
namespace OnCompanionDisconnected { struct Event; }

class BSCompanionSocket : public BSSocket {
public:
    virtual ~BSCompanionSocket();
    BSCompanionSocket(unsigned __int64 socket);
    void RegisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> * apSink);
    void UnregisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> * apSink);
    static bool IsDisconnectionError(BSSocketError asocketError, bool abDisconnectOnTimeout);
    virtual BSSocketError Send(const unsigned char * apBufferC, unsigned __int64 auiBufferSize);
    virtual BSSocketError Receive(unsigned char * apBuffer, unsigned __int64 auiBufferSize, unsigned __int64 & aruiBytesReceived);
    bool QConnected() const { return bisConnected; }
protected:
    virtual void DoDisconnect();
private:
    void NotifyOnDisconnect();
    BSTEventSource<OnCompanionDisconnected::Event> onDisconnectedEventSource;  // 0x10
    volatile bool bisConnected;  // 0x68
};
