#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <windows.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1409fd120
// PipboyCompanionService::KillSDM   pipboycompanionservice.cpp:79
namespace f4m_1409fd130 {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct ShutdownSingleton {
    virtual ~ShutdownSingleton();
};

extern ShutdownSingleton* DAT_145a5fe10;  // the singleton

void BSCompanionService_Shutdown(ShutdownSingleton* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void PipboyCompanionService_KillSDM()
{
    BSCompanionService_Shutdown(DAT_145a5fe10);
    if (DAT_145a5fe10) {
        DAT_145a5fe10->~ShutdownSingleton();
        DAT_145a5fe10 = 0;
    }
}
}   // namespace f4m_1409fd130

// @f4 0x1409fd190
// PipboyCompanionService::PipboyCompanionService   pipboycompanionservice.cpp:104
namespace f4m_1409fd1a0 {
struct PipboyCompanionService;
struct Object2;
struct Object3;

struct PipboyCompanionService
{
    void* m0;
    uint8_t pad8[0x190];
    void* m198;
    void* m1a0;
    volatile bool bFullSyncDone;
    uint8_t pad1a9[0x3];
    volatile int UpdateSentThisFrame;
    unsigned char* pCachedMapData;
    unsigned int pCachedMapMemorySize;
    uint8_t pad1bc[0x4];
    Object3* spLocalMapTexture;
    unsigned char SerializationBuffer;
    PipboyCompanionService();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern unsigned char DAT_142d13000[];
extern unsigned char DAT_142d13030[];
extern unsigned char DAT_142d13048[];
extern float DAT_142c4b1ac;

void* PipboyCompanionService_InitializeSettings(void*);
void* BSCompanionService_ctor(void*);
void* LocalMapRendered_RegisterSink(void*);
void* LocalMapPostRendered_RegisterSink(void*);
void* BSByteBuffer_ctor(void*, int, float, void*);
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_dtor(void*);
Object2* NiTexture_CreateEmpty(void*, int, int);

PipboyCompanionService::PipboyCompanionService()
{
    int name;
    int name2;

    BSCompanionService_ctor(this);
    this->m0 = DAT_142d13000;
    this->m198 = DAT_142d13030;
    this->m1a0 = DAT_142d13048;
    this->bFullSyncDone = false;
    this->UpdateSentThisFrame = 0;
    this->pCachedMapData = 0;
    this->pCachedMapMemorySize = 0;
    this->spLocalMapTexture = 0;

    void* serializationName = BSFixedString_ctor(&name, "CompanionSerializationBuffer");
    BSByteBuffer_ctor(&this->SerializationBuffer, 0x100000, DAT_142c4b1ac, serializationName);
    BSFixedString_dtor(&name);

    LocalMapRendered_RegisterSink(&this->m198);
    LocalMapPostRendered_RegisterSink(&this->m1a0);

    void* mapName = BSFixedString_ctor(&name2, "CompanionMap");
    Object2* newTexture = NiTexture_CreateEmpty(mapName, false, false);
    if (this->spLocalMapTexture != (Object3*)newTexture)
    {
        Object3* oldTexture = this->spLocalMapTexture;
        if (newTexture != 0)
        {
            _InterlockedIncrement((long*)&newTexture->m8);
        }
        this->spLocalMapTexture = (Object3*)newTexture;
        if (oldTexture != 0)
        {
            if (_InterlockedDecrement((long*)&oldTexture->m8) == 0)
            {
                oldTexture->vf1();
            }
        }
    }
    BSFixedString_dtor(&name2);
    PipboyCompanionService_InitializeSettings(this);
}
}   // namespace f4m_1409fd1a0

// @f4 0x1409fd2c0
// PipboyCompanionService::~PipboyCompanionService   pipboycompanionservice.cpp:113
namespace f4m_1409fd2d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x190];
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    uint8_t pad1a8[0x18];
    Object3* m1c0; // +0x1c0
    unsigned char m1c8; // +0x1c8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d12fd0[];
extern unsigned char DAT_142d12fe8[];
extern unsigned char DAT_142d13000[];
extern unsigned char DAT_142d13030[];
extern unsigned char DAT_142d13048[];
void BSCompanionService_dtor(void*);
void LocalMapRendered_UnregisterSink(Object2*);
void LocalMapPostRendered_UnregisterSink(void*);
void BSByteBuffer_dtor(void*);

void PipboyCompanionService_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d13000;
    Object2* sub = (Object2*)&apArg1->m198;
    sub->m0 = DAT_142d13030;
    sub->m8 = DAT_142d13048;
    LocalMapRendered_UnregisterSink(sub);
    LocalMapPostRendered_UnregisterSink(&apArg1->m1a0);
    BSByteBuffer_dtor(&apArg1->m1c8);
    if (apArg1->m1c0 != 0)
    {
        Object3* value5 = apArg1->m1c0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m1c0->m8);
        if (count0 == 0)
        {
            value5->vf1();
        }
    }
    apArg1->m1a0 = DAT_142d12fe8;
    apArg1->m198 = DAT_142d12fd0;
    BSCompanionService_dtor(apArg1);
}
}   // namespace f4m_1409fd2d0

