#include "f4_common.h"
#include <winsock2.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <functional>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <windows.h>
#include <emmintrin.h>
#include <type_traits>
#include <atomic>
#include <vector>
#include <memory>

// @f4 0x141b0ab60
// BSCompanionConnection::BSCompanionConnection   bscompanionconnection.cpp:38
namespace f4m_141b0ab70 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* apAttributes, long aiInitialCount,
                                                                  long aiMaximumCount, const char* apName);

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);
void* MemoryManager_Allocate(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* GameHeapAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, auiSize, 0, false);
}

extern SettingT<INISettingCollection> iReceiveBufferInitialSize;
extern const float BSByteBuffer_EXPAND_BY_MIN_REQUIRED;
extern const BSFixedString BSByteBuffer_DEFAULT_NAME;

// A spin lock that starts out unowned.
struct BSSpinLockInit : public BSSpinLock {
    BSSpinLockInit()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class BSPrecisionTimer {
public:
    BSPrecisionTimer() : iStartTime(0), iLastTime(0) {}

    __int64 iStartTime;
    __int64 iLastTime;
};

class BSSemaphore {
public:
    BSSemaphore() : hSemaphore(CreateSemaphoreA(0, 0, 0x400, 0)) {}

    void* hSemaphore;
};

template <class T>
class BSTList {
public:
    BSTList() : pHead(0) {}

    void* pHead;
};

class BSByteBuffer {
public:
    BSByteBuffer(unsigned __int64 auiInitialSize, float afGrowFactor, const BSFixedString& arName);

    uint64_t unk00[6];
};

// The interface of a stored callable, in the order the standard library lays it out.
class ReceiveCallbackBase {
public:
    virtual ReceiveCallbackBase* Copy(void* apWhere) = 0;
    virtual ReceiveCallbackBase* Move(void* apWhere) = 0;
    virtual void Call(unsigned char*& arData, unsigned __int64& arSize, unsigned __int64& arConsumed) = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool abDeallocate) = 0;
};

class BSCompanionConnection;

// The dispatch table of the callable that forwards received bytes to its connection.
extern const void* DAT_142e0a6a8[];

struct ReceiveCoreCallable {
    explicit ReceiveCoreCallable(BSCompanionConnection* apOwner) : pOwner(apOwner) {}

    BSCompanionConnection* pOwner;
};

// The start of every stored callable: its dispatch table.
struct ReceiveCoreImplementationBase {
    ReceiveCoreImplementationBase() : pDispatch(DAT_142e0a6a8) {}

    const void* pDispatch;
};

// Holds the callable object itself.
template <class Callable>
struct ReceiveCallableObject {
    template <class Other>
    ReceiveCallableObject(Other&& arValue) : Object(std::forward<Other>(arValue)) {}

    Callable Object;
};

struct ReceiveCoreImplementation : ReceiveCoreImplementationBase {
    explicit ReceiveCoreImplementation(ReceiveCoreCallable&& arCallable)
        : Callee(std::forward<ReceiveCoreCallable>(arCallable))
    {
    }

    ReceiveCallableObject<ReceiveCoreCallable> Callee;
};
// Type-erased receive callback with room for a small callable in place.
class ReceiveFunction {
public:
    ReceiveFunction() : pImplementation(0) {}

    template <class Callable>
    ReceiveFunction& operator=(Callable&& arCallable)
    {
        Tidy();
        Reset(std::forward<Callable>(arCallable));
        return *this;
    }

private:
    bool IsLocal() const { return static_cast<const void*>(pImplementation) == static_cast<const void*>(&Space); }

    void Tidy()
    {
        if (pImplementation) {
            pImplementation->DeleteThis(!IsLocal());
            pImplementation = 0;
        }
    }

    void Reset(ReceiveCoreCallable&& arCallable)
    {
        void* pWhere = &Space;
        ReceiveCoreImplementation* pNew = ::new (pWhere) ReceiveCoreImplementation(std::forward<ReceiveCoreCallable>(arCallable));
        pImplementation = reinterpret_cast<ReceiveCallbackBase*>(pNew);
    }

    uint64_t Space[3];
    ReceiveCallbackBase* pImplementation;
};

namespace Json {
class Value;
}

class BSCompanionConnection {
public:
    struct BSCompanionMessage;

    BSCompanionConnection();
    virtual ~BSCompanionConnection();

    BSPrecisionTimer KeepAliveReceiveTimer;
    BSSpinLockInit SendQueueLock;
    BSTList<BSCompanionMessage> SendQueue;
    BSSpinLockInit ReceptionQueueLock;
    BSTList<Json::Value> ReceptionQueue;
    BSSemaphore SendSemaphore;
    unsigned char* pSendMessageHeader;
    BSByteBuffer ReceiveBuffer;
    ReceiveFunction ReceiveCoreFunc;
};

// src: PC_PDB_2019 0x141b0ab70
BSCompanionConnection::BSCompanionConnection()
    : ReceiveBuffer(iReceiveBufferInitialSize.uValue.u, BSByteBuffer_EXPAND_BY_MIN_REQUIRED, BSByteBuffer_DEFAULT_NAME)
{
    pSendMessageHeader = static_cast<unsigned char*>(GameHeapAllocate(5));
    ReceiveCoreFunc = ReceiveCoreCallable(this);
}
}   // namespace f4m_141b0ab70

// @f4 0x141b0ac60
// BSCompanionConnection::~BSCompanionConnection   bscompanionconnection.cpp:52
namespace f4m_141b0ac70 {
// BSCompanionConnection vftable  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142e0a618[];
// MemoryManager::cbuffer  // src: PDB 1.10.155
extern "C" unsigned char DAT_1438cc980[];
// MemoryManager::uiinitFence  // src: PDB 1.10.155
extern "C" unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* memory, bool zero);
// BSByteBuffer::~BSByteBuffer  // src: PDB 1.10.155
extern "C" void BSByteBuffer_dtor(void* buffer);
// Json::Value::~Value  // src: PDB 1.10.155
extern "C" void Json_Value_dtor(void* value);

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, int count, void* previous);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct BSSemaphore  // src: PDB 1.10.155
{
    void* hSemaphore;
};

