#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"
#include <winsock2.h>
#include <string.h>
#include <functional>
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141b09d30
// BSCompanionAutodiscover::BSCompanionAutodiscover   bscompanionautodiscover.cpp:39
namespace f4m_141b09d40 {
extern "C" void* DAT_142e0a538;
extern "C" void* DAT_145aa46f0;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

struct BSCompanionAutodiscover_141b09d40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[12];
    uint8_t unk78;
};

extern "C" BSCompanionAutodiscover_141b09d40* BSCompanionAutodiscover_ctor(BSCompanionAutodiscover_141b09d40* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145aa46f0 = p - 8;
    } else {
        DAT_145aa46f0 = nullptr;
    }
    self->vtable = &DAT_142e0a538;
    BSUDPSocket_ctor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSCompanionThread_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk78 = 0;
    return self;
}
}   // namespace f4m_141b09d40

// @f4 0x141b09d90
// BSCompanionAutodiscover::~BSCompanionAutodiscover   bscompanionautodiscover.cpp:42
namespace f4m_141b09da0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern unsigned __int64 DAT_145aa46f0;
extern void* DAT_142e0a538[];
unsigned __int64 BSThread_dtor(void*);

void BSCompanionAutodiscover_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e0a538;
	unsigned __int64 r0 = BSThread_dtor(&apThis->k18);
	unsigned __int64 v0 = r0;
	DAT_145aa46f0 = 0;
}
}   // namespace f4m_141b09da0

// @f4 0x141b09dc0
// BSCompanionAutodiscover::InitSDM   bscompanionautodiscover.cpp:24
namespace f4m_141b09dd0 {
struct Object_141b09dd0
{
    void* unk00;                 
    void* unk08;                 
    void* unk10;                 
    void* unk18;                 
    void* unk20;                 
    void* unk28;                 
    void* unk30;                 
    void* unk38;                 
    void* unk40;                 
    void* unk48;                 
    void* unk50;                 
    void* unk58;                 
    void* unk60;                 
    void* unk68;                 
    void* unk70;                 
    uint8_t unk78;               
};

extern Object_141b09dd0* DAT_145aa46f0;
extern Object_141b09dd0 DAT_145b59770;
extern void* DAT_145b59780;
extern void* DAT_145b59788;
extern uint8_t DAT_145b597e8;
extern void* DAT_142e0a538;
extern const char DAT_142e0a550;

void BSUDPSocket_ctor(void* arg);
void* BSCompanionThread_ctor(uint8_t* arg);
void BSCompanionAutodiscover_sRun();
void BSCompanionThread_Start(void* a, void* b, void* c, const char* name);

void BSCompanionAutodiscover_InitSDM()
{
    Object_141b09dd0* obj = DAT_145aa46f0;
    if (obj == 0)
    {
        void* vtable = &DAT_142e0a538;
        obj = &DAT_145b59770;
        void* p80 = &DAT_145b59780;
        DAT_145aa46f0 = obj;
        DAT_145b59770.unk00 = vtable;
        BSUDPSocket_ctor(p80);
        BSCompanionThread_ctor((uint8_t*)&DAT_145b59788);
        DAT_145b597e8 = 0;
        DAT_145aa46f0 = obj;
    }
    obj->unk78 = 1;
    BSCompanionThread_Start((char*)obj + 0x18, (void*)&BSCompanionAutodiscover_sRun, obj, &DAT_142e0a550);
}
}   // namespace f4m_141b09dd0

