#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a60820
// hkBsdSocket::listen   hkbsdsocket.cpp:364
namespace f4m_141a60830 {
extern "C" {
    __declspec(dllimport) unsigned short __stdcall htons(unsigned short hostshort);
    __declspec(dllimport) int __stdcall setsockopt(unsigned long long s, int level, int optname, const char* optval, int optlen);
    __declspec(dllimport) int __stdcall bind(unsigned long long s, const void* name, int namelen);
    __declspec(dllimport) int __stdcall listen(unsigned long long s, int backlog);
}

struct hkSockAddrIn {
    short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    char sin_zero[8];
};

struct hkBsdSocket : public hkReferencedObject {
    hkUint8 m_pad[0x30];
    unsigned long long m_socket;

    virtual ~hkBsdSocket() {}
    virtual void pad4() {}
    virtual void close() = 0;
    virtual void pad6() {}
    virtual void pad7() {}
    virtual void pad8() {}
    virtual void pad9() {}
    virtual void pad10() {}
    virtual void pad11() {}
    virtual void pad12() {}
    virtual void getLocalAddress(hkStringBuf& hostOut, int& portOut) = 0;

protected:
    hkResult createSocket();

public:
    hkResult listenSocket(int port);
};

hkResult hkBsdSocket::listenSocket(int port) {
    if (createSocket() != HK_SUCCESS) {
        return HK_FAILURE;
    }

    hkSockAddrIn local;
    local.sin_family = 2;
    local.sin_addr = 0;
    local.sin_port = htons((unsigned short)port);

    int opt = 1;
    setsockopt(m_socket, 0xffff, 4, (const char*)&opt, sizeof(opt));

    if (bind(m_socket, &local, sizeof(local)) == -1) {
        close();
        return HK_FAILURE;
    }

    if (listen(m_socket, 2) == -1) {
        close();
        return HK_FAILURE;
    }

    hkStringBuf host;
    int localPort;
    getLocalAddress(host, localPort);

    {
        char buf[512];
        hkErrStream ostr(buf, 512);
        ostr << "Listening on host [" << host << "] port " << port;
        hkError::messageReport(-1, buf, "System\\Io\\Platform\\Bsd\\hkBsdSocket.cpp", 0x193);
    }

    return HK_SUCCESS;
}
}   // namespace f4m_141a60830