struct BSPrecisionTimer  // src: PDB 1.10.155
{
    __int64 iStartTime;
    __int64 iTargetTime;
};

struct BSByteBuffer  // src: PDB 1.10.155
{
    unsigned char opaque[0x30];
};

struct BSCompanionMessage  // src: PDB 1.10.155
{
    unsigned char* pData;
    unsigned __int64 Length;
    signed char Type;
    bool DeleteOnConsume;
};

struct MessageNode  // src: PDB 1.10.155
{
    MessageNode* pNext;
    MessageNode* pPrev;
    BSCompanionMessage Data;
};

struct JsonNode  // src: PDB 1.10.155
{
    JsonNode* pNext;
    JsonNode* pPrev;
    unsigned char Data[0x10];
};

struct CallbackVtbl  // src: PDB 1.10.155
{
    void* copied[4];
    void (*DeleteThis)(void* impl, bool local);
};

struct StoredCallback  // src: PDB 1.10.155
{
    unsigned char opaque[0x18];
    void* _Impl;
};

struct MessageList  // src: PDB 1.10.155
{
    MessageNode* pList;
};

struct JsonList  // src: PDB 1.10.155
{
    JsonNode* pList;
};

struct BSCompanionConnection  // src: PDB 1.10.155
{
    const unsigned char* __vftable;          // 0x00
    BSPrecisionTimer KeepAliveReceiveTimer;  // 0x08
    BSSpinLock SendQueueLock;                // 0x18
    MessageList SendQueue;                   // 0x20
    BSSpinLock ReceptionQueueLock;           // 0x28
    JsonList ReceptionQueue;                 // 0x30
    BSSemaphore SendSemaphore;               // 0x38
    unsigned char* pSendMessageHeader;       // 0x40
    BSByteBuffer ReceiveBuffer;              // 0x48
    StoredCallback ReceiveCoreFunc;          // 0x78

    ~BSCompanionConnection();
};

// First node of a list, or null when the list has no sentinel.  // src: PDB 1.10.155
static inline MessageNode* ListFirst(MessageList* list)
{
    if (list->pList != nullptr)
        return list->pList->pNext;
    return nullptr;
}

// BSCompanionConnection::~BSCompanionConnection  // src: PDB 1.10.155
BSCompanionConnection::~BSCompanionConnection()
{
    BSCompanionConnection* self = this;
    self->__vftable = DAT_142e0a618;
    ReleaseSemaphore(self->SendSemaphore.hSemaphore, 1, nullptr);

    // Free the payload of every sent message that owns its data.
    unsigned char* pData;
    MessageNode* sendList = self->SendQueue.pList;
    MessageNode* node = ListFirst(&self->SendQueue);
    if (node != sendList)
    {
        do
        {
            if (node->Data.DeleteOnConsume)
            {
                pData = node->Data.pData;
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, pData, false);
            }
            node = node->pNext;
        } while (node != self->SendQueue.pList);
    }

    unsigned char* header = self->pSendMessageHeader;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, header, false);

    // Release the stored receive callback.
    StoredCallback* callback = &self->ReceiveCoreFunc;
    void* impl = callback->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != (void*)callback);
        vtbl->DeleteThis(impl, local);
        callback->_Impl = nullptr;
    }
    impl = callback->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != (void*)callback);
        vtbl->DeleteThis(impl, local);
        callback->_Impl = nullptr;
    }

    BSByteBuffer_dtor(&self->ReceiveBuffer);
    CloseHandle(self->SendSemaphore.hSemaphore);

    // Destroy the received JSON values and free their nodes.
    JsonNode* receiveList = self->ReceptionQueue.pList;
    if (receiveList != nullptr)
    {
        JsonNode* receiveNode = receiveList->pNext;
        if (receiveNode != receiveList)
        {
            JsonNode* next;
            do
            {
                next = receiveNode->pNext;
                Json_Value_dtor(&receiveNode->Data);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, receiveNode, false);
                receiveNode = next;
            } while (next != self->ReceptionQueue.pList);
        }
        self->ReceptionQueue.pList->pPrev = self->ReceptionQueue.pList;
        self->ReceptionQueue.pList->pNext = self->ReceptionQueue.pList;
        JsonNode* receiveHead = self->ReceptionQueue.pList;
        if (receiveHead != nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, receiveHead, false);
            self->ReceptionQueue.pList = nullptr;
        }
    }

    // Free the send queue nodes and its sentinel.
    MessageNode* sendHeadList = self->SendQueue.pList;
    if (sendHeadList != nullptr)
    {
        MessageNode* sendNode = sendHeadList->pNext;
        if (sendNode != sendHeadList)
        {
            MessageNode* next;
            do
            {
                next = sendNode->pNext;
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, sendNode, false);
                sendNode = next;
            } while (next != self->SendQueue.pList);
        }
        self->SendQueue.pList->pPrev = self->SendQueue.pList;
        self->SendQueue.pList->pNext = self->SendQueue.pList;
        MessageNode* sendHead = self->SendQueue.pList;
        if (sendHead != nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, sendHead, false);
            self->SendQueue.pList = nullptr;
        }
    }
}
}   // namespace f4m_141b0ac70

// @f4 0x141b0aed0
// BSCompanionConnection::End   bscompanionconnection.cpp:72
namespace f4m_141b0aee0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long count, long* previous);

// src: reasoned layout: a semaphore handle at +0x38
struct Object_141b0aee0 {
    char unk00[0x38];
    void* semaphore;  // 38
};