// @f4 0x141b09e40
// BSCompanionAutodiscover::KillSDM   bscompanionautodiscover.cpp:31
namespace f4m_141b09e50 {
uint64_t BSCompanionThread_Close(uint64_t);
class DispatchInterface141b09e50_29 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_145aa46f0;

uint64_t BSCompanionAutodiscover_KillSDM()
{
    const uint64_t value1 = DAT_145aa46f0;
    *reinterpret_cast<uint8_t*>((value1 + 0x18) + 0x60) = 0;
    const uint64_t callResult1 = BSCompanionThread_Close((value1 + 0x18));
    const uint64_t value4 = DAT_145aa46f0;
    if (value4 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141b09e50_29*>(value4)->Invoke(0);
    DAT_145aa46f0 = 0;
    return callResult2;
}
}   // namespace f4m_141b09e50

// @f4 0x141b09e90
// BSCompanionAutodiscover::SetIsBusy   bscompanionautodiscover.cpp:148
namespace f4m_141b09ea0 {
// src: reasoned; the global at 0x145aa46f0 keeps a flag byte at +0x79
struct Manager_145aa46f0 {
    char unk00[0x79];
    char flag;  // 79
};

extern Manager_145aa46f0* DAT_145aa46f0;

// src: reasoned; sets the global manager flag byte when the manager exists. Name unknown.
void BSCompanionAutodiscover_SetIsBusy(char value)
{
    Manager_145aa46f0* manager = DAT_145aa46f0;
    if (manager) {
        manager->flag = value;
    }
}
}   // namespace f4m_141b09ea0

// @f4 0x141b09eb0
// BSCompanionAutodiscover::Initialize   bscompanionautodiscover.cpp:46
namespace f4m_141b09ec0 {
void* BSCompanionThread_Start(void* thread, void* function, void* context, const char* name);
void BSCompanionAutodiscover_sRun();

// src: reasoned layout: the discovery object (thread at +0x18, running flag at +0x78)
struct Discovery_141b09ec0 {
    char unk00[0x18];
    char thread[0x60];  // 18
    bool running;       // 78
};

// src: a string in the executable ("Auto-discover"); starts the discovery thread. Name unknown.
void* BSCompanionAutodiscover_Initialize(Discovery_141b09ec0* discovery)
{
    discovery->running = true;
    return BSCompanionThread_Start(discovery->thread, (void*)BSCompanionAutodiscover_sRun, discovery, "Auto-discover");
}
}   // namespace f4m_141b09ec0

// @f4 0x141b09ee0
// BSCompanionAutodiscover::Shutdown   bscompanionautodiscover.cpp:53
namespace f4m_141b09ef0 {
void BSCompanionThread_Close(void* thread);

// src: reasoned layout: the discovery object (thread at +0x18, running flag at +0x78)
struct Discovery_141b09ef0 {
    char unk00[0x18];
    char thread[0x60];  // 18
    bool running;       // 78
};

// src: reasoned; clears the running flag and stops the discovery thread. Name unknown.
void BSCompanionAutodiscover_Shutdown(Discovery_141b09ef0* discovery)
{
    discovery->running = false;
    BSCompanionThread_Close(discovery->thread);
}
}   // namespace f4m_141b09ef0

// @f4 0x141b09f00
// BSCompanionAutodiscover::WaitForRequest   bscompanionautodiscover.cpp:60
namespace f4m_141b09f10 {
struct Message141b09f10 {
    uint64_t data[2];
};

extern uint32_t BSSocketError_NONE;  // the message that is always handled
extern uint32_t BSSocketError_WOULDBLOCK;  // ignored messages
extern uint32_t BSSocketError_TIMEDOUT;
extern uint32_t BSSocketError_CONNRESET;

// Wait for the next message on a queue; returns the message id.
uint32_t* BSUDPSocket_Receive(void* queue, uint32_t* key, void* buffer, uint32_t bufferSize, uint64_t* timeout, Message141b09f10* message);

struct MessageThread141b09f10 {
    void* vftable;     // 00
    char pad08[8];
    char queue[0x68];  // 10
    bool running;      // 78

