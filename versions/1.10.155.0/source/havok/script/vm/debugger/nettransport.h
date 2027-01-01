#pragma once

namespace hkbInternal { namespace hks { class Debugger; class netTransport; }}

namespace hkbInternal {

namespace hks {

class netTransport {
public:
    enum Status {
        NOT_SETUP,
        SETUP_FAILED,
        NO_CLIENT,
        NEW_CLIENT,
        HAVE_CLIENT,
    };
    struct packetHeader {
        packetHeader(__int64 length) : m_sentinel(0x6c6c6c6c6c6c6c6c), m_length(length) {}
        packetHeader() {}
        void checkSentinel();
        static const unsigned __int64 s_sentinel;
        unsigned __int64 m_sentinel;  // 0x0
        __int64 m_length;  // 0x8
    };
    virtual ~netTransport();
    virtual int Receive(unsigned __int64 &, char *&) = 0;
    virtual int Send(unsigned __int64, const char *) = 0;
    virtual int Poll(int) = 0;
    virtual int CheckForNewClient() = 0;
    virtual void Shutdown() = 0;
    virtual int Disconnect() = 0;
    virtual int StartNetworking() = 0;
    static hkbInternal::hks::netTransport * Create(hkbInternal::hks::Debugger *, int, bool);
    static void Destroy(hkbInternal::hks::netTransport *);
    netTransport(hkbInternal::hks::Debugger *);
    hkbInternal::hks::netTransport::Status getStatus() const;
    int DataAvailable() const;
protected:
    int sendFailed() { return Disconnect(); }
    int recieveFailed() { return Disconnect(); }
    void testBufferOverFlow(unsigned __int64, bool);
    hkbInternal::hks::Debugger * m_parent;  // 0x8
    hkbInternal::hks::netTransport::Status m_status;  // 0x10
    char * m_recvBuffer;  // 0x18
    unsigned __int64 m_recvBufferSize;  // 0x20
    bool m_haveDataOnSock;  // 0x28
};

}  // namespace hks

}  // namespace hkbInternal