// src: Windows import (ReleaseSemaphore); releases the semaphore once. Name unknown.
int BSCompanionConnection_End(const Object_141b0aee0* object)
{
    return ReleaseSemaphore(object->semaphore, 1, 0);
}
}   // namespace f4m_141b0aee0

// @f4 0x141b0aef0
// BSCompanionConnection::ReceiveRoutine   bscompanionconnection.cpp:81
namespace f4m_141b0af00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern float DAT_143844268;
extern float BSPrecisionTimer_fFrequencyMS;

struct BSPrecisionTimer
{
    static long long GetTimer();
};

struct SpinCount_141b0af00 { unsigned int count; };

class BSCompanionConnection
{
public:
    virtual void Unk00();
    virtual bool IsRunning();
    virtual void OnTimeout();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual bool IsConnected();

    void ReceiveRoutine();

private:
    void Receive();

public:

    long long startTime;
    long long timeout;
};

// src: PC_PDB_2019 0x141b0af00
void BSCompanionConnection::ReceiveRoutine()
{
    float scale = DAT_143844268;
    startTime = BSPrecisionTimer::GetTimer();
    timeout = static_cast<long long>(BSPrecisionTimer_fFrequencyMS * scale);
    SpinCount_141b0af00 spins = { 0 };
    while (IsRunning())
    {
        Receive();
        if (spins.count < 10000)
        {
            ++spins.count;
            Sleep(0);
        }
        else
            Sleep(1);
        if (IsConnected())
        {
            if (BSPrecisionTimer::GetTimer() - startTime > timeout)
                OnTimeout();
        }
    }
}
}   // namespace f4m_141b0af00

// @f4 0x141b0afa0
// BSCompanionConnection::SendRoutine   bscompanionconnection.cpp:106
namespace f4m_141b0afb0 {
// src: PC_PDB_2019 0x141b0afb0

extern int DAT_143844250;

extern "C" void* const imp_WaitForSingleObject;   // WaitForSingleObject
extern "C" void* const imp_GetCurrentThreadId;   // GetCurrentThreadId
extern "C" void* const imp_Sleep;   // Sleep
extern "C" void* const imp_memcpy_s;   // memcpy_s

typedef uint32_t (__stdcall *WaitForSingleObject_fn)(void*, uint32_t);
typedef uint32_t (__stdcall *GetCurrentThreadId_fn)();
typedef void (__stdcall *Sleep_fn)(uint32_t);
typedef int (__cdecl *memcpy_s_fn)(void*, size_t, const void*, size_t);

namespace MemoryManager {
class AutoScrapBuffer {
public:
    AutoScrapBuffer(uint64_t size, uint64_t capacity);
    ~AutoScrapBuffer() throw();
    unsigned char* data;
};
}

struct SpinCounter { uint32_t value; };

class BSCompanionConnection {
public:
    virtual ~BSCompanionConnection();
    virtual bool HasWork();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Post(unsigned char* data, uint64_t size);
    virtual void Unk30();
    virtual bool Ready();
    void SendRoutine() throw();

private:
    void Send();

    uint8_t pad08[0x10];
    BSSpinLock SendQueueLock;
    void* SendQueue;
    uint8_t pad28[0x10];
    void* SendSemaphore;
    uint8_t pad40[0x68];
};

void BSCompanionConnection::SendRoutine() throw()
{
    while (HasWork())
    {
        Send();

        uint32_t timeout = 0xffffffffu;
        if (DAT_143844250 != -1)
            timeout = static_cast<uint32_t>(DAT_143844250);
        ((WaitForSingleObject_fn)imp_WaitForSingleObject)(SendSemaphore, timeout);

        if (Ready())
        {
            uint32_t threadId = ((GetCurrentThreadId_fn)imp_GetCurrentThreadId)();
            if (SendQueueLock.owningThread == threadId)
            {
                _InterlockedIncrement(&SendQueueLock.lockCount);
            }
            else
            {
                SpinCounter spins = { 0 };
                const uint32_t owner = 1;
                while (_InterlockedCompareExchange(&SendQueueLock.lockCount, owner, 0) != 0)
                {
                    if (spins.value < 10000)
                    {
                        ++spins.value;
                        ((Sleep_fn)imp_Sleep)(0);
                    }
                    else
                        ((Sleep_fn)imp_Sleep)(owner);
                }
                SendQueueLock.owningThread = threadId;
                _mm_mfence();
            }

            void* head = SendQueue;
            bool notify;
            if (head != 0 && *((void**)head) != head)
                notify = false;
            else
                notify = true;

            SendQueueLock.Unlock();

            if (notify)
            {
                MemoryManager::AutoScrapBuffer buffer(5, 8);
                unsigned char* data = buffer.data;
                data[4] = 0;
                { uint32_t zero = 0;
                  ((memcpy_s_fn)imp_memcpy_s)(data, 5, &zero, 4); }
                Post(data, 5);
            }
        }
    }
}
}   // namespace f4m_141b0afb0

// @f4 0x141b0b210
// BSCompanionConnection::QueueMessageNoCopy   bscompanionconnection.cpp:163
namespace f4m_141b0b220 {
extern "C" __declspec(dllimport) int ReleaseSemaphore(void* semaphore, long releaseCount,
                                                     long* previousCount);

struct QueueLock
{
    long owner;
    long count;
};

void BSSpinLock_Lock(QueueLock* lock, uint32_t spinCount);

struct QueueGuard
{
    QueueLock* lock;