    void BSCompanionAutodiscover_WaitForRequest();
};
// Handle one message.
void BSCompanionAutodiscover_RespondToRequest(MessageThread141b09f10* thread, Message141b09f10* message);

// Wait for the next message, skipping the ignored ones, and handle it while the thread runs.
void MessageThread141b09f10::BSCompanionAutodiscover_WaitForRequest()
{
    uint32_t key;
    uint64_t timeout = 0;
    for (;;)
    {
        char buffer[0x80];
        Message141b09f10 message;
        uint32_t id = *BSUDPSocket_Receive(queue, &key, buffer, sizeof(buffer), &timeout, &message);
        if (!running)
        {
            return;
        }
        if (BSSocketError_NONE != id && (BSSocketError_WOULDBLOCK == id || BSSocketError_TIMEDOUT == id || BSSocketError_CONNRESET == id))
        {
            continue;
        }
        if (running)
        {
            BSCompanionAutodiscover_RespondToRequest(this, &message);
        }
        return;
    }
}
}   // namespace f4m_141b09f10

// @f4 0x141b09fb0
// BSCompanionAutodiscover::RespondToRequest   bscompanionautodiscover.cpp:83
namespace f4m_141b09fc0 {
// src: PDB 1.10.155 - the reply is built as a JSON object and written to a string
struct JsonValue
{
    unsigned __int64 data[5];
};

struct JsonWriter;

// src: PDB 1.10.155
struct JsonStyledWriter
{
    void* vtable;
    unsigned __int64 data[13];
};

// src: PDB 1.10.155
struct sockaddr_in
{
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    char sin_zero[8];
};

// src: PDB 1.10.155
struct BSSocketError
{
    int PlatformCode;
};

extern BSFixedString BSCompanionAutodiscover_IS_BUSY_KEY;   // IS_BUSY_KEY  // src: PDB 1.10.155
extern BSFixedString BSCompanionAutodiscover_MACHINE_TYPE_KEY;   // MACHINE_TYPE_KEY  // src: PDB 1.10.155
extern const char DAT_142e0a560[];    // "PC"
extern unsigned char DAT_1438cc980[]; // MemoryManager buffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;        // MemoryManager init fence  // src: PDB 1.10.155

extern "C" void* Json_Value_ctor(void* value, int type);
extern "C" void* Json_Value_ctor_2(void* value, bool valueBool);
extern "C" void* Json_Value_ctor_3(void* value, const char* text);
extern "C" void* Json_Value_op_at(void* value, const char* key);
extern "C" void* Json_Value_op_assign(void* destination, void* source);
extern "C" void Json_Value_dtor(void* value);
extern "C" void* Json_StyledWriter_ctor(void* writer);
extern "C" void Json_StyledWriter_dtor(void* writer);
extern "C" const char* BSFixedString_QString(const void* key);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool clear);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern "C" void BSUDPSocket_Send(const void* socket, void* error, const char* data, int length, sockaddr_in address);

// Short replies live inline; long ones come from the game heap.
struct ReplyString
{
    union
    {
        char buffer[16];
        char* ptr;
    };
    unsigned __int64 length;
    unsigned __int64 capacity;
};

// src: PDB 1.10.155
struct BSUDPSocket
{
    void* vtable;
};

// src: PDB 1.10.155
class BSCompanionAutodiscover
{
public:
    void RespondToRequest(const sockaddr_in& clientAddr) const; // src: PC_PDB_2019 0x141b09fc0

private:
    char reserved0[0x10];
    BSUDPSocket Socket;
    char reserved1[0x60];
    bool bShouldRun;
    bool bIsBusy;
};

void BSCompanionAutodiscover::RespondToRequest(const sockaddr_in& clientAddr) const
{
    JsonValue jsonReply;
    ReplyString reply;
    JsonValue busyValue;
    JsonValue machineValue;
    sockaddr_in remoteAddr;
    JsonStyledWriter writer;
    BSSocketError error;

    Json_Value_ctor(&jsonReply, 0);
    bool isBusy = bIsBusy;
    const char* busyKey = BSFixedString_QString(&BSCompanionAutodiscover_IS_BUSY_KEY);
    void* busy = Json_Value_ctor_2(&busyValue, isBusy);
    Json_Value_op_assign(Json_Value_op_at(&jsonReply, busyKey), busy);

    const char* machineKey = BSFixedString_QString(&BSCompanionAutodiscover_MACHINE_TYPE_KEY);
    void* machine = Json_Value_ctor_3(&machineValue, DAT_142e0a560);
    Json_Value_op_assign(Json_Value_op_at(&jsonReply, machineKey), machine);

    void* writerThis = Json_StyledWriter_ctor(&writer);
    void* vtable = *reinterpret_cast<void**>(writerThis);
    typedef void (__fastcall *WriteFn)(void*, char*, const void*);
    WriteFn writeFn = (reinterpret_cast<WriteFn*>(vtable))[1];
    writeFn(writerThis, reply.buffer, &jsonReply);
    Json_StyledWriter_dtor(&writer);

    remoteAddr = clientAddr;
    char* data = reply.capacity >= 16 ? reply.ptr : reply.buffer;
    BSUDPSocket_Send(&Socket, &error, data, static_cast<int>(reply.length), remoteAddr);

    if (reply.capacity >= 16)
    {
        char* block = reply.ptr;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, block, false);
    }
    reply.capacity = 15;
    reply.length = 0;
    reply.buffer[0] = 0;

    Json_Value_dtor(&jsonReply);
}
}   // namespace f4m_141b09fc0

// @f4 0x141b0a140
// BSCompanionAutodiscover::Run   bscompanionautodiscover.cpp:105
namespace f4m_141b0a150 {
extern unsigned BSSocketError_WOULDBLOCK;  // BSSocketError::WOULDBLOCK.PlatformCode
extern unsigned BSSocketError_CONNRESET;  // BSSocketError::CONNRESET.PlatformCode
extern unsigned BSSocketError_TIMEDOUT;  // BSSocketError::TIMEDOUT.PlatformCode
extern unsigned BSSocketError_NONE;  // BSSocketError::NONE.PlatformCode

// src: PDB 1.10.155
class BSSocketError
{
public:
    BSSocketError() {}
    BSSocketError(const BSSocketError& other) : PlatformCode(other.PlatformCode) {}

