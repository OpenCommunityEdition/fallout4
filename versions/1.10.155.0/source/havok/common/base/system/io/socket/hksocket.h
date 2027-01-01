#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

class hkBool;
class hkSocket;
class hkStringBuf;
struct hkResult;

class hkSocket : public hkReferencedObject {
public:
    enum SOCKET_EVENTS {
        SOCKET_NOEVENTS,
        SOCKET_CAN_READ,
        SOCKET_CAN_WRITE,
        SOCKET_CONNECT = 4,
        SOCKET_CLOSED = 8,
        SOCKET_ALLEVENTS = 255,
    };
    class ReaderAdapter : public hkStreamReader {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ReaderAdapter();
        virtual int read(void *, int);
        virtual hkBool isOk() const;
        hkSocket * m_socket;  // 0x10
    };
    class WriterAdapter : public hkStreamWriter {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        WriterAdapter();
        virtual int write(const void *, int);
        virtual hkBool isOk() const;
        hkSocket * m_socket;  // 0x10
    };
    virtual hkBool isOk() const = 0;
    virtual void close() = 0;
    virtual int read(void *, int) = 0;
    virtual int write(const void *, int) = 0;
    virtual hkResult connect(const char *, int) = 0;
    virtual hkResult listen(int) = 0;
    virtual hkResult asyncSelect(void *, unsigned int, hkSocket::SOCKET_EVENTS);
    virtual bool canRead();
    virtual hkSocket * pollForNewClient() = 0;
    virtual void getAddress(hkStringBuf &, int &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStreamReader & getReader();
    hkStreamWriter & getWriter();
protected:
    hkSocket();
public:
    static hkSocket * (*create)();
    static hkBool s_platformNetInitialized;
    static void (*s_platformNetInit)();
    static void (*s_platformNetQuit)();
    static void (*s_platformGetAddressString)(hkStringBuf &);
private:
    hkSocket::ReaderAdapter m_reader;  // 0x10
    hkSocket::WriterAdapter m_writer;  // 0x28
};