    void Enter(QueueLock* queueLock)
    {
        lock = queueLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long current = lock->count;
            long remaining = current - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, current);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct Request;
struct RequestContext;
struct RequestNode;

struct WorkRequest
{
    Request* request;
    RequestContext* context;
    bool highPriority;
    bool canceled;
};

struct RequestQueue
{
    void* vtable;
    void* workerThread;
    void* shutdownEvent;
    QueueLock lock;
    RequestNode* pending;
    RequestNode* completed;
    void* completionEvent;
    void* pendingSemaphore;
};

bool BSTList_AddBack(RequestNode** pending, const WorkRequest* request);

int BSCompanionConnection_QueueMessageNoCopy(RequestQueue* queue, Request* request, RequestContext* context,
                  bool highPriority)
{
    QueueGuard guard;
    guard.Enter(&queue->lock);
    {
        WorkRequest entry = {request, context, highPriority, false};
        BSTList_AddBack(&queue->pending, &entry);
    }
    guard.Leave();
    return ReleaseSemaphore(queue->pendingSemaphore, 1, 0);
}
}   // namespace f4m_141b0b220

// @f4 0x141b0b2c0
// BSCompanionConnection::SyncSendMessage   bscompanionconnection.cpp:186
namespace f4m_141b0b2d0 {
struct ItemBuffer_141b0b2d0
{
    uint32_t unk00;                   
    uint8_t unk04;                    
};

struct BufferHolder_141b0b2d0
{
    ItemBuffer_141b0b2d0* unk00;      
};

struct Object_141b0b2d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* data, uint64_t size);
};

void MemoryManager_AutoScrapBuffer_ctor(BufferHolder_141b0b2d0* holder, uint32_t count, uint32_t itemSize);
void MemoryManager_AutoScrapBuffer_dtor(BufferHolder_141b0b2d0* holder);

void BSCompanionConnection_SyncSendMessage(Object_141b0b2d0* object, void* data, uint64_t size, uint8_t flag)
{
    BufferHolder_141b0b2d0 holder;
    MemoryManager_AutoScrapBuffer_ctor(&holder, 5, 8);
    ItemBuffer_141b0b2d0* __restrict buffer = holder.unk00;
    uint32_t packed;
    buffer->unk04 = flag;
    packed = (uint32_t)size;
    memcpy_s(buffer, 5, &packed, 4);
    object->unk28(buffer, 5);
    if (size != 0 && data != 0)
        object->unk28(data, size);
    MemoryManager_AutoScrapBuffer_dtor(&holder);
}
}   // namespace f4m_141b0b2d0

// @f4 0x141b0b370
// BSCompanionConnection::IsReceptionQueueEmpty   bscompanionconnection.cpp:324
namespace f4m_141b0b380 {
// Takes the spin lock (spins, then sleeps, until this thread owns it).
void BSSpinLock_Lock(BSSpinLock* a_lock, int a_unused);

// Holds a spin lock for its lifetime.
struct SpinLockGuardb0b380
{
	BSSpinLock* m_lock;

	explicit SpinLockGuardb0b380(BSSpinLock* a_lock) : m_lock(a_lock) { BSSpinLock_Lock(a_lock, 0); }
	~SpinLockGuardb0b380()
	{
		if (m_lock) {
			uint32_t count = m_lock->lockCount;
			uint32_t next = count - 1;
			if (next == 0) {
				m_lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&m_lock->lockCount, next, count);
			} else {
				_InterlockedDecrement((long*)&m_lock->lockCount);
			}
		}
	}
};

// A node of a circular list: the next node first.
struct ListNodeb0b380
{
	ListNodeb0b380* m_next;  // 00
};

// An object with a spin lock at +0x28 and a circular list at +0x30.
struct LockedListb0b380
{
	void*            unk00;   // 00
	void*            unk08;   // 08
	void*            unk10;   // 10
	void*            unk18;   // 18
	void*            unk20;   // 20
	BSSpinLock       m_lock;  // 28
	ListNodeb0b380*  m_head;  // 30

	bool BSCompanionConnection_IsReceptionQueueEmpty();
};

// Under the lock: true when the list has no node or only the head that points back at itself.
bool LockedListb0b380::BSCompanionConnection_IsReceptionQueueEmpty()
{
	SpinLockGuardb0b380 guard(&m_lock);
	return !m_head || m_head->m_next == m_head;
}
}   // namespace f4m_141b0b380

// @f4 0x141b0b3e0
// BSCompanionConnection::UnqueueReceivedMessage   bscompanionconnection.cpp:206
namespace f4m_141b0b3f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void Json_Value_ctor(void* dst, void* src) throw();
void BSTList_RemoveFirst(void* p) throw();

struct BSAutoLock_141b0b3f0
{
    explicit BSAutoLock_141b0b3f0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141b0b3f0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Holder_141b0b3f0
{
    char* data;
};

struct Owner_141b0b3f0
{
    void* BSCompanionConnection_UnqueueReceivedMessage(void* out);

    char pad[0x28];
    BSSpinLock lock;            // 0x28
    Holder_141b0b3f0* holder;   // 0x30
};

void* Owner_141b0b3f0::BSCompanionConnection_UnqueueReceivedMessage(void* out)
{
    BSAutoLock_141b0b3f0 guard(&lock);
    Json_Value_ctor(out, *(char**)holder + 0x10);
    BSTList_RemoveFirst(&holder);
    return out;
}
}   // namespace f4m_141b0b3f0

// @f4 0x141b0b470
// BSCompanionConnection::ClearReceptionQueue   bscompanionconnection.cpp:333
namespace f4m_141b0b480 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void BSTList_Clear(void* member) throw();