    int PlatformCode;
};

// src: PDB 1.10.155
class BSUDPSocket
{
public:
    BSSocketError Receive(char* buffer, int length, unsigned __int64& bytesReceived, sockaddr_in& clientAddr) const;

    void* m_handle;  // 0x00
};

// src: PC_PDB_2019 0x141b0a150
class BSCompanionAutodiscover
{
public:
    void Run();
    void RespondToRequest(const sockaddr_in& clientAddr) const;

private:
    void* m_vftable;            // 0x00
    char m_singleton[8];        // 0x08
    BSUDPSocket Socket;         // 0x10
    char m_thread[0x60];        // 0x18
    bool bShouldRun;            // 0x78
    volatile bool bIsBusy;      // 0x79
};

void BSCompanionAutodiscover::Run()
{
    if (!bShouldRun)
        return;

    sockaddr_in clientAddr;
    char buffer[128];
    unsigned __int64 bytesReceived;

    while (bShouldRun)
    {
        bytesReceived = 0;

        int platformCode;

        do
        {
            platformCode = Socket.Receive(buffer, 128, bytesReceived, clientAddr).PlatformCode;

            if (!bShouldRun)
                return;
        }
        while (BSSocketError_NONE != platformCode
               && (BSSocketError_WOULDBLOCK == platformCode || BSSocketError_TIMEDOUT == platformCode
                   || BSSocketError_CONNRESET == platformCode));

        if (!bShouldRun)
            return;

        RespondToRequest(clientAddr);
    }
}
}   // namespace f4m_141b0a150

// @f4 0x141b0a210
// BSCompanionAutodiscover::sRun   bscompanionautodiscover.cpp:116
namespace f4m_141b0a220 {
void BSCompanionAutodiscover_Run();

int BSCompanionAutodiscover_sRun()
{
    BSCompanionAutodiscover_Run();
    return 0;
}
}   // namespace f4m_141b0a220

// @f4 0x141b0a310
// BSCompanionAutodiscover::`scalar deleting destructor'
namespace f4m_141b0a320 {
extern "C" void* DAT_142e0a538;
extern "C" void BSThread_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" void* DAT_145aa46f0;

struct BSCompanionAutodiscover_141b0a320 {
    void* vtable;
    uint64_t unk08[2];
    uint64_t unk18;
};

extern "C" BSCompanionAutodiscover_141b0a320* BSCompanionAutodiscover_scalar_deleting_destructor(BSCompanionAutodiscover_141b0a320* self, uint32_t flags)
{
    self->vtable = &DAT_142e0a538;
    BSThread_dtor(&self->unk18);
    DAT_145aa46f0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b0a320

// @f4 0x141b0a380
// BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>::Create   bstsingleton.h:217
namespace f4m_141b0a390 {
extern const unsigned char DAT_142e0a538[];
extern unsigned char DAT_145b59770[];
extern unsigned char DAT_145b59780[];
extern unsigned char DAT_145aa46f0[];
extern unsigned char DAT_145b59788[];
extern unsigned char DAT_145b597e8[];

void BSUDPSocket_ctor(void*);
unsigned char* BSCompanionThread_ctor(unsigned char*);

void* BSTSingletonSDMOpStaticBuffer_Create(void* apArg1)
{
    void* __restrict instance = DAT_145b59770;
    void* vftable = const_cast<unsigned char*>(DAT_142e0a538);
    void* __restrict threadData = DAT_145b59780;
    *reinterpret_cast<void**>(DAT_145aa46f0) = instance;
    *reinterpret_cast<void**>(instance) = vftable;
    BSUDPSocket_ctor(threadData);
    BSCompanionThread_ctor(DAT_145b59788);
    *reinterpret_cast<char*>(DAT_145b597e8) = 0;
    return instance;
}
}   // namespace f4m_141b0a390

// @f4 0x141b0a3e0
// BSTSingletonSDM<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b0a3f0 {
extern "C" void* DAT_142e0a538;
extern "C" void* DAT_145aa46f0;
extern "C" void* DAT_145b59770;
extern "C" char DAT_145b59780;
extern "C" char DAT_145b59788;
extern "C" uint8_t DAT_145b597e8;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

extern "C" void BSTSingletonSDM_InitSDM()
{
    if (DAT_145aa46f0 != nullptr) {
        return;
    }
    void* rbx = &DAT_145b59770;
    DAT_145aa46f0 = rbx;
    DAT_145b59770 = &DAT_142e0a538;
    BSUDPSocket_ctor(&DAT_145b59780);
    BSCompanionThread_ctor(&DAT_145b59788);
    DAT_145aa46f0 = rbx;
    DAT_145b597e8 = 0;
}
}   // namespace f4m_141b0a3f0

// @f4 0x141b0a440
// BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b0a450 {
extern "C" void* DAT_142e0a538;
extern "C" void* DAT_145aa46f0;
extern "C" void* DAT_145b59770;
extern "C" char DAT_145b59780;
extern "C" char DAT_145b59788;
extern "C" uint8_t DAT_145b597e8;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

extern "C" void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145aa46f0 != nullptr) {
        return;
    }
    void* rbx = &DAT_145b59770;
    DAT_145aa46f0 = rbx;
    DAT_145b59770 = &DAT_142e0a538;
    BSUDPSocket_ctor(&DAT_145b59780);
    BSCompanionThread_ctor(&DAT_145b59788);
    DAT_145aa46f0 = rbx;
    DAT_145b597e8 = 0;
}
}   // namespace f4m_141b0a450

