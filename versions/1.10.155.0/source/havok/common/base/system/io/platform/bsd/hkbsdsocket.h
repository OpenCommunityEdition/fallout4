#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/socket/hksocket.h"

class hkBool;
class hkStringBuf;
struct hkResult;

class hkBsdSocket : public hkSocket {
public:
    typedef unsigned __int64 socket_t;
    HK_DECLARE_CLASS_ALLOCATOR(hkBsdSocket);
    hkBsdSocket(unsigned __int64);
    virtual ~hkBsdSocket();
    virtual hkBool isOk() const;
    virtual void close();
    virtual int read(void *, int);
    virtual int write(const void *, int);
    virtual hkResult connect(const char *, int);
    virtual hkResult asyncSelect(void *, unsigned int, hkSocket::SOCKET_EVENTS);
    virtual bool canRead();
    virtual hkResult listen(int);
    virtual hkSocket *pollForNewClient();
    virtual void getAddress(hkStringBuf &, int &) const;
    hkResult setBlocking(hkBool);
protected:
    hkResult createSocket();
    unsigned __int64 m_socket;
};