// Holds the spin lock for its scope.
struct BSAutoLock_141b0b480
{
    explicit BSAutoLock_141b0b480(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141b0b480() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Locked_141b0b480
{
    char pad00[0x28];
    BSSpinLock lock;        // 0x28
    char member[8];         // 0x30

    void BSCompanionConnection_ClearReceptionQueue();
};

void Locked_141b0b480::BSCompanionConnection_ClearReceptionQueue()
{
    BSAutoLock_141b0b480 guard(&lock);
    BSTList_Clear(member);
}
}   // namespace f4m_141b0b480

// @f4 0x141b0b4d0
// BSCompanionConnection::PrepareHeader   bscompanionconnection.cpp:367
namespace f4m_141b0b4e0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 32-bit value followed by a tag byte
struct Tagged_141b0b4e0 {
    unsigned char value[4];  // 00
    unsigned char tag;       // 04
};

// src: CRT import (memcpy_s); writes the tag and copies the 32-bit value in front of it. Name unknown.
int BSCompanionConnection_PrepareHeader(void* unused, unsigned char tag, unsigned int value, Tagged_141b0b4e0* out)
{
    out->tag = tag;
    unsigned int local = value;
    return memcpy_s(out, 5, &local, 4);
}
}   // namespace f4m_141b0b4e0

// @f4 0x141b0b500
// BSCompanionConnection::ParseHeader   bscompanionconnection.cpp:382
namespace f4m_141b0b510 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSCompanionConnection_ParseHeader(void* unused, uint8_t* src, uint64_t* out, uint8_t* flag)
{
    *flag = src[4];
    uint32_t value;
    memcpy_s(&value, 8, src, 4);
    *out = value;
}
}   // namespace f4m_141b0b510

// @f4 0x141b0b540
// BSCompanionConnection::QueueReceivedMessage   bscompanionconnection.cpp:340
namespace f4m_141b0b550 {
struct JsonValue
{
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

struct JsonReader
{
    std::aligned_storage<0xc0, 8>::type parserState;
};

struct RecursiveSpinLock
{
    uint32_t owner;
    long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (!remaining)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct SettingsTree
{
    void* root;
};

struct JsonSettings
{
    std::aligned_storage<0x28, 8>::type settingsState;
    RecursiveSpinLock lock;
    SettingsTree tree;
};

void Json_Value_ctor_2(JsonValue* value, uint32_t type);
JsonReader* Json_Reader_ctor(JsonReader* reader);
bool Json_Reader_parse(JsonReader* reader, const char* begin, const char* end,
                   JsonValue* root, bool collectComments);
void Json_Reader_dtor(JsonReader* reader);
void BSSpinLock_Lock(RecursiveSpinLock* lock, uint32_t spinCount);
void BSTList_AddBack_2(SettingsTree* tree, const JsonValue* root);
void Json_Value_dtor(JsonValue* value);

void BSCompanionConnection_QueueReceivedMessage(JsonSettings* settings, const char* begin, const char* end)
{
    struct ParseState
    {
        JsonValue root;
        JsonReader reader;
    };
    ParseState parse;
    Json_Value_ctor_2(&parse.root, 0);
    const bool parsed = Json_Reader_parse(Json_Reader_ctor(&parse.reader), begin, end, &parse.root, true);
    Json_Reader_dtor(&parse.reader);
    if (parsed)
    {
        RecursiveSpinLock* lock = &settings->lock;
        BSSpinLock_Lock(lock, 0);
        BSTList_AddBack_2(&settings->tree, &parse.root);
        if (lock)
        {
            lock->Release();
        }
    }
    Json_Value_dtor(&parse.root);
}
}   // namespace f4m_141b0b550

// @f4 0x141b0b600
// BSCompanionConnection::Receive   bscompanionconnection.cpp:218
namespace f4m_141b0b610 {
extern float DAT_143844268;
extern unsigned DAT_143844280;
extern float BSPrecisionTimer_fFrequencyMS;

extern "C" {
bool BSByteBuffer_Write(void* aBuffer, void* aFunction, uint64_t aSize);       // BSByteBuffer::Write  // src: PDB 1.10.155
void BSByteBuffer_Clear(void* aBuffer);                                        // BSByteBuffer::Clear  // src: PDB 1.10.155
void BSCompanionConnection_QueueReceivedMessage(void* aConnection, const unsigned char* aBegin, const unsigned char* aEnd); // QueueReceivedMessage  // src: PDB 1.10.155
void* std_function_ctor(void* aDestination, void* aSource);                   // std::function copy  // src: PDB 1.10.155
int64_t BSPrecisionTimer_GetTimer();                                                  // BSPrecisionTimer::GetTimer  // src: PDB 1.10.155
}

struct FuncCopyVTable
{
    void* (*Copy)(void* aSelf, void* aDestination);
};

struct FuncImpl
{
    FuncCopyVTable* VTable; // 0x00
};

struct FunctionObject // src: PDB 1.10.155
{
    char Storage[0x18]; // 0x00
    void* Impl;         // 0x18
};

union MessageSizeStorage
{
    uint64_t Full;
    uint32_t Low;
};

struct BSByteBuffer // src: PDB 1.10.155
{
    char Pad00[0x18];         // 0x00
    unsigned char* pData;     // 0x18
    char Pad20[0x8];          // 0x20
    uint64_t Offset;          // 0x28
};

struct BSCompanionConnection // src: PDB 1.10.155
{
    void** VTable;                    // 0x00
    int64_t StartTime;                // 0x08
    int64_t TargetTime;               // 0x10
    char Pad18[0x30];                 // 0x18
    BSByteBuffer ReceiveBuffer;       // 0x48
    FunctionObject ReceiveCoreFunc;   // 0x78
};

void BSCompanionConnection_Receive(BSCompanionConnection* apConnection) // src: PC_PDB_2019 0x141b0b610
{
    BSByteBuffer_Clear(&apConnection->ReceiveBuffer);

    FunctionObject* coreFunc = &apConnection->ReceiveCoreFunc;
    FuncImpl* impl = (FuncImpl*)coreFunc->Impl;
    FunctionObject source;
    if (impl == nullptr)
    {
        source.Impl = nullptr;
    }
    else if (impl == (FuncImpl*)coreFunc)
    {
        source.Impl = impl->VTable->Copy(impl, &source);
    }
    else
    {
        source.Impl = impl->VTable->Copy(impl, nullptr);
    }

    if (!BSByteBuffer_Write(&apConnection->ReceiveBuffer, &source, 5))
        return;

    unsigned char* pData = apConnection->ReceiveBuffer.pData;
    unsigned char messageType = pData[4];
    MessageSizeStorage sizeStorage;
    memcpy_s(&sizeStorage, sizeof(sizeStorage), pData, 4);
    size_t messageSize = sizeStorage.Low;

    if (messageSize > DAT_143844280)
    {
        ((void (**)(BSCompanionConnection*))apConnection->VTable)[2](apConnection);
        return;
    }

    float timeout = DAT_143844268;
    apConnection->StartTime = BSPrecisionTimer_GetTimer();
    apConnection->TargetTime = (int64_t)(float)(BSPrecisionTimer_fFrequencyMS * timeout);

    if (messageType == 0)
        return;

    if (messageType == 5)
    {
        BSByteBuffer_Clear(&apConnection->ReceiveBuffer);
        void* copied = std_function_ctor(&source, &apConnection->ReceiveCoreFunc);
        if (BSByteBuffer_Write(&apConnection->ReceiveBuffer, copied, messageSize))
        {
            BSCompanionConnection_QueueReceivedMessage(apConnection, apConnection->ReceiveBuffer.pData,
                          apConnection->ReceiveBuffer.pData + apConnection->ReceiveBuffer.Offset);
            return;
        }
    }

    ((void (**)(BSCompanionConnection*))apConnection->VTable)[2](apConnection);
}
}   // namespace f4m_141b0b610

// @f4 0x141b0b860
// BSCompanionConnection::IsSendQueueEmpty   bscompanionconnection.cpp:314
namespace f4m_141b0b870 {
// Takes the spin lock (spins, then sleeps, until this thread owns it).
void BSSpinLock_Lock(BSSpinLock* a_lock, int a_unused);

// Holds a spin lock for its lifetime.
struct SpinLockGuardb0b870
{
	BSSpinLock* m_lock;