// @f4 0x1409fd9f0
// PipboyCompanionService::WriteInt   pipboycompanionservice.cpp:399
namespace f4m_1409fda00 {
// src: reasoned name (the first parameter is the unused writer). Writes the 32-bit value little-endian at the
// offset in the buffer.
void PipboyCompanionService_WriteInt(void* writer, int32_t value, uint32_t offset, uint8_t* buffer)
{
    buffer[offset] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 1] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 2] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 3] = (uint8_t)value;
}
}   // namespace f4m_1409fda00

// @f4 0x1409fda20
// PipboyCompanionService::WriteFloat   pipboycompanionservice.cpp:409
namespace f4m_1409fda30 {
// src: reasoned name (the first parameter is the unused writer). Writes the float's four bytes at the offset in the
// buffer.
void PipboyCompanionService_WriteFloat(void* writer, float value, uint32_t offset, uint8_t* buffer)
{
    const uint8_t* bytes = (const uint8_t*)&value;
    buffer[offset] = bytes[0];
    buffer[offset + 1] = bytes[1];
    buffer[offset + 2] = bytes[2];
    buffer[offset + 3] = bytes[3];
}
}   // namespace f4m_1409fda30

// @f4 0x1409fdd30
// PipboyCompanionService::InitializeSettings   pipboycompanionservice.cpp:119
namespace f4m_1409fdd40 {
// src: PC_PDB_2019 0x1409fdd40 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1436d4b40;
extern uint8_t DAT_142d12f70[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t PipboyCompanionService_SettingsVersionKeySC[];
extern uint8_t PipboyCompanionService_SettingsLangKeySC[];
uint8_t* BGSVersion_GetVersionNumber();
uint8_t* std_basic_string_op_assign(uint8_t*, uint8_t*);
uint8_t* Json_FastWriter_ctor(uint8_t*);
uint8_t* Json_Value_ctor(uint8_t*, uint8_t*);
uint8_t* Json_Value_ctor_2(uint8_t*, int32_t);
uint8_t* Json_Value_op_at(uint8_t*, uint8_t*);
uint8_t* BSFixedStringCS_QString(uint8_t*);
void Json_Value_dtor(uint8_t*);
void Json_Writer_dtor(uint8_t*);
void Json_Value_op_assign(uint8_t*, uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void PipboyCompanionService_InitializeSettings(uint8_t* self)
{
    uint64_t l88[5];
    uint64_t l60[6];
    uint64_t l30[5];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint8_t* r1;
    uint8_t* r2;
    uint8_t* r3;
    uint64_t t4;
    uint8_t* r5;
    uint8_t* r6;
    uint8_t* r7;
    uint8_t* r8;
    uint64_t t9;
    uint64_t r10;
    uint64_t t11;
    uint64_t t12;
    uint64_t t13;
    Json_Value_ctor_2(((uint8_t*)l30), 0);
    r0 = BSFixedStringCS_QString(PipboyCompanionService_SettingsVersionKeySC);
    r1 = BGSVersion_GetVersionNumber();
    r2 = Json_Value_ctor(((uint8_t*)l88), r1);
    r3 = Json_Value_op_at(((uint8_t*)l30), r0);
    Json_Value_op_assign(r3, r2);
    t4 = DAT_1436d4b40;
    r5 = BSFixedStringCS_QString(PipboyCompanionService_SettingsLangKeySC);
    r6 = Json_Value_ctor(((uint8_t*)l88), (uint8_t*)t4);
    r7 = Json_Value_op_at(((uint8_t*)l30), r5);
    Json_Value_op_assign(r7, r6);
    r8 = Json_FastWriter_ctor(((uint8_t*)l60));
    t9 = *(uint64_t*)(r8);
    r10 = ((uint64_t (*)(uint8_t*, uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x8))(r8, ((uint8_t*)l88), ((uint8_t*)l30));
    std_basic_string_op_assign((self + 0x20), (uint8_t*)r10);
    if ((*(uint64_t*)((uint8_t*)l88 + 0x18) >= (uint64_t)0x10)) {
        t11 = *(uint64_t*)((uint8_t*)l88);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t11, false);
        v0 = (uint8_t*)t11;
    } else {
        v0 = r6;
    }
    t12 = *(uint64_t*)((uint8_t*)l60 + 0x20);
    *(uint64_t*)((uint8_t*)l88 + 0x18) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l88 + 0x10) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l88) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)l60) = (uint64_t)DAT_142d12f70;
    if ((t12 >= (uint64_t)0x10)) {
        t13 = *(uint64_t*)((uint8_t*)l60 + 0x8);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t13, false);
        v1 = (uint8_t*)t13;
    } else {
        v1 = v0;
    }
    *(uint64_t*)((uint8_t*)l60 + 0x20) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l60 + 0x18) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l60 + 0x8) = (uint8_t)0x0;
    Json_Writer_dtor(((uint8_t*)l60));
    Json_Value_dtor(((uint8_t*)l30));
}
}   // namespace f4m_1409fdd40

