#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x141b0cd20
// BSCompanionDirectConnection::BSCompanionDirectConnection   bscompaniondirectconnection.cpp:18
namespace f4m_141b0cd30 {
struct Object;

struct Member98_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x90];
	Member98_Object k98;
};

extern void* DAT_142e0a878[];
void BSCompanionConnection_ctor();
void BSCompanionSocket_ctor(void*, unsigned __int64);

Object* BSCompanionDirectConnection_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	BSCompanionConnection_ctor();
	apThis->pVtable = DAT_142e0a878;
	BSCompanionSocket_ctor(&apThis->k98, auiArg1);
	return apThis;
}
}   // namespace f4m_141b0cd30

// @f4 0x141b0cd70
// BSCompanionDirectConnection::~BSCompanionDirectConnection   bscompaniondirectconnection.cpp:23
namespace f4m_141b0cd80 {
struct Member98
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x90];
	Member98 k98;
};
extern void* DAT_142e0a878[];
void BSCompanionSocket_dtor(void* apThis);
void BSCompanionConnection_dtor(Object* apThis);

void BSCompanionDirectConnection_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e0a878;
	BSCompanionSocket_dtor(&apThis->k98);
	BSCompanionConnection_dtor(apThis);
}
}   // namespace f4m_141b0cd80

// @f4 0x141b0cdb0
// BSCompanionDirectConnection::RegisterOnDisconnect   bscompaniondirectconnection.cpp:81
namespace f4m_141b0cdc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void BSCompanionSocket_RegisterOnDisconnect(void*);

void BSCompanionDirectConnection_RegisterOnDisconnect(Object* apArg1)
{
    BSCompanionSocket_RegisterOnDisconnect(&apArg1->m98);
}
}   // namespace f4m_141b0cdc0

// @f4 0x141b0cdd0
// BSCompanionDirectConnection::UnregisterOnDisconnect   bscompaniondirectconnection.cpp:89
namespace f4m_141b0cde0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void BSCompanionSocket_UnregisterOnDisconnect(void*);

void BSCompanionDirectConnection_UnregisterOnDisconnect(Object* apArg1)
{
    BSCompanionSocket_UnregisterOnDisconnect(&apArg1->m98);
}
}   // namespace f4m_141b0cde0

// @f4 0x141b0cdf0
// BSCompanionDirectConnection::SendCore   bscompaniondirectconnection.cpp:30
namespace f4m_141b0ce00 {
class DispatchInterface141b0ce00_27 {
public:

    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface141b0ce00_3b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t BSSocketError_NONE;

void BSCompanionDirectConnection_SendCore(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    if (!(arg2 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>((arg1 + 0x98));
            reinterpret_cast<DispatchInterface141b0ce00_27*>((arg1 + 0x98))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3);
            const uint32_t value411 = outputValue1;
            const uint32_t value451 = BSSocketError_NONE;
            if (!(value451 == value411)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg1);
                reinterpret_cast<DispatchInterface141b0ce00_3b*>(arg1)->Invoke();
            }
        }
    }
}
}   // namespace f4m_141b0ce00

// @f4 0x141b0ce40
// BSCompanionDirectConnection::ReceiveCore   bscompaniondirectconnection.cpp:53
namespace f4m_141b0ce50 {
class DispatchInterface141b0ce50_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface141b0ce50_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t BSSocketError_NONE;
extern uint32_t BSSocketError_TIMEDOUT;
extern uint32_t BSSocketError_WOULDBLOCK;

uint64_t BSCompanionDirectConnection_ReceiveCore(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0ce50_2a*>((arg1 + 0x98))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3, arg4);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4);
    if (value3 <= 0) {
        return callResult1;
    }
    const uint32_t value4 = outputValue1;
    const uint32_t value5 = BSSocketError_NONE;
    if (value5 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint32_t value6 = BSSocketError_TIMEDOUT;
    if (value6 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint32_t value7 = BSSocketError_WOULDBLOCK;
    if (value7 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141b0ce50_55*>(arg1)->Invoke();
    return callResult2;
}
}   // namespace f4m_141b0ce50

// @f4 0x141b0ceb0
// BSCompanionDirectConnection::Disconnect   bscompaniondirectconnection.cpp:74
namespace f4m_141b0cec0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void BSSocket_Disconnect(void*);

void BSCompanionDirectConnection_Disconnect(Object* apArg1)
{
    BSSocket_Disconnect(&apArg1->m98);
}
}   // namespace f4m_141b0cec0

// @f4 0x141b0cec0
// BSCompanionDirectConnection::`scalar deleting destructor'
namespace f4m_141b0ced0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Member_FUN_141b0d020
{
public:
    ~Member_FUN_141b0d020() throw();

    uint8_t data[0x20];
};

class Base_FUN_141b0ac70
{
public:
    virtual ~Base_FUN_141b0ac70() throw();

    uint8_t data[0x90];
};

class BSCompanionDirectConnection : public Base_FUN_141b0ac70
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    virtual ~BSCompanionDirectConnection() throw() {}
    void* BSCompanionDirectConnection_scalar_deleting_destructor(uint32_t flags);

    Member_FUN_141b0d020 member;    // 0x98
};

void* BSCompanionDirectConnection::BSCompanionDirectConnection_scalar_deleting_destructor(uint32_t flags)
{
    this->BSCompanionDirectConnection::~BSCompanionDirectConnection();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141b0ced0

// @f4 0x141b0cf40
// BSCompanionDirectConnection::IsConnected   bscompaniondirectconnection.h:34
namespace f4m_141b0cf50 {
// movzx eax, byte ptr [rcx + 0x100]. // src: reasoned name

unsigned char BSCompanionDirectConnection_IsConnected(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x100);
}
}   // namespace f4m_141b0cf50

// @f4 0x141b0cf50
// BSCompanionSocket::QConnected   bscompanionsocket.h:47
namespace f4m_141b0cf60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t unk68;
};

unsigned int BSCompanionSocket_QConnected(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_141b0cf60

// @f4 0x141b0cf60
// BSCompanionDirectConnection::RequiresKeepAlive   bscompaniondirectconnection.h:42
namespace f4m_141b0cf70 {
class BSCompanionDirectConnection;

bool BSCompanionDirectConnection_RequiresKeepAlive(const BSCompanionDirectConnection*)
{
    return true;
}
}   // namespace f4m_141b0cf70
