#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssocket.h"

class BSSocketError;

class BSListenSocket : public BSSocket {
public:
    static void InitSDM();
    static void KillSDM();
    BSListenSocket(const BSFixedString &arsname, unsigned short aPort, int aAcceptTimeout, int aSendTimeout, int aReceiveTimeout);
    BSListenSocket(unsigned short aPort, int aAcceptTimeout, int aSendTimeout, int aReceiveTimeout);
    void Renew();
    BSSocketError Accept(unsigned __int64 &arSocket) const;
protected:
    static int MsToUSecs(int aValueMs) { return aValueMs * 1000; }
    void Initialize();
    void Create();
    void SetOptions() const;
    void Bind() const;
    void Listen() const;
    static const int DEFAULT_ACCEPT_TIMEOUT_MS;
    static const int DEFAULT_SEND_TIMEOUT_MS;
    static const int DEFAULT_RECEIVE_TIMEOUT_MS;
    BSFixedString Name;
    unsigned short Port;
    int AcceptTimeoutMs;
    int SendTimeoutMs;
    int ReceiveTimeoutMs;
};