	explicit SpinLockGuardb0b870(BSSpinLock* a_lock) : m_lock(a_lock) { BSSpinLock_Lock(a_lock, 0); }
	~SpinLockGuardb0b870()
	{
		if (m_lock) {
			uint32_t count = m_lock->lockCount;
			uint32_t next = count - 1;
			if (next == 0) {
				m_lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&m_lock->lockCount, next, count);
			} else {
				_InterlockedDecrement((long*)&m_lock->lockCount);
			}
		}
	}
};

// A node of a circular list: the next node first.
struct ListNodeb0b870
{
	ListNodeb0b870* m_next;  // 00
};

// An object with a spin lock at +0x18 and a circular list at +0x20.
struct LockedListb0b870
{
	void*            unk00;   // 00
	void*            unk08;   // 08
	void*            unk10;   // 10
	BSSpinLock       m_lock;  // 18
	ListNodeb0b870*  m_head;  // 20

	bool BSCompanionConnection_IsSendQueueEmpty();
};

// Under the lock: true when the list has no node or only the head that points back at itself.
bool LockedListb0b870::BSCompanionConnection_IsSendQueueEmpty()
{
	SpinLockGuardb0b870 guard(&m_lock);
	return !m_head || m_head->m_next == m_head;
}
}   // namespace f4m_141b0b870

// @f4 0x141b0b970
// std::function<void __cdecl(unsigned char *,unsigned __int64,unsigned __int64 &)>::operator=<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187> >   functional:689
namespace f4m_141b0b980 {
extern "C" void* DAT_142e0a6a8;

struct Cls_141b0b980 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" Cls_141b0b980* std_function_op_assign(Cls_141b0b980* self, void** src)
{
    void* p = self->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != self) ? true : false;
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        self->ptr18 = nullptr;
    }
    self->vtable = &DAT_142e0a6a8;
    self->unk08 = *reinterpret_cast<uint64_t*>(src);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->ptr18 = self;
    return self;
}
}   // namespace f4m_141b0b980

