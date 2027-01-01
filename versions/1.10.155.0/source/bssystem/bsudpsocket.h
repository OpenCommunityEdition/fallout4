#pragma once
#include <ws2def.h>

class BSSocketError;

class BSUDPSocket {
public:
    BSUDPSocket();
    BSSocketError Receive(char * buffer, int bufferSize, unsigned __int64 & aruiBytesReceived, sockaddr_in & clientAddr) const;
    BSSocketError Send(const char * message, int messageLength, sockaddr_in clientAddr) const;
private:
    void Initialize();
    void Create();
    void SetOptions() const;
    void Bind() const;
    static const unsigned short kuiDefaultPort;
    unsigned __int64 Socket;  // 0x0
};
