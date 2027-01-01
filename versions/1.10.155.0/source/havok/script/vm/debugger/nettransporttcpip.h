#pragma once
#include "havok/script/vm/debugger/nettransport.h"

namespace hkbInternal { namespace hks { class Debugger; }}

namespace hkbInternal {

namespace hks {

class netTransportTCPIP : public hkbInternal::hks::netTransport {
public:
    virtual int Receive(unsigned __int64 &, char *&);
    virtual int Send(unsigned __int64, const char *);
    virtual int Poll(int);
    virtual int CheckForNewClient();
    virtual void Shutdown();
    virtual int Disconnect();
    virtual int StartNetworking();
    netTransportTCPIP(hkbInternal::hks::Debugger *, int, bool);
private:
    void resetSocket();
    int getNetworkErrorCode();
    void SetupListeningSocket();
    static int isInvalidSocket(unsigned __int64);
    int isNetworkingConfigured();
    int initializeNetworking();
    int setNonBlocking();
    int setBlocking();
    static const int s_socketWouldBlock;
    unsigned __int64 m_sock;  // 0x30
    int m_port;  // 0x38
    int m_errorCode;  // 0x3c
};

}  // namespace hks

}  // namespace hkbInternal