// @f4 0x141b0b9c0
// std::_Allocate<std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_   xmemory0:22
namespace f4m_141b0b9d0 {
// std_Allocate: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_141b0b9d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_141b0b9d0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_141b0b9d0* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_141b0b9d0) < a_count ||
               (block = HeapAllocate_141b0b9d0(a_count * sizeof(Item_141b0b9d0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_141b0b9d0*>(block);
}
}   // namespace f4m_141b0b9d0

// @f4 0x141b0bc20
// std::function<void __cdecl(unsigned char *,unsigned __int64,unsigned __int64 &)>::function<void __cdecl(unsigned char *,unsigned __int64,unsigned __int64 &)>   functional:575
namespace f4m_141b0bc30 {
// A reference-counted object with a cloning virtual.  src: reasoned name
class SharedObject
{
public:
    virtual SharedObject* Clone(SharedObject* pDst);  // 0x00

    uint8_t m_auUnk008[0x10];                          // 0x08
    SharedObject* m_pObject;                           // 0x18
};

// Clones the source object into a fresh holder.  src: reasoned name
SharedObject* std_function_ctor(SharedObject* pDst, SharedObject* pSrc)
{
    SharedObject* pObject = pSrc->m_pObject;
    if (pObject == NULL)
    {
        pDst->m_pObject = NULL;
        return pDst;
    }
    if (pObject == pSrc)
    {
        pDst->m_pObject = pObject->Clone(pDst);
        return pDst;
    }
    pDst->m_pObject = pObject->Clone(NULL);
    return pDst;
}
}   // namespace f4m_141b0bc30

// @f4 0x141b0bc80
// BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>::~BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_141b0bc90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear_2(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor(void* apArg1)
{
    BSTList_Clear_2(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141b0bc90

// @f4 0x141b0bce0
// BSTList<Json::Value,BSTListHeapAllocator>::~BSTList<Json::Value,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_141b0bcf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor_2(void* apArg1)
{
    BSTList_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141b0bcf0

// @f4 0x141b0bdb0
// std::_Func_base<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`scalar deleting destructor'
namespace f4m_141b0bdc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0a668[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_base_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e0a668;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b0bdc0

// @f4 0x141b0be00
// std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,s
namespace f4m_141b0be10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0a668[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e0a668;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b0be10

// @f4 0x141b0be50
// BSCompanionConnection::`scalar deleting destructor'
namespace f4m_141b0be60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSCompanionConnection;

void BSCompanionConnection_dtor(BSCompanionConnection* object);  // BSCompanionConnection's destructor

// src: RTTI (slot 0 of BSCompanionConnection's vtable, .?AVBSCompanionConnection@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionConnection* object, unsigned int flags)
{
    BSCompanionConnection_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b0be60

// @f4 0x141b0beb0
// Json::Value::`scalar deleting destructor'
namespace f4m_141b0bec0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Json_Value_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Json_Value_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Json_Value_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b0bec0

// @f4 0x141b0bf40
// BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>::AddBack   bstlist.inl:311
namespace f4m_141b0bf50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);

struct BSCompanionMessage
{
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
};

struct BSTListNode
{
    BSTListNode* next;
    BSTListNode* prev;
    BSCompanionMessage value;
};

static inline void* AllocateListNode()
{
    uint32_t alignment = 0;
    void* allocator = DAT_1438cc980;
    uint32_t flags = 0;
    uint32_t size = alignment + 0x28;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(allocator, size, flags, alignment);
}

struct BSTListBSCompanionMessage
{
    BSTListNode* pList;

    bool BSTList_AddBack(const BSCompanionMessage& aValue);
};

bool BSTListBSCompanionMessage::BSTList_AddBack(const BSCompanionMessage& aValue)
{
    bool result = false;
    if (pList == 0)
    {
        pList = (BSTListNode*)AllocateListNode();
        if (pList != 0)
        {
            pList->next = pList;
            pList->prev = pList;
        }
    }
    if (pList != 0)
    {
        BSTListNode* node = (BSTListNode*)AllocateListNode();
        if (node != 0)
        {
            BSCompanionMessage* value = (BSCompanionMessage*)((uint8_t*)node + 0x10);
            if (value != 0)
                *value = aValue;
            node->next = pList;
            node->prev = pList->prev;
            pList->prev->next = node;
            (&pList->prev)[0] = node;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141b0bf50

// @f4 0x141b0c180
// BSTListHeapAllocator<BSCompanionConnection::BSCompanionMessage>::Allocate   bstlist.inl:1306
namespace f4m_141b0c190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 40, 0, false);
}
}   // namespace f4m_141b0c190

// @f4 0x141b0c1c0
// BSTListHeapAllocator<Json::Value>::Allocate   bstlist.inl:1306
namespace f4m_141b0c1d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate_2()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 56, 0, false);
}
}   // namespace f4m_141b0c1d0

// @f4 0x141b0c220
// BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_141b0c230 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void BSTList_Clear_2(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_141b0c230

// @f4 0x141b0c2a0
// BSTList<Json::Value,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_141b0c2b0 {
extern "C" void Json_Value_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Node_141b0c2b0 {
    Node_141b0c2b0* next;
    Node_141b0c2b0* prev;
    uint64_t unk10;
    uint64_t unk18;
};

struct List_141b0c2b0 {
    Node_141b0c2b0* head;
};

extern "C" void BSTList_Clear(List_141b0c2b0* self)
{
    Node_141b0c2b0* head = self->head;
    if (head != nullptr) {
        Node_141b0c2b0* node = head->next;
        if (node != head) {
            do {
                Node_141b0c2b0* next = node->next;
                Json_Value_dtor(&node->unk10);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, node, false);
                node = next;
            } while (node != self->head);
        }
        Node_141b0c2b0* h = self->head;
        h->prev = h;
        Node_141b0c2b0* h2 = self->head;
        h2->next = h2;
    }
}
}   // namespace f4m_141b0c2b0

// @f4 0x141b0c360
// BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_141b0c370 {
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);

struct Node_141b0c370 {
    Node_141b0c370* next;
    Node_141b0c370* prev;
};

struct List_141b0c370 {
    Node_141b0c370* head;
};

extern "C" bool BSTList_CreateList(List_141b0c370* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node_141b0c370* node = static_cast<Node_141b0c370*>(MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, 0));
    self->head = node;
    if (node != nullptr) {
        node->next = node;
        Node_141b0c370* head = self->head;
        head->prev = head;
    }
    return self->head != nullptr;
}
}   // namespace f4m_141b0c370

// @f4 0x141b0c3c0
// BSTList<Json::Value,BSTListHeapAllocator>::CreateList   bstlist.inl:1057
namespace f4m_141b0c3d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ListLink
{
    ListLink* next;
    ListLink* previous;
};

struct LinkedList
{
    ListLink* sentinel;

    int32_t BSTList_CreateList_2();
};

int32_t LinkedList::BSTList_CreateList_2()
{
    const size_t nodeSize = 56;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    sentinel = static_cast<ListLink*>(MemoryManager_Allocate(&DAT_1438cc980, nodeSize, 0, false));
    if (sentinel)
    {
        sentinel->next = sentinel;
        sentinel->previous = sentinel;
    }
    return sentinel != 0 ? 1 : 0;
}
}   // namespace f4m_141b0c3d0

