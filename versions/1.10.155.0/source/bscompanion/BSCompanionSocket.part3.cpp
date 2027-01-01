#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b0d010
// BSCompanionSocket::~BSCompanionSocket   bscompanionsocket.cpp:26
namespace f4m_141b0d020 {
// The class vtable.  src: symbol (??_7BSCompanionSocket@@6B@)
extern "C" char DAT_142e0a8c0[];

// Closes the socket.  src: traced callee
extern "C" void BSSocket_Disconnect(void* self);

// Destroys the array sub-object at +0x10.  src: traced callee
extern "C" void BSTEventSource_dtor(void* pBase);

// The companion socket.  src: RTTI (BSCompanionSocket)
struct BSCompanionSocket {
    void* m_pVTable;               // +0x00
    uint8_t m_pad08[0x08];         // +0x08
    uint8_t m_kBase10[0x58];       // +0x10
    volatile bool m_bFlag68;       // +0x68
};

// Destroys the companion socket.  src: RTTI (BSCompanionSocket)
//
// The flag is volatile so cl materializes the bool with `movzx eax, byte ptr
// [rcx+0x68]; test al, al` after the vtable store, instead of hoisting a
// `cmp byte ptr [rcx+0x68], 0` above it.
void BSCompanionSocket_dtor(BSCompanionSocket* self)
{
    self->m_pVTable = DAT_142e0a8c0;

    if (self->m_bFlag68)
        BSSocket_Disconnect(self);

    BSTEventSource_dtor(&self->m_kBase10);
}
}   // namespace f4m_141b0d020

// @f4 0x141b0d050
// BSCompanionSocket::RegisterOnDisconnect   bscompanionsocket.cpp:36
namespace f4m_141b0d060 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSTEventSource_RegisterSink(void*);

void BSCompanionSocket_RegisterOnDisconnect(Object* apArg1)
{
    BSTEventSource_RegisterSink(&apArg1->m10);
}
}   // namespace f4m_141b0d060

// @f4 0x141b0d060
// BSCompanionSocket::UnregisterOnDisconnect   bscompanionsocket.cpp:43
namespace f4m_141b0d070 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSTEventSource_UnregisterSink(void*);

void BSCompanionSocket_UnregisterOnDisconnect(Object* apArg1)
{
    BSTEventSource_UnregisterSink(&apArg1->m10);
}
}   // namespace f4m_141b0d070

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

// @f4 0x141b0d180
// BSCompanionSocket::DoDisconnect   bscompanionsocket.cpp:55
namespace f4m_141b0d190 {
struct OnCompanionDisconnected
{
    struct Event
    {
        uint8_t dummy;
    };
};

struct BSTEventSourceOnCompanionDisconnected
{
    void* listener0;
    void* listener8;
    void* listener10;
    void* listener18;
    void* listener20;
    void* listener28;
    void* listener30;
    void* listener38;
    void* listener40;
    void* listener48;
    void* listener50;
};

void BSTEventSource_Notify(BSTEventSourceOnCompanionDisconnected*, const OnCompanionDisconnected::Event&);

struct BSSocket
{
    void* vtable;
    void* socketData;
};

struct BSCompanionSocket : BSSocket
{
    BSTEventSourceOnCompanionDisconnected onDisconnectedEventSource;
    volatile bool bisConnected;

    void BSCompanionSocket_DoDisconnect();
};

void BSCompanionSocket::BSCompanionSocket_DoDisconnect()
{
    bisConnected = false;
    BSTEventSource_Notify(&onDisconnectedEventSource, OnCompanionDisconnected::Event());
}
}   // namespace f4m_141b0d190

// @f4 0x141b0d1b0
// BSCompanionSocket::NotifyOnDisconnect   bscompanionsocket.cpp:49
namespace f4m_141b0d1c0 {
// An empty tag object.
struct Tag141b0d1c0 {
};
struct Member141b0d1c0 {
    uint64_t value;
};
struct Owner141b0d1c0 {
    uint8_t pad00[0x10];
    Member141b0d1c0 member;   // 10
};
void BSTEventSource_Notify(Member141b0d1c0* member, const Tag141b0d1c0& tag);

void BSCompanionSocket_NotifyOnDisconnect(Owner141b0d1c0* owner)
{
    BSTEventSource_Notify(&owner->member, Tag141b0d1c0());
}
}   // namespace f4m_141b0d1c0

// @f4 0x141b0d470
// BSTEventSource<OnCompanionDisconnected::Event>::~BSTEventSource<OnCompanionDisconnected::Event>
namespace f4m_141b0d480 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141b0d480

// @f4 0x141b0d560
// BSCompanionSocket::`scalar deleting destructor'
namespace f4m_141b0d570 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t m10;
    uint8_t pad14[0x54];
    volatile unsigned char m68;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142e0a8c0[];
void BSTEventSource_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSocket_Disconnect(void*);

void* BSCompanionSocket_scalar_deleting_destructor(Object* apArg1, uint32_t apArg2)
{
    apArg1->m0 = DAT_142e0a8c0;
    if (apArg1->m68 != 0)
    {
        BSSocket_Disconnect(apArg1);
    }
    BSTEventSource_dtor((uint8_t*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b0d570
