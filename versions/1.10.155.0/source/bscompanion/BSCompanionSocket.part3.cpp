#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b0d070
// BSCompanionSocket::IsDisconnectionError   bscompanionsocket.cpp:95
namespace f4m_141b0d080 {
extern uint32_t BSSocketError_NOTCONN;
extern uint32_t BSSocketError_CONNRESET;
extern uint32_t BSSocketError_TIMEDOUT;

bool BSCompanionSocket_IsDisconnectionError(uint32_t type, bool flag)
{
    if (BSSocketError_NOTCONN == type || BSSocketError_CONNRESET == type || (BSSocketError_TIMEDOUT == type && flag))
        return true;
    return false;
}
}   // namespace f4m_141b0d080

// @f4 0x141b0d0a0
// BSCompanionSocket::Send   bscompanionsocket.cpp:64
namespace f4m_141b0d0b0 {
// The socket error.  src: PC_PDB_2019
class BSSocketError
{
public:
    int PlatformCode;
};

// The base socket.  src: PC_PDB_2019
class BSSocket
{
public:
    char pad008[8];
    virtual BSSocketError Send(const unsigned char* apBufferC, unsigned long long auiBufferSize);
};

// The disconnected event.  src: reasoned
struct OnCompanionDisconnectedEvent
{
    bool m_bFlag;
};

// The disconnect event source.  src: reasoned
class EventSource
{
public:
    char pad000[0x58];
};
extern "C" void BSTEventSource_Notify(EventSource* self, const OnCompanionDisconnectedEvent* ev);

// The companion socket.  src: PC_PDB_2019
class BSCompanionSocket : public BSSocket
{
public:
    EventSource onDisconnectedEventSource;   // 0x10 (size 0x58)
    volatile bool bisConnected;              // 0x68

    virtual BSSocketError Send(const unsigned char* apBufferC, unsigned long long auiBufferSize);
};

// The disconnect error codes.  src: reasoned
extern "C" int BSSocketError_NOTCONN;
extern "C" int BSSocketError_CONNRESET;
extern "C" int BSSocketError_TIMEDOUT;

// src: PC_PDB_2019 0x141b0d0b0
BSSocketError BSCompanionSocket::Send(const unsigned char* apBufferC, unsigned long long auiBufferSize)
{
    BSSocketError err = BSSocket::Send(apBufferC, auiBufferSize);
    if (BSSocketError_NOTCONN == err.PlatformCode
        || BSSocketError_CONNRESET == err.PlatformCode
        || BSSocketError_TIMEDOUT == err.PlatformCode)
    {
        bisConnected = false;
        OnCompanionDisconnectedEvent ev;
        memset(&ev, 0, sizeof(ev));
        BSTEventSource_Notify(&onDisconnectedEventSource, &ev);
    }
    return err;
}
}   // namespace f4m_141b0d0b0

// @f4 0x141b0d100
// BSCompanionSocket::Receive   bscompanionsocket.cpp:78
namespace f4m_141b0d110 {
// src: modding community (BSResource::ErrorCode-style result: a 32-bit code, returned through the caller's buffer)
struct CompanionSocketResult {
    uint32_t code;

    CompanionSocketResult(const CompanionSocketResult& other) : code(other.code) {}
};

extern uint32_t BSSocketError_NONE;  // the codes that mean the companion lost its connection
extern uint32_t BSSocketError_NOTCONN;
extern uint32_t BSSocketError_CONNRESET;

// src: reasoned layout: the connection-state event (one bool)
struct CompanionConnectionEvent {
    bool connected;

};

void BSTEventSource_Notify(void* connection, const CompanionConnectionEvent& event);  // sends the connection-state event

// src: RTTI (.?AVBSCompanionSocket@@); fields from this function
class CompanionSocketView {
public:
    CompanionSocketResult BSCompanionSocket_Receive(void* buffer, void* size, uint64_t* transferred);
    CompanionSocketResult BSSocket_Receive(void* buffer, void* size, uint64_t* transferred);  // the base socket's slot 1

    void* vtable;
    void* unk08;
    uint8_t connection[0x58];  // 10
    bool connected;            // 68
};

// src: RTTI (slot 1 of BSCompanionSocket's vtable); the function's name is not known. Runs the base socket's
// transfer and, when nothing moved and the result is one of the disconnect codes, marks the companion disconnected.
CompanionSocketResult CompanionSocketView::BSCompanionSocket_Receive(void* buffer, void* size, uint64_t* transferred)
{
    CompanionSocketResult result = BSSocket_Receive(buffer, size, transferred);
    if (*transferred == 0 && (BSSocketError_NONE == result.code || BSSocketError_NOTCONN == result.code || BSSocketError_CONNRESET == result.code)) {
        connected = false;
        CompanionConnectionEvent event = CompanionConnectionEvent();
        BSTEventSource_Notify(connection, event);
    }
    return result;
}
}   // namespace f4m_141b0d110
