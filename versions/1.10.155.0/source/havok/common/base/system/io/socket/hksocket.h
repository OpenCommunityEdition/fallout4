#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/reader/hkstreamreader.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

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
        HK_DECLARE_CLASS_ALLOCATOR(ReaderAdapter);
        ReaderAdapter() : m_socket(0) {}
        virtual int read(void *, int);
        virtual hkBool isOk() const;
        hkSocket *m_socket;
    };
    class WriterAdapter : public hkStreamWriter {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(WriterAdapter);
        WriterAdapter() : m_socket(0) {}
        virtual int write(const void *, int);
        virtual hkBool isOk() const;
        hkSocket *m_socket;
    };
    virtual hkBool isOk() const = 0;
    virtual void close() = 0;
    virtual int read(void *, int) = 0;
    virtual int write(const void *, int) = 0;
    virtual hkResult connect(const char *, int) = 0;
    virtual hkResult listen(int) = 0;
    virtual hkResult asyncSelect(void *hWnd, unsigned int msg, SOCKET_EVENTS events) { return HK_FAILURE; }
    virtual bool canRead() { return false; }
    virtual hkSocket *pollForNewClient() = 0;
    virtual void getAddress(hkStringBuf &, int &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hkSocket);
    hkStreamReader &getReader() { return m_reader; }
    hkStreamWriter &getWriter() { return m_writer; }
protected:
    hkSocket();
public:
    static hkSocket *(*create)();
    static hkBool s_platformNetInitialized;
    static void (*s_platformNetInit)();
    static void (*s_platformNetQuit)();
    static void (*s_platformGetAddressString)(hkStringBuf &);
private:
    ReaderAdapter m_reader;
    WriterAdapter m_writer;
};