// @f4 0x141b0c420
// BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_141b0c430 {
// src: reasoned name (std::list _Buynode shape with the engine allocator): allocates a list node from the
// MemoryManager and copy-constructs the 24-byte value into it; the links are set by the caller.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct Value141b0c430
{
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
};

struct Node141b0c430
{
    Node141b0c430* next;    // 00
    Node141b0c430* prev;    // 08
    Value141b0c430 value;   // 10
};

class List141b0c430
{
public:
    Node141b0c430* BuyNode(const Value141b0c430& value);
};

Node141b0c430* List141b0c430::BuyNode(const Value141b0c430& value)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Node141b0c430* node = (Node141b0c430*)DAT_1438cc980.Allocate(sizeof(Node141b0c430), 0, false);
    if (node)
        ::new ((void*)&node->value) Value141b0c430(value);
    return node;
}
}   // namespace f4m_141b0c430

// @f4 0x141b0c490
// BSTList<Json::Value,BSTListHeapAllocator>::CreateNode   bstlist.inl:1095
namespace f4m_141b0c4a0 {
struct Result1;

struct Member10_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0x10];
	Member10_Result1 k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void Json_Value_ctor(void*, unsigned __int64);

Result1* BSTList_CreateNode(void*, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	if (&r1->k10)
	{
	Json_Value_ctor(&r1->k10, auiArg1);
	}
	}
	return r1;
}
}   // namespace f4m_141b0c4a0

// @f4 0x141b0c500
// BSTListHeapAllocator<BSCompanionConnection::BSCompanionMessage>::Deallocate   bstlist.inl:1314
namespace f4m_141b0c510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b0c510

// @f4 0x141b0c540
// BSTListHeapAllocator<Json::Value>::Deallocate   bstlist.inl:1314
namespace f4m_141b0c550 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b0c550

// @f4 0x141b0c580
// BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_141b0c590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_141b0c590

// @f4 0x141b0c5d0
// BSTList<Json::Value,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_141b0c5e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList_2(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_141b0c5e0

// @f4 0x141b0c730
// BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>::RemoveFirst   bstlist.inl:921
namespace f4m_141b0c740 {
struct ListNode
{
    ListNode* previous;
    ListNode* next;
};

struct NodeList
{
    ListNode* head;
};

struct Object
{
    NodeList* list;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void BSTList_RemoveFirst_2(Object* object)
{
    NodeList* list = object->list;
    ListNode* node = list->head;

    node->next->previous = node->previous;
    node->previous->next = node->next;
    node->next = NULL;
    node->previous = NULL;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    DAT_1438cc980.Deallocate(node, false);
}
}   // namespace f4m_141b0c740

// @f4 0x141b0c790
// BSTList<Json::Value,BSTListHeapAllocator>::RemoveFirst   bstlist.inl:921
namespace f4m_141b0c7a0 {
extern "C" void Json_Value_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Node_141b0c7a0 {
    Node_141b0c7a0* next;
    Node_141b0c7a0* prev;
    uint8_t unk10[0x10];
};

struct List_141b0c7a0 {
    Node_141b0c7a0* head;
};

extern "C" void BSTList_RemoveFirst(List_141b0c7a0* self)
{
    Node_141b0c7a0* node = self->head->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = nullptr;
    node->next = nullptr;
    Json_Value_dtor(&node->unk10);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
}
}   // namespace f4m_141b0c7a0

// @f4 0x141b0c800
// std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,s   functional:239
namespace f4m_141b0c810 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142e0a6a8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142e0a6a8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_141b0c810

// @f4 0x141b0c870
// std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,s   functional:239
namespace f4m_141b0c880 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6bb2d850...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

struct Lambda6bb2d850FuncImpl
{
    virtual Lambda6bb2d850FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6bb2d850FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6bb2d850FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda6bb2d850FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141b0c880

// @f4 0x141b0c8d0
// std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,s   functional:239
namespace f4m_141b0c8e0 {
class Target_141b0c8e0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void* Slot06(void* a, void* b);
};

struct Holder_141b0c8e0 {
    void* unk00;               // 00
    Target_141b0c8e0* target;  // 08
};

// src: reasoned; slot 6 of the held target with the two values the arguments point to. Name unknown.
void* std_Func_impl_Do_call(const Holder_141b0c8e0* holder, void* const* a, void* const* b)
{
    return holder->target->Slot06(*a, *b);
}
}   // namespace f4m_141b0c8e0

// @f4 0x141b0c8f0
// std::_Callable_base<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>::_Get   xrefwrap:326
namespace f4m_141b0c900 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_141b0c900

// @f4 0x141b0c900
// std::_Callable_base<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>::_Get   xrefwrap:321
namespace f4m_141b0c910 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_141b0c910

// @f4 0x141b0c910
// std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,s   functional:239
namespace f4m_141b0c920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b0c920

// @f4 0x141b0c920
// std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,s   functional:239
namespace f4m_141b0c930 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142e0a6a8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142e0a6a8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_141b0c930

// @f4 0x141b0c990
// std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset   functional:516
namespace f4m_141b0c9a0 {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace f4m_141b0c9a0

// @f4 0x141b0ca00
// std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_Nil,std::_Nil,s   functional:239
namespace f4m_141b0ca10 {
// src: reasoned name

extern unsigned char DAT_1438440a0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438440a0;
}
}   // namespace f4m_141b0ca10

// @f4 0x141b0ca10
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_   xmemory0:590
namespace f4m_141b0ca20 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_141b0ca20(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_141b0ca20

// @f4 0x141b0ca80
// std::allocator<std::_Func_impl<std::_Callable_obj<<lambda_6bb2d8505908dfefd6dd0fc5fd65a187>,0>,std::allocator<std::_Func_class<void,unsigned char *,unsigned __int64,unsigned __int64 &,std::_Nil,std::_   xmemory0:585
namespace f4m_141b0ca90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b0ca90
