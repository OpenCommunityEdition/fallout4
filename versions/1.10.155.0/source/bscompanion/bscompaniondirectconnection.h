#pragma once
#include "bscompanion/bscompanionconnection.h"
#include "bscompanion/bscompanionsocket.h"

class BSCompanionDirectConnection;
template <class T> class BSTEventSink;
namespace OnCompanionDisconnected { struct Event; }

class BSCompanionDirectConnection : public BSCompanionConnection {
    BSCompanionDirectConnection(const BSCompanionDirectConnection & socket);
public:
    BSCompanionDirectConnection(unsigned __int64 socket);
    virtual ~BSCompanionDirectConnection();
    virtual bool IsConnected() const { return Socket.QConnected(); }
    virtual void RegisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> * apSink);
    virtual void UnregisterOnDisconnect(BSTEventSink<OnCompanionDisconnected::Event> * apSink);
protected:
    virtual void SendCore(const unsigned char * apData, unsigned __int64 aLength);
    virtual void ReceiveCore(unsigned char * apData, unsigned __int64 aLength, unsigned __int64 & arBytesReceived);
    virtual bool RequiresKeepAlive() const { return true; }
    virtual void Disconnect();
private:
    BSCompanionDirectConnection & operator=(const BSCompanionDirectConnection &);
    BSCompanionSocket Socket;  // 0x98
};