// @f4 0x1409fded0
// PipboyCompanionService::SendCachedMapData   pipboycompanionservice.cpp:271
namespace f4m_1409fdee0 {
struct UpdateLock
{
    long ownerThread;
    long depth;

    void Release()
    {
        long previous = depth;
        long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(UpdateLock* lock, uint32_t spinCount);
void BSCompanionConnection_QueueMessageNoCopy(void* destination, const void* source, size_t size, uint8_t alignment);

struct UpdateGuard
{
    UpdateLock* lock;

    void Enter(UpdateLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

struct BufferUpdate
{
    void* dispatch;
    uint32_t state;
    UpdateLock updateLock;
    void* destination;
    uint8_t destinationState[0x170];
    volatile bool updatesDisabled;
    uint8_t sourceState[0x1f];
    const void* source;
    uint32_t sourceSize;
};

void PipboyCompanionService_SendCachedMapData(BufferUpdate* update)
{
    if (update->source && update->sourceSize > 0)
    {
        UpdateGuard guard;
        guard.Enter(&update->updateLock);
        if (update->destination && !update->updatesDisabled)
            BSCompanionConnection_QueueMessageNoCopy(update->destination, update->source, update->sourceSize, 4);
        guard.Leave();
    }
}
}   // namespace f4m_1409fdee0

// @f4 0x1409fe850
// PipboyCompanionService::`scalar deleting destructor'
namespace f4m_1409fe860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCompanionService_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyCompanionService_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCompanionService_dtor(apArg1, apArg2);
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
}   // namespace f4m_1409fe860

// @f4 0x1409fe8b0
// BSCompanionService<PipboyCompanionService>::Accept   bscompanionservice.inl:95
namespace f4m_1409fe8c0 {
// addr: 0x1409fe8c0
// src: reasoned from PC_PDB_2019 0x1409fe8c0, BSCompanionService<PipboyCompanionService>::Accept

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class Connection_1409fe8c0
{
public:
    virtual ~Connection_1409fe8c0();
    virtual void UnusedSlot1();
    virtual void Renew();
};

class Listener_1409fe8c0
{
public:
    virtual ~Listener_1409fe8c0();
    virtual Connection_1409fe8c0* AcceptConnection(bool& renewed);
};

struct SpinLock_1409fe8c0
{
    uint32_t owningThread;
    volatile long lockCount;
};

struct Backoff_1409fe8c0
{
    uint32_t n;
    Backoff_1409fe8c0() : n(0) {}
    void Wait()
    {
        if (n < 10000)
        {
            ++n;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

struct Service_1409fe8c0
{
    void* pVftable;
    uint32_t uiSingletonState;
    SpinLock_1409fe8c0 lock;
    Connection_1409fe8c0* pConnection;
    char pad20[0x20];
    Listener_1409fe8c0* pListener;
    char pad48[0x60];
    bool bShouldRun;

    static void BSCompanionService_Accept(Service_1409fe8c0* self);
};

extern "C" bool BSCompanionService_ProcessConnection(Service_1409fe8c0* self, Connection_1409fe8c0* pAccepted);

void Service_1409fe8c0::BSCompanionService_Accept(Service_1409fe8c0* self)
{
    do
    {
        bool renewed;
        Connection_1409fe8c0* pAccepted = self->pListener->AcceptConnection(renewed);

        if (renewed && self->pConnection != 0)
        {
            SpinLock_1409fe8c0& kLock = self->lock;
            const unsigned long threadId = GetCurrentThreadId();
            if (kLock.owningThread == threadId)
            {
                _InterlockedIncrement(&kLock.lockCount);
            }
            else
            {
                Backoff_1409fe8c0 kBackoff;
                while (_InterlockedCompareExchange(&kLock.lockCount, 1, 0) != 0)
                {
                    kBackoff.Wait();
                }
                kLock.owningThread = threadId;
                _mm_mfence();
            }

            if (self->pConnection != 0)
            {
                self->pConnection->Renew();
            }

            const long count = kLock.lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                kLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock.lockCount, 0, count);
            }
            else
            {
                _InterlockedDecrement(&kLock.lockCount);
            }
        }

        if (pAccepted != 0)
        {
            if (!BSCompanionService_ProcessConnection(self, pAccepted))
            {
                delete pAccepted;
            }
        }
    }
    while (self->bShouldRun);
}
}   // namespace f4m_1409fe8c0

// @f4 0x1409fe9d0
// BSCompanionService<PipboyCompanionService>::CloseConnections   bscompanionservice.inl:288
namespace f4m_1409fe9e0 {
struct ManagedObject1409fe9e0_1409fe9e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Container1409fe9e0_1409fe9e0
{
    uint64_t unk00;
    uint64_t unk08;
    BSSpinLock lock;
    uint64_t unk18_ptr;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

void BSCompanionService_CloseConnections(Container1409fe9e0_1409fe9e0* container)
{
    if (container->unk18_ptr == 0)
        return;

    BSSpinLock* lock = (BSSpinLock*)((char*)container + 0xc);
    BSSpinLock_Lock(lock, 0);

    ManagedObject1409fe9e0_1409fe9e0* object = (ManagedObject1409fe9e0_1409fe9e0*)container->unk18_ptr;
    if (object != nullptr)
        object->unk10();

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_1409fe9e0

// @f4 0x1409feb30
// BSCompanionService<PipboyCompanionService>::Initialize   bscompanionservice.inl:49
namespace f4m_1409feb40 {
struct Object;

struct Member48_Object
{
	char data[0x60];
};

struct Memberb0_Object
{
	char data[0x70];
};

struct Member120_Object
{
	char data[0x70];
};

struct Object
{
	char pad00[0x48];
	Member48_Object k48;
	unsigned char ua8;
	char pada9[0x7];
	Memberb0_Object kb0;
	Member120_Object k120;
	unsigned char u190;
};

extern char DAT_142d130a8[];
extern char DAT_142d130c8[];
extern char DAT_142d130e8[];
void BSCompanionService_ServiceThreadFunc();
void BSCompanionThread_Start(void*, void*, Object*, void*);
void BSCompanionService_ReceiveThreadFunc();
void BSCompanionService_SendThreadFunc();

void BSCompanionService_Initialize(Object* apThis)
{
	apThis->ua8 = 1;
	apThis->u190 = 0;
	BSCompanionThread_Start(&apThis->k48, BSCompanionService_ServiceThreadFunc, apThis, DAT_142d130a8);
	BSCompanionThread_Start(&apThis->kb0, BSCompanionService_ReceiveThreadFunc, apThis, DAT_142d130c8);
	BSCompanionThread_Start(&apThis->k120, BSCompanionService_SendThreadFunc, apThis, DAT_142d130e8);
}
}   // namespace f4m_1409feb40

// @f4 0x1409febc0
// BSCompanionService<PipboyCompanionService>::KillSDM   bscompanionservice.inl:31
namespace f4m_1409febd0 {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct ShutdownSingleton {
    virtual ~ShutdownSingleton();
};

extern ShutdownSingleton* DAT_145a5fe10;  // the singleton

void BSCompanionService_Shutdown(ShutdownSingleton* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void BSCompanionService_KillSDM()
{
    BSCompanionService_Shutdown(DAT_145a5fe10);
    if (DAT_145a5fe10) {
        DAT_145a5fe10->~ShutdownSingleton();
        DAT_145a5fe10 = 0;
    }
}
}   // namespace f4m_1409febd0

// @f4 0x1409fedf0
// BSCompanionService<PipboyCompanionService>::ProcessEvent   bscompanionservice.inl:253
namespace f4m_1409fee00 {
class PipboyCompanionService;

void BSCompanionConnection_End(void* object) throw();

// src: RTTI (class name)
template <class T>
class BSCompanionService
{
public:
    virtual ~BSCompanionService() {}
    virtual uint32_t BSCompanionService_ProcessEvent();
    virtual void Unknown10() = 0;
    virtual void Notify() = 0;      // 0x18

    char pad08[0x10];
    void* object;                   // 0x18
    char pad20[0x190 - 0x20];
    bool flag;                      // 0x190
};

template <class T>
uint32_t BSCompanionService<T>::BSCompanionService_ProcessEvent()
{
    BSCompanionConnection_End(object);
    flag = true;
    Notify();
    return 0;
}

template class BSCompanionService<PipboyCompanionService>;
}   // namespace f4m_1409fee00

// @f4 0x1409feeb0
// BSCompanionService<PipboyCompanionService>::ReceiveThreadFunc   bscompanionservice.inl:137
namespace f4m_1409feec0 {
extern void BSCompanionConnection_ReceiveRoutine(void* workItem);
extern DWORD (*imp_WaitForSingleObject)(HANDLE handle, DWORD milliseconds);
extern BOOL (*imp_ReleaseSemaphore)(HANDLE semaphore, LONG releaseCount, LPLONG previousCount);

struct WorkerState_1409feec0
{
    uint8_t unk00[0x18];   
    void* workItem;        
    uint8_t unk20[0x88];   
    uint8_t running;       
    uint8_t unka9[0x67];   
    void* waitHandle;      
    void* semaphore;       
};

int BSCompanionService_ReceiveThreadFunc(WorkerState_1409feec0* state)
{
    while (state->running != 0)
    {
        imp_WaitForSingleObject(state->waitHandle, INFINITE);
        if (state->running == 0)
            break;
        BSCompanionConnection_ReceiveRoutine(state->workItem);
        imp_ReleaseSemaphore(state->semaphore, 1, NULL);
    }
    return 0;
}
}   // namespace f4m_1409feec0

// @f4 0x1409fef20
// BSCompanionService<PipboyCompanionService>::SendThreadFunc   bscompanionservice.inl:170
namespace f4m_1409fef30 {
extern "C" void* imp_WaitForSingleObject;
extern "C" void* imp_ReleaseSemaphore;
extern "C" void BSCompanionConnection_SendRoutine(void* self);

struct Cls_1409fef30 {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x88];
    uint8_t unk_a8;
    uint8_t unk_a9[0xd7];
    void* unk180;
    void* unk188;
};

extern "C" uint32_t BSCompanionService_SendThreadFunc(Cls_1409fef30* self)
{
    if (self->unk_a8 != 0) {
        do {
            reinterpret_cast<uint32_t(__stdcall*)(void*, uint32_t)>(imp_WaitForSingleObject)(self->unk180, 0xFFFFFFFFU);
            if (self->unk_a8 == 0) {
                break;
            }
            BSCompanionConnection_SendRoutine(self->unk18);
            reinterpret_cast<int(__stdcall*)(void*, int, int)>(imp_ReleaseSemaphore)(self->unk188, 1, 0);
        } while (self->unk_a8 != 0);
    }
    return 0;
}
}   // namespace f4m_1409fef30

// @f4 0x1409fef90
// BSCompanionService<PipboyCompanionService>::ServiceThreadFunc   bscompanionservice.inl:123
namespace f4m_1409fefa0 {
void BSCompanionService_Accept();

int BSCompanionService_ServiceThreadFunc()
{
    BSCompanionService_Accept();
    return 0;
}
}   // namespace f4m_1409fefa0

// @f4 0x142a77260
// `dynamic initializer for 'PipboyCompanionService::CommandArgumentsKeySC''   pipboycompanionservice.cpp:55
namespace f4m_142a77270 {
class BSFixedString;

extern BSFixedString PipboyCompanionService_CommandArgumentsKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_CommandArgumentsKeySC();
extern int atexit_f(void (*cleanup)());

void init_CommandArgumentsKeySC()
{
    BSFixedStringCS_ctor(&PipboyCompanionService_CommandArgumentsKeySC, "args");
    atexit_f(destroy_CommandArgumentsKeySC);
}
}   // namespace f4m_142a77270

// @f4 0x142a77290
// `dynamic initializer for 'PipboyCompanionService::CommandIdKeySC''   pipboycompanionservice.cpp:53
namespace f4m_142a772a0 {
extern unsigned char PipboyCompanionService_CommandIdKeySC[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_CommandIdKeySC();

void init_CommandIdKeySC()
{
    BSFixedStringCS_ctor(PipboyCompanionService_CommandIdKeySC, "id");
    atexit_f(destroy_CommandIdKeySC);
}
}   // namespace f4m_142a772a0

// @f4 0x142a772c0
// `dynamic initializer for 'PipboyCompanionService::CommandTypeKeySC''   pipboycompanionservice.cpp:54
namespace f4m_142a772d0 {
class BSFixedString;

extern BSFixedString PipboyCompanionService_CommandTypeKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_CommandTypeKeySC();
extern int atexit_f(void (*cleanup)());

void init_CommandTypeKeySC()
{
    BSFixedStringCS_ctor(&PipboyCompanionService_CommandTypeKeySC, "type");
    atexit_f(destroy_CommandTypeKeySC);
}
}   // namespace f4m_142a772d0

// @f4 0x142a773b0
// `dynamic initializer for 'PipboyCompanionService::SettingsLangKeySC''   pipboycompanionservice.cpp:58
namespace f4m_142a773c0 {
class BSFixedString;

extern BSFixedString PipboyCompanionService_SettingsLangKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_SettingsLangKeySC();
extern int atexit_f(void (*cleanup)());

void init_SettingsLangKeySC()
{
    BSFixedStringCS_ctor(&PipboyCompanionService_SettingsLangKeySC, "lang");
    atexit_f(destroy_SettingsLangKeySC);
}
}   // namespace f4m_142a773c0

// @f4 0x142a773e0
// `dynamic initializer for 'PipboyCompanionService::SettingsVersionKeySC''   pipboycompanionservice.cpp:57
namespace f4m_142a773f0 {
class BSFixedString;

extern BSFixedString PipboyCompanionService_SettingsVersionKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_SettingsVersionKeySC();
extern int atexit_f(void (*cleanup)());

void init_SettingsVersionKeySC()
{
    BSFixedStringCS_ctor(&PipboyCompanionService_SettingsVersionKeySC, "version");
    atexit_f(destroy_SettingsVersionKeySC);
}
}   // namespace f4m_142a773f0

// @f4 0x142bc7940
// `dynamic atexit destructor for 'PipboyCompanionService::CommandArgumentsKeySC''
namespace f4m_142bc7950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandArgumentsKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_CommandArgumentsKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandArgumentsKeySC); }
}   // namespace f4m_142bc7950

// @f4 0x142bc7950
// `dynamic atexit destructor for 'PipboyCompanionService::CommandIdKeySC''
namespace f4m_142bc7960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandIdKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_CommandIdKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandIdKeySC); }
}   // namespace f4m_142bc7960

// @f4 0x142bc7960
// `dynamic atexit destructor for 'PipboyCompanionService::CommandTypeKeySC''
namespace f4m_142bc7970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_CommandTypeKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandTypeKeySC); }
}   // namespace f4m_142bc7970

// @f4 0x142bc7970
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7980 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc7980() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc7980

// @f4 0x142bc7a00
// `dynamic atexit destructor for 'PipboyCompanionService::SettingsLangKeySC''
namespace f4m_142bc7a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_SettingsLangKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_SettingsLangKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_SettingsLangKeySC); }
}   // namespace f4m_142bc7a10

// @f4 0x142bc7a10
// `dynamic atexit destructor for 'PipboyCompanionService::SettingsVersionKeySC''
namespace f4m_142bc7a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_SettingsVersionKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_SettingsVersionKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_SettingsVersionKeySC); }
}   // namespace f4m_142bc7a20
