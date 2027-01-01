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