// @f4 0x141b0a4a0
// BSTSingletonSDM<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b0a4b0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145aa46f0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145aa46f0) {
        DAT_145aa46f0->Destroy(false);
        DAT_145aa46f0 = nullptr;
    }
}
}   // namespace f4m_141b0a4b0

// @f4 0x141b0a4d0
// BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b0a4e0 {
// BSCompanionAutodiscover: the singleton object (destroyed through its virtual destructor).
class BSCompanionAutodiscover {
public:
    virtual ~BSCompanionAutodiscover();
};

extern BSCompanionAutodiscover* g_145aa46f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>
struct BSCompanionAutodiscoverSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSCompanionAutodiscoverSDMBase::KillSDM()
{
    if (g_145aa46f0) {
        g_145aa46f0->~BSCompanionAutodiscover();
        g_145aa46f0 = nullptr;
    }
}
}   // namespace f4m_141b0a4e0

// @f4 0x142aec760
// `dynamic initializer for 'BSCompanionAutodiscover::IS_BUSY_KEY''   bscompanionautodiscover.cpp:19
namespace f4m_142aec770 {
class BSFixedString;

extern BSFixedString BSCompanionAutodiscover_IS_BUSY_KEY;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_IS_BUSY_KEY();

// src: The initializer's string literal supplies the name.
void InitializeIsBusyFixedString()
{
    BSFixedString_ctor(&BSCompanionAutodiscover_IS_BUSY_KEY, "IsBusy");
    atexit_f(destroy_IS_BUSY_KEY);
}
}   // namespace f4m_142aec770

// @f4 0x142aec790
// `dynamic initializer for 'BSCompanionAutodiscover::MACHINE_TYPE_KEY''   bscompanionautodiscover.cpp:20
namespace f4m_142aec7a0 {
class BSFixedString;

extern BSFixedString BSCompanionAutodiscover_MACHINE_TYPE_KEY;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MACHINE_TYPE_KEY();

// src: The initializer's string literal supplies the name.
void InitializeMachineTypeFixedString()
{
    BSFixedString_ctor(&BSCompanionAutodiscover_MACHINE_TYPE_KEY, "MachineType");
    atexit_f(destroy_MACHINE_TYPE_KEY);
}
}   // namespace f4m_142aec7a0

// @f4 0x142bfd120
// `dynamic atexit destructor for 'BSCompanionAutodiscover::IS_BUSY_KEY''
namespace f4m_142bfd130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSCompanionAutodiscover_IS_BUSY_KEY;
void BSFixedString_dtor(void *object);

void destroy_IS_BUSY_KEY() { BSFixedString_dtor(&BSCompanionAutodiscover_IS_BUSY_KEY); }
}   // namespace f4m_142bfd130

// @f4 0x142bfd130
// `dynamic atexit destructor for 'BSCompanionAutodiscover::MACHINE_TYPE_KEY''
namespace f4m_142bfd140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSCompanionAutodiscover_MACHINE_TYPE_KEY;
void BSFixedString_dtor(void *object);

void destroy_MACHINE_TYPE_KEY() { BSFixedString_dtor(&BSCompanionAutodiscover_MACHINE_TYPE_KEY); }
}   // namespace f4m_142bfd140
