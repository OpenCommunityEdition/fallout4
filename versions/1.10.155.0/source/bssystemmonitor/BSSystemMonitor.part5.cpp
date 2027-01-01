#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"
#include <Windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1429268c0
// BSSystemMonitor::Destroy   bssystemmonitor.cpp:179
namespace f4m_1429268d0 {
uint64_t BSThread_Close(uint64_t);
uint64_t BSSocket_Disconnect(uint64_t);

uint64_t BSSystemMonitor_Destroy(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value1)));
    BSThread_Close(arg1 + 0x98);
    BSThread_Close(arg1 + 0x18);
    return BSSocket_Disconnect(arg1 + 0x70);
}
}   // namespace f4m_1429268d0

// @f4 0x142926ae0
// BSSystemMonitor::SetVersionString   bssystemmonitor.cpp:276
namespace f4m_142926af0 {
struct Object_142926af0 {
    char pad00[0x90];
    char name[1];  // 90
};
struct Name_142926af0 {
    void* data;
};
void* BSFixedString_ctor(Name_142926af0* name);
void BSFixedString_op_assign(void* to, void* from);
void BSFixedString_dtor(Name_142926af0* name);

// Assigns a freshly built name to the member at +0x90.
void BSSystemMonitor_SetVersionString(Object_142926af0* object)
{
    Name_142926af0 name;
    BSFixedString_op_assign(object->name, BSFixedString_ctor(&name));
    BSFixedString_dtor(&name);
}
}   // namespace f4m_142926af0

// @f4 0x142926ba0
// BSSystemMonitor::SendClientMemOpMessage   bssystemmonitor.cpp:298
namespace f4m_142926bb0 {
typedef bool* volatile SendPtr;

enum MEM_CONTEXT
{
    MC_INVALID = 0
};

namespace BSSystemMonitorMessageMemOps
{
    class MemOp
    {
    public:
        enum TYPE
        {
            TYPE_ALLOC = 0
        };
        MemOp(TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext) throw();
    };
}

namespace BSTLocklessQueue
{
    template <class T, int N, int Z>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();

        unsigned int Count()
        {
            int iTail = uiTail & (N - 1);
            int iHead = uiHead & (N - 1);
            if (iTail >= iHead)
                return iTail - iHead;
            return iTail - iHead + N;
        }

    private:
        T* entries[N];
    public:
        volatile unsigned int uiHead;
        char padHead[0x100 - sizeof(unsigned int)];
        volatile unsigned int uiTail;
        char padTail[0x4200 - 0x4100 - sizeof(unsigned int)];
    };
}

class BSSystemMonitor
{
public:
    void SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void* apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext);

private:
    char pad00[8];
    HANDLE ClientMemOpMessageEvent;
    HANDLE MessageAvailEvent;
    char pad18[0x880E8];
    BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> ptrQueue;
    BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> popQueue;
    bool bSendMemOpMessages;
};

// src: PC_PDB_2019 0x142926bb0
void BSSystemMonitor::SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void* apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext)
{
    const bool* pbsend = &bSendMemOpMessages;
    if (*pbsend)
    {
        BSSystemMonitorMessageMemOps::MemOp* pMemOp =
            popQueue.Next();
        SendPtr pbsendVolatile = const_cast<bool*>(pbsend);
        while (pMemOp == nullptr)
        {
            if (!*pbsendVolatile)
                break;
            SetEvent(ClientMemOpMessageEvent);
            WaitForSingleObjectEx(MessageAvailEvent, 100, FALSE);
            pMemOp =
                popQueue.Next();
        }

        if (pMemOp)
        {
            if (*pbsendVolatile)
            {
                ptrQueue.Add(new (pMemOp) BSSystemMonitorMessageMemOps::MemOp(aeType, (unsigned __int64)apAddressC, auiSize, aeContext));

                if (ptrQueue.Count() > 0x400)
                    SetEvent(ClientMemOpMessageEvent);
            }
            else
            {
                popQueue.Add(pMemOp);
                SetEvent(MessageAvailEvent);
            }
        }
    }
}
}   // namespace f4m_142926bb0

// @f4 0x142926d70
// BSSystemMonitor::StartTimer   bssystemmonitor.cpp:340
namespace f4m_142926d80 {
struct TimerSlot_142926d80 {
    void* unk00;
    int64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern TimerSlot_142926d80 TimerAS_f[];
extern float BSPrecisionTimer_fFrequencyMS;

void* BSPrecisionTimer_GetTimer();

void BSSystemMonitor_StartTimer(int index)
{
    TimerSlot_142926d80* slot = &TimerAS_f[index];
    uint32_t previous = slot->unk10;
    slot->unk10 = 0;
    slot->unk14 = previous;
    slot->unk00 = BSPrecisionTimer_GetTimer();
    float scaled = BSPrecisionTimer_fFrequencyMS * 0.0f;
    slot->unk08 = (int64_t)scaled;
}
}   // namespace f4m_142926d80

// @f4 0x142926dd0
// BSSystemMonitor::StopTimer   bssystemmonitor.cpp:352
namespace f4m_142926de0 {
struct TimerSlot_142926de0 {
    void* unk00;
    int64_t unk08;
    float unk10;
    uint32_t unk14;
};

extern TimerSlot_142926de0 TimerAS_f[];
extern float BSPrecisionTimer_fFrequencyMSRecip;
extern uint8_t DAT_1467338b0;

void* BSPrecisionTimer_GetTimer();
void BSTEventSource_Notify(void* target, float* value);

void BSSystemMonitor_StopTimer(int index)
{
    TimerSlot_142926de0* slot = &TimerAS_f[index];
    int64_t elapsed = (int64_t)BSPrecisionTimer_GetTimer() - (int64_t)slot->unk00;
    float delta = (float)elapsed * BSPrecisionTimer_fFrequencyMSRecip;
    float accumulated = delta + slot->unk10;
    slot->unk10 = accumulated;
    if (index == 0) {
        float local = accumulated;
        BSTEventSource_Notify(&DAT_1467338b0, &local);
    }
}
}   // namespace f4m_142926de0

// @f4 0x142926e50
// BSSystemMonitor::PauseTimer   bssystemmonitor.cpp:365
namespace f4m_142926e60 {
struct Timer_142926e60 {
    int64_t start;   // 00
    char pad08[8];
    float total;     // 10
    char pad14[4];
};
extern Timer_142926e60 TimerAS_f[];
extern float BSPrecisionTimer_fFrequencyMSRecip;
int64_t BSPrecisionTimer_GetTimer();

// Adds the time since timer index started (in seconds, scale at 0x143845854) to its total.
void BSSystemMonitor_PauseTimer(int index)
{
    Timer_142926e60* timers = TimerAS_f;
    timers[index].total += static_cast<float>(BSPrecisionTimer_GetTimer() - timers[index].start) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace f4m_142926e60

// @f4 0x142926ea0
// BSSystemMonitor::ResumeTimer   bssystemmonitor.cpp:375
namespace f4m_142926eb0 {
struct PerformanceTimerRecord {
    int64_t counterStart;
    int64_t elapsed;
    int64_t unknown10;
};

extern PerformanceTimerRecord TimerAS_f[];
extern float BSPrecisionTimer_fFrequencyMS;

int64_t BSPrecisionTimer_GetTimer();

// src: reasoned name from taking a performance-counter sample and resetting elapsed time.
void StartIndexedPerformanceTimer(int index)
{
    PerformanceTimerRecord& timer = TimerAS_f[index];
    timer.counterStart = BSPrecisionTimer_GetTimer();
    timer.elapsed = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * 0.0f);
}
}   // namespace f4m_142926eb0

// @f4 0x142926f60
// BSSystemMonitor::CreateThreads   bssystemmonitor.cpp:243
namespace f4m_142926f70 {
extern uint8_t SocketThreadNameC_f[];
extern uint8_t MemOpsThreadNameC_f[];
extern void BSThread_Initialize(uint64_t, uint64_t, uint64_t);
extern void BSThread_SetThreadPriority(uint64_t, uint32_t);
extern uint64_t BSFixedString_QString(uint64_t);

void BSSystemMonitor_CreateThreads(int64_t argument1)
{
  uint64_t value1;

  value1 = BSFixedString_QString((uint64_t)(SocketThreadNameC_f));
  BSThread_Initialize((uint64_t)(argument1 + 0x18), (uint64_t)(0x10000), (uint64_t)(value1));
  BSThread_SetThreadPriority((uint64_t)(argument1 + 0x18), (uint32_t)(0xffffffff));
  value1 = BSFixedString_QString((uint64_t)(MemOpsThreadNameC_f));
  BSThread_Initialize((uint64_t)(argument1 + 0x98), (uint64_t)(0x10000), (uint64_t)(value1));
  BSThread_SetThreadPriority((uint64_t)(argument1 + 0x98), (uint32_t)(0xffffffff));
  return;
}
}   // namespace f4m_142926f70

// @f4 0x142926fe0
// BSSystemMonitor::TerminateThreads   bssystemmonitor.cpp:264
namespace f4m_142926ff0 {
struct Worker_142926ff0 {
    char pad00[8];
    HANDLE event;          // 08
    char pad10[8];
    char first[0x80];      // 18
    char second[1];        // 98
};
void BSThread_Close(void* member);

// Signals the worker's event, then runs BSThread_Close on its members at +0x98 and +0x18.
void BSSystemMonitor_TerminateThreads(Worker_142926ff0* worker)
{
    SetEvent(worker->event);
    BSThread_Close(worker->second);
    BSThread_Close(worker->first);
}
}   // namespace f4m_142926ff0

// @f4 0x142927020
// BSSystemMonitor::ProcessSocketBuffer   bssystemmonitor.cpp:576
namespace f4m_142927030 {
class BSSystemMonitorMessage
{
public:
    enum TYPE
    {
        TYPE_None = 0
    };
    unsigned int uiEndianFlag;
    unsigned int uiMsgSize;
    TYPE eType;
};

class BSSystemMonitor
{
    unsigned __int64 ProcessSocketBuffer(const unsigned char* apSocketBufferC, unsigned __int64 auiSocketBufferSize);
    void ProcessClientMessage(const BSSystemMonitorMessage& arMsgC);
};

// src: PC_PDB_2019 0x142927030
unsigned __int64 BSSystemMonitor::ProcessSocketBuffer(const unsigned char* apSocketBufferC, unsigned __int64 auiSocketBufferSize)
{
    unsigned __int64 uiOriginalSize = auiSocketBufferSize;
    bool bMore = auiSocketBufferSize >= sizeof(BSSystemMonitorMessage);
    while (bMore)
    {
        const BSSystemMonitorMessage* pMessage = reinterpret_cast<const BSSystemMonitorMessage*>(apSocketBufferC);
        bMore = auiSocketBufferSize >= pMessage->uiMsgSize;
        if (bMore)
        {
            ProcessClientMessage(*pMessage);
            apSocketBufferC += pMessage->uiMsgSize;
            auiSocketBufferSize -= pMessage->uiMsgSize;
            bMore = auiSocketBufferSize >= sizeof(BSSystemMonitorMessage);
        }
    }
    return uiOriginalSize - auiSocketBufferSize;
}
}   // namespace f4m_142927030

// @f4 0x142927830
// BSSystemMonitor::DoMemOpsThreadProc   bssystemmonitor.cpp:668
namespace f4m_142927840 {
extern "C" {
__declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(void *, unsigned long, int);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
}
struct MemoryOperation {
  unsigned type;
  char payload[0x204];
  unsigned __int64 address, size;
  unsigned flags, status;
  MemoryOperation() : type(0), address(0), size(0), flags(0), status(2) {}
};
struct PacketHeader {
  unsigned version, size, kind, count;
  PacketHeader(unsigned bytes) {
    size = bytes;
    count = 0;
    kind = 31;
    version = 1;
  }
};
struct MemoryOperationPacket : PacketHeader {
  MemoryOperation records[256];
  MemoryOperationPacket() : PacketHeader(sizeof(*this)) {}
};
struct ScratchBuffer {
  void *data;
};
extern void MemoryManager_AutoScrapBuffer_ctor(ScratchBuffer *, size_t, size_t);
extern void MemoryManager_AutoScrapBuffer_dtor(ScratchBuffer *);
struct RecordQueue {
  MemoryOperation *entries[2048];
  char cursors[0x200];
  MemoryOperation *BSTLocklessQueue_PtrMultiProdCons_Next();
  void BSTLocklessQueue_PtrMultiProdCons_Add(MemoryOperation *);
};
struct PacketWriter {
  virtual void send(unsigned &written, const void *data, unsigned size);
  char streamState[0x10];
};
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
inline void lockPacketWriter(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    SpinWait wait;
    while (_InterlockedCompareExchange(count, 1, 0) != 0)
      wait.wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}
inline void unlockPacketWriter(BSSpinLock &lock) {
  long depth = lock.lockCount;
  long *count = (long*)&lock.lockCount;
  if (depth - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, depth);
  } else {
    _InterlockedDecrement(count);
  }
}
struct BSSystemMonitor {
  void *thread;
  void *available, *returned;
  char workerState[0x58];
  PacketWriter writer;
  BSSpinLock writerLock;
  char control[0x50];
  volatile bool running;
  char eventState[0x1f];
  MemoryOperation pool[1024];
  RecordQueue pending, recycled;
  bool timedWait;
};
// src: BSSystemMonitor::MemOpsThread calls this routine on its monitor.
void BSSystemMonitor_DoMemOpsThreadProc(BSSystemMonitor *worker) {
  ScratchBuffer storage;
  MemoryManager_AutoScrapBuffer_ctor(&storage, sizeof(MemoryOperationPacket), 8);
  MemoryOperationPacket *packet = new (storage.data) MemoryOperationPacket;
  while (worker->running) {
    WaitForSingleObjectEx(worker->available, worker->timedWait ? 1000 : ~0ul,
                          false);
    while (MemoryOperation *record = worker->pending.BSTLocklessQueue_PtrMultiProdCons_Next()) {
      packet->records[packet->count] = *record;
      ++packet->count;
      worker->recycled.BSTLocklessQueue_PtrMultiProdCons_Add(record);
      SetEvent(worker->returned);
      if (packet->count == 256) {
        unsigned written;
        lockPacketWriter(worker->writerLock);
        worker->writer.send(written, packet, packet->size);
        unlockPacketWriter(worker->writerLock);
        new (packet) MemoryOperationPacket;
      }
    }
    if (packet->count) {
      unsigned written;
      lockPacketWriter(worker->writerLock);
      worker->writer.send(written, packet, packet->size);
      unlockPacketWriter(worker->writerLock);
      new (packet) MemoryOperationPacket;
    }
  }
  MemoryManager_AutoScrapBuffer_dtor(&storage);
}
}   // namespace f4m_142927840

// @f4 0x142927c00
// BSSystemMonitor::SocketThread::ThreadProc   bssystemmonitor.cpp:819
namespace f4m_142927c10 {
struct Object_142927c10 {
    char pad00[0x50];
    void* worker;  // 50
};
void ScrapHeap_SetMaxMemory(uint32_t size);
void BSSystemMonitor_DoSocketThreadProc(void* worker);

// Reserves 1 MB through ScrapHeap_SetMaxMemory, then runs BSSystemMonitor_DoSocketThreadProc on the worker at +0x50; answers 0.
uint32_t BSSystemMonitor_SocketThread_ThreadProc(Object_142927c10* object)
{
    ScrapHeap_SetMaxMemory(0x100000);
    BSSystemMonitor_DoSocketThreadProc(object->worker);
    return 0;
}
}   // namespace f4m_142927c10

// @f4 0x142927c30
// BSSystemMonitor::MemOpsThread::ThreadProc   bssystemmonitor.cpp:831
namespace f4m_142927c40 {
void ScrapHeap_SetMaxMemory(uint32_t size);
void BSSystemMonitor_DoMemOpsThreadProc(void* arg);

// src: RTTI (BSSystemMonitor::MemOpsThread)
namespace BSSystemMonitor {
class MemOpsThread
{
public:
    virtual void v0();
    virtual int BSSystemMonitor_MemOpsThread_ThreadProc();

    char pad08[0x50 - 0x8];
    void* data;
};

int MemOpsThread::BSSystemMonitor_MemOpsThread_ThreadProc()
{
    ScrapHeap_SetMaxMemory(0x100000);
    BSSystemMonitor_DoMemOpsThreadProc(data);
    return 0;
}
}
}   // namespace f4m_142927c40

// @f4 0x142927cd0
// <lambda_1e10ab1c486d553ebe418553290a9352>::operator()   bssystemmonitor.cpp:121
namespace f4m_142927ce0 {
class DispatchInterface142927ce0_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t lambda_1e10ab1c_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142927ce0_f*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint16_t value3 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x164);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(value4 + 0x110) = (*reinterpret_cast<const uint64_t*>(value4 + 0x110) + static_cast<uint64_t>(static_cast<uint32_t>(value3)));
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x160);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(value7 + 0x118) = (*reinterpret_cast<const uint64_t*>(value7 + 0x118) + static_cast<uint64_t>(value6));
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint32_t*>(value9 + 0x120) = (*reinterpret_cast<const uint32_t*>(value9 + 0x120) + 1);
        return 0;
    }
    return 0;
}
}   // namespace f4m_142927ce0

// @f4 0x142927d30
// <lambda_ca053472d85a5856f641e4250d6a97a0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142927d40 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_ca053472_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_142927d40

// @f4 0x142927db0
// <lambda_5dfa2f8274cdf1506d33ab3c071a18f9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_142927dc0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5dfa2f82_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142927dc0

// @f4 0x142927e40
// <lambda_3829320275eb596b85d4ead5f5aee3a2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142927e50 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_38293202_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142927e50

// @f4 0x142927e60
// <lambda_3829320275eb596b85d4ead5f5aee3a2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142927e70 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_38293202(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142927e70

// @f4 0x142927eb0
// <lambda_872494592aad644fc987183617a0a8a8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142927ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87249459_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_142927ec0

// @f4 0x142927f00
// <lambda_872494592aad644fc987183617a0a8a8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142927f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87249459(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_142927f10

// @f4 0x142927f80
// <lambda_363cf12c8f5d1e3dc6c592d2bc259c77>::operator()   bsresourceentrydb.h:1160
namespace f4m_142927f90 {
void BSResource_RHandleType_op_assign(void* apA, void* apB);
void SendModelInfoFunctor_op_call(void* apA, void* apB, void* apC);

void lambda_363cf12c_op_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_op_assign(apThis[1], apB);
	SendModelInfoFunctor_op_call(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_142927f90

// @f4 0x142927fc0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::CachedForEach<`anonymous namespace'::SendModelInfoFunctor>   bsresourceentrydb.h:1156
namespace f4m_142927fd0 {
// src: PC_PDB_2019 0x142927fd0
//
// Release an entry from inside a read-locked visit: build a {entry, out} query, run it
// under the holder's read lock so the database resolves the entry, then if one came back
// and the release action accepts it, push it onto the tail of the release queue. Buckets
// are 24 bytes each and the live count follows the 512-bucket array, so the bucket is
// chosen from the count and releases cycle through the ring.

struct Entry;
struct Query;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push(void *apBucket, Entry *apEntry);
extern "C" void BSResource_REntryCache_ForEach(void *apLock, Query *apQuery);

extern "C" void *DAT_1458cd0a0;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Query
{
    Entry  *m_pEntry;                   // +0x00
    Entry **m_ppOut;                    // +0x08
};

struct Lock
{
    char m_pad[0x80];
};

struct HolderB
{
    char  m_pad00[0x80];
    Lock  m_lock;                       // +0x80

    void Release(Entry *apEntry);
};

void HolderB::Release(Entry *apEntry)
{
    Entry *found = 0;

    Query query;
    query.m_pEntry = apEntry;
    query.m_ppOut  = &found;

    BSResource_REntryCache_ForEach(&m_lock, &query);

    if (found)
    {
        Entry *entry = found;
        EntryDBBase *db = (EntryDBBase *)DAT_1458cd0a0;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 511;

            Bucket *bucket = &queue.m_Buckets[a[0] & 511];
            BSResource_EntryQueue_Push(bucket, entry);
        }
    }
}
}   // namespace f4m_142927fd0

// @f4 0x142928120
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEach<<l   bsresourceentrycache.h:388
namespace f4m_142928130 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

// BSResource::REntryCache<...>::ForEach calls the stateful-object visitor with the cache and the functor.
extern "C" void BSResource_REntryCache_ForEachImpl(void* apCache, const void* apFunctor);

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }
};

class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {};

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class TType, class TCArgs>
class Entry;

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor);
};

typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
    DAP,
    64> NodeCacheTraits;

// The visitor's argument: the functor the caller passed.
struct Functor142928130;

// src: PC_PDB_2019 0x142928130
template <>
template <>
void REntryCache<NodeCacheTraits>::ForEach<Functor142928130>(const Functor142928130& arFunctor)
{
    SpinBackoff spinCount;
    uint32_t expected = Ctrl.Value & 0x7fffffffU;
    uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
    while (prev != expected) {
        if (static_cast<int32_t>(prev) < 0) {
            spinCount.Wait();
            expected = Ctrl.Value;
        } else {
            expected = prev;
        }
        expected &= 0x7fffffffU;
        prev = Ctrl.CompareExchange(expected, expected + 1);
    }
    BSResource_REntryCache_ForEachImpl(this, &arFunctor);
    Ctrl.Decrement();
}

} // namespace BSResource
}   // namespace f4m_142928130

// @f4 0x1429281d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEachImp   bsresourceentrycache.h:218
namespace f4m_1429281e0 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_1429281e0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1429281e0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1429281e0(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign(void* extra, StatefulObject* object);
uint32_t SendModelInfoFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4100;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1429281e0(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4100 && TryAcquire_1429281e0(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign(context->extra, current);
            result = SendModelInfoFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1429281e0

// @f4 0x142928380
// BSVisit::TraverseScenegraphGeometries<<lambda_1e10ab1c486d553ebe418553290a9352> >   bsnodevisitation.h:165
namespace f4m_142928390 {
namespace BSVisit {
    enum BSVisitControl {
        BSVisitControl_Continue = 0,
        BSVisitControl_Stop = 1
    };
}

struct Block64 {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

struct BSSystemMonitor {
    Block64 b00, b40, b80, bc0;
    uint64_t f100, f108;
    uint64_t uiTriangles;
    uint64_t uiVertices;
    uint32_t uiGeometries;
};

struct BSTriShapeData {
    Block64 b00, b40, b80, bc0, b100;
    uint64_t f140, f148, f150, f158;
    uint32_t uiNumVertices;
    uint16_t usNumTriangles;
};

class NiNode;

class BSGeometry {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual BSTriShapeData* IsTriShape();
};

class NiAVObject {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual BSGeometry* IsGeometry();
};

class NiNode : public NiAVObject {
public:
    Block64 b08, b48, b88, bc8;
    uint64_t f108, f110, f118, f120;
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usCount;

    uint16_t GetArrayCount() const { return usCount; }
    NiAVObject* GetAt(uint32_t auiIndex) const { return ppChildren[auiIndex]; }
};

struct GeometryStatsVisitor {
    BSSystemMonitor* pMonitor;

    BSVisit::BSVisitControl operator()(BSGeometry* apGeom) const {
        if (BSTriShapeData* pTri = apGeom->IsTriShape()) {
            pMonitor->uiTriangles += pTri->usNumTriangles;
            pMonitor->uiVertices += pTri->uiNumVertices;
            ++pMonitor->uiGeometries;
        }
        return BSVisit::BSVisitControl_Continue;
    }
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries(NiAVObject* apAVObject, const GeometryStatsVisitor& visitor)
{
    BSVisit::BSVisitControl result = BSVisit::BSVisitControl_Continue;
    if (apAVObject) {
        if (BSGeometry* pGeom = apAVObject->IsGeometry()) {
            result = visitor(pGeom);
        } else if (NiNode* pNode = apAVObject->IsNode()) {
            uint32_t uiCount = pNode->GetArrayCount();
            for (uint32_t i = 0; i < uiCount; ++i) {
                if (result == BSVisit::BSVisitControl_Stop) {
                    break;
                }
                result = BSVisit_TraverseScenegraphGeometries(pNode->GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142928390

// @f4 0x142928540
// BSTLocklessQueue::ObjMultiProdCons<BSSystemMonitorMessageMemOps::MemOp,1024,0>::ObjMultiProdCons<BSSystemMonitorMessageMemOps::MemOp,1024,0>
namespace f4m_142928550 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142928550

// @f4 0x142928560
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp,2048,0>,BSSystemMonitorMessageMemOps::MemOp,1024,0>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCo   bstlocklessqueue.h:386
namespace f4m_142928570 {
namespace BSCoreUtils {
struct StackTrace {
    unsigned count;
    void* frames[64];
    StackTrace() : count(0) {}
};
}
enum MEM_CONTEXT : int;
class BSSystemMonitorMessageMemOps {
public:
    class MemOp {
        enum TYPE : int;
        BSCoreUtils::StackTrace StackTrace;
        unsigned __int64 uiAddress, uiSize;
        TYPE eType;
        MEM_CONTEXT eContext;
    public:
        MemOp() : uiAddress(0), uiSize(0), eType(TYPE(0)), eContext(MEM_CONTEXT(2)) {}
    };
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    __declspec(align(64)) T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    __declspec(align(128)) Queue Queued;
    Queue Free;
    ObjQueueBase();
};
typedef PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> PointerQueue;

// src: PC_PDB_2019 0x142928570
template <> ObjQueueBase<PointerQueue, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 1024; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&Free, &ObjectA[i]);
}
}
}   // namespace f4m_142928570

// @f4 0x142928870
// BSSystemMonitorMessageModelInfoSendPacket::BSSystemMonitorMessageModelInfoSendPacket   bssystemmonitormessage.h:1567
namespace f4m_142928880 {
class BSSystemMonitorMessage
{
public:
    BSSystemMonitorMessage(unsigned int auiType, unsigned int auiSize) { Size = auiSize; Type = auiType; Version = 1; }
    unsigned int Version;
    unsigned int Size;
    unsigned int Type;
};

class BSSystemMonitorMessageModelInfoSendPacket : public BSSystemMonitorMessage
{
public:
    struct ModelInfo
    {
        ModelInfo() : uiC(0), uiD(0), uiE(0), uiF(0) { memset(Name, 0, sizeof(Name)); }
        char Name[0x100];
        struct A { A() : a(0) {} unsigned __int64 a; } uiA;
        struct B { B() : b(0) {} unsigned int b; } uiB;
        unsigned __int64 uiC;
        unsigned __int64 uiD;
        unsigned __int64 uiE;
        unsigned int uiF;
    };

    BSSystemMonitorMessageModelInfoSendPacket();

    unsigned int NumInfo;
    ModelInfo InfoA[64];
};

// src: PC_PDB_2019 0x142928880
BSSystemMonitorMessageModelInfoSendPacket::BSSystemMonitorMessageModelInfoSendPacket()
    : BSSystemMonitorMessage(0x27, sizeof(BSSystemMonitorMessageModelInfoSendPacket)), NumInfo(0)
{
}
}   // namespace f4m_142928880

// @f4 0x142928900
// BSSystemMonitorMessageScreenshotData::BSSystemMonitorMessageScreenshotData   bssystemmonitormessage.h:1703
namespace f4m_142928910 {
struct Message_142928910 {
    uint32_t kind;     // 00
    uint32_t flags;    // 04
    uint32_t code;     // 08
    char pad0c[4];
    void* sender;      // 10
    size_t size;       // 18
    char data[0x1000]; // 20
};

// Builds a kind-1 message (flags 0x1020, code 0x2a) from the sender and up to 4 KB of data.
Message_142928910* BSSystemMonitorMessageScreenshotData_ctor(Message_142928910* message, void* sender, const void* data, size_t size)
{
    message->sender = sender;
    message->flags = 0x1020;
    message->code = 0x2A;
    message->kind = 1;
    message->size = size;
    memcpy_s(message->data, 0x1000, data, size);
    return message;
}
}   // namespace f4m_142928910

// @f4 0x1429289a0
// BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket   bssystemmonitormessage.h:1419
namespace f4m_1429289b0 {
// src: PC_PDB_2019 0x1429289b0 (declaration types; members are read and written at byte offsets)
// BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket(void) (symbols file)

// BSSystemMonitorMessage: version, packet size and message type.
struct BSSystemMonitorMessage1429289b0
{
    uint32_t version;
    uint32_t size;
    uint32_t type;

    BSSystemMonitorMessage1429289b0(uint32_t a_size, uint32_t a_type) : size(a_size), type(a_type)
    {
        version = 1;
    }
};

template<class T>
struct Zeroed1429289b0
{
    T value;

    Zeroed1429289b0() : value(0) {}
};

// src: RTTI
class BSSystemMonitorMessageTextureInfoSendPacket : public BSSystemMonitorMessage1429289b0
{
public:
    // src: RTTI
    struct TextureInfo
    {
        char name[0x100];           // 0x000
        char format[8];             // 0x100
        uint64_t unk108;            // 0x108
        Zeroed1429289b0<uint32_t> unk110;   // 0x110
        uint64_t unk118;            // 0x118
        uint64_t unk120;            // 0x120
        uint32_t unk128;            // 0x128
        uint32_t unk12C;            // 0x12C
        uint32_t unk130;            // 0x130
        uint32_t unk134;            // 0x134
        uint16_t unk138;            // 0x138
        uint64_t unk140;            // 0x140

        TextureInfo() :
            unk108(0), unk118(0), unk120(0),
            unk128(0), unk12C(0), unk130(0), unk134(0), unk138(0), unk140(0)
        {
            memset(format, 0, sizeof(format));
            memset(name, 0, sizeof(name));
        }
    };

    BSSystemMonitorMessageTextureInfoSendPacket();

    uint32_t count;                 // 0x0C
    TextureInfo textures[64];       // 0x10
};

BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket() :
    BSSystemMonitorMessage1429289b0((uint32_t)sizeof(BSSystemMonitorMessageTextureInfoSendPacket), 0x23),
    count(0)
{
}
}   // namespace f4m_1429289b0

// @f4 0x142928a40
// BSSystemMonitorMessageMemOps::MemOp::MemOp   bssystemmonitormessage.h:1304
namespace f4m_142928a50 {
namespace BSCoreUtils {

// Captured return addresses: the frame count is followed by the frame array.  src: PC_PDB_2019 layout (520 bytes)
struct StackTrace {
    StackTrace() { uiFrameCount = 0; }

    uint32_t uiFrameCount;
    uint32_t uiPadding;
    void* apFrames[64];
};

} // namespace BSCoreUtils

// Execution context recorded with a memory operation.  src: PC_PDB_2019
enum MEM_CONTEXT : int {
    MEM_CONTEXT_None = 0
};

extern "C" {

// Frame count used when capturing a stack trace.  src: data reference in the original
extern uint32_t BSCoreUtils_StackTrace_uiFramesS;

__declspec(dllimport) unsigned short RtlCaptureStackBackTrace(
    unsigned long FramesToSkip,
    unsigned long FramesToCapture,
    void** BackTrace,
    unsigned long* BackTraceHash);

} // extern "C"

namespace BSSystemMonitorMessageMemOps {

// One recorded memory operation.  src: PC_PDB_2019 layout (544 bytes)
class MemOp {
public:
    enum TYPE : int {
        TYPE_None = 0
    };

    MemOp(TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext);

    BSCoreUtils::StackTrace StackTrace;
    unsigned __int64 uiAddress;
    unsigned __int64 uiSize;
    TYPE eType;
    MEM_CONTEXT eContext;
};

} // namespace BSSystemMonitorMessageMemOps

// src: PC_PDB_2019 0x142928a50
BSSystemMonitorMessageMemOps::MemOp::MemOp(
    TYPE aeType,
    unsigned __int64 auiAddress,
    unsigned __int64 auiSize,
    MEM_CONTEXT aeContext)
{
    uiAddress = auiAddress;
    uiSize = auiSize;
    eType = aeType;
    eContext = aeContext;
    StackTrace.uiFrameCount = RtlCaptureStackBackTrace(4, BSCoreUtils_StackTrace_uiFramesS, StackTrace.apFrames, 0);
}
}   // namespace f4m_142928a50

// @f4 0x142928ad0
// BSSystemMonitor::MemOpsThread::MemOpsThread
namespace f4m_142928ae0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSThread_ctor(ConstructedObject* object);

extern const char DAT_1430a1c00;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSSystemMonitor_MemOpsThread_ctor(ConstructedObject* object)
{
    BSThread_ctor(object);
    object->vtable = &DAT_1430a1c00;
    return object;
}
}   // namespace f4m_142928ae0

// @f4 0x142928b00
// BSSystemMonitorMessageModelInfoSendPacket::ModelInfo::ModelInfo   bssystemmonitormessage.h:1580
namespace f4m_142928b10 {
struct Object_142928b10 {
    char data[0x100];  // 000
    void* a;           // 100
    uint32_t b;        // 108
    char pad10c[4];
    void* c;           // 110
    void* d;           // 118
    void* e;           // 120
    uint32_t f;        // 128
};

// Constructs the object: clears the fields after the 256-byte block, then the block.
Object_142928b10* BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_ctor(Object_142928b10* object)
{
    object->a = 0;
    object->b = 0;
    object->c = 0;
    object->d = 0;
    object->e = 0;
    object->f = 0;
    memset(object->data, 0, sizeof(object->data));
    return object;
}
}   // namespace f4m_142928b10

// @f4 0x142928b60
// BSSystemMonitor::SocketThread::SocketThread
namespace f4m_142928b70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_1430a1be8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSSystemMonitor_SocketThread_ctor();
};
// Base class constructor.
void BSThread_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSSystemMonitor_SocketThread_ctor()
{
    BSThread_ctor(this);
    vftable = DAT_1430a1be8;
    return this;
}
}   // namespace f4m_142928b70

// @f4 0x142928ba0
// BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo::TextureInfo   bssystemmonitormessage.h:1435
namespace f4m_142928bb0 {
struct ShaderGroup {
    __forceinline ShaderGroup()
        : unk108(0), unk110(0), unk118(0), unk120(0), unk128(0), unk130(0), unk138(0), unk140(0) {}

    uint64_t unk108;
    uint32_t unk110;
    uint32_t pad114;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint16_t unk138;
    uint8_t pad13a[6];
    uint64_t unk140;
};

struct ShaderState {
    __forceinline ShaderState() {
        unk100 = 0;
        memset(buffer, 0, sizeof(buffer));
    }

    ShaderState* BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_ctor();

    uint8_t buffer[0x100];
    uint64_t unk100;
    ShaderGroup group;
};

// Constructs the state in place.
ShaderState* ShaderState::BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_ctor() {
    this->ShaderState::ShaderState();
    return this;
}
}   // namespace f4m_142928bb0

// @f4 0x142928c80
// BSTEventSource<BSSysMonFrameCaptured>::~BSTEventSource<BSSysMonFrameCaptured>
namespace f4m_142928c90 {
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
}   // namespace f4m_142928c90

// @f4 0x142928d80
// BSSystemMonitorMessageModelInfoSendPacket::ModelInfo::operator=   bssystemmonitormessage.h:1588
namespace f4m_142928d90 {
// BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_op_assign: copies a fixed-size named record into another instance and returns the destination.
// The 256-byte name buffer is copied with strcpy_s; the remaining scalar fields are copied by value.

struct NamedRecord {
    char name[0x100];
    uint32_t idLow;
    uint32_t idHigh;
    int32_t tag;
    uint64_t a;
    uint64_t b;
    int32_t c;
    int32_t d;
    int32_t e;
};

NamedRecord* BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_op_assign(NamedRecord* dst, const NamedRecord* src) {
    strcpy_s(dst->name, sizeof(dst->name), src->name);
    dst->tag = src->tag;
    uint64_t id = ((uint64_t)src->idHigh << 32) | src->idLow;
    dst->idLow = (uint32_t)id;
    dst->idHigh = (uint32_t)(id >> 32);
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->e = src->e;
    return dst;
}
}   // namespace f4m_142928d90

// @f4 0x142928e20
// BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo::operator=   bssystemmonitormessage.h:1444
namespace f4m_142928e30 {
namespace BSResource
{
    // Hashed file name and extension of a resource path.
    struct FileID
    {
        unsigned int file;
        unsigned int ext;
    };

    // FileID plus the hashed directory. Member names follow the modding community's headers.
    struct ID : FileID
    {
        // The game copies an ID the same way wherever it assigns one: the directory hash first, then file and
        // extension together as one 64-bit value.
        ID& operator=(const ID& aOther)
        {
            dir = aOther.dir;
            // Q14: the 64-bit round trip is written out because the game's code packs and unpacks the two
            // hashes like this; a plain member-wise copy compiles to two 32-bit moves instead.
            unsigned __int64 fileAndExt = (static_cast<unsigned __int64>(aOther.ext) << 32) | aOther.file;
            file = static_cast<unsigned int>(fileAndExt);
            ext = static_cast<unsigned int>(fileAndExt >> 32);
            return *this;
        }

        unsigned int dir;
    };
}

class BSSystemMonitorMessageTextureInfoSendPacket
{
public:
    struct TextureInfo
    {
        const TextureInfo& operator=(const TextureInfo& arOther);

        char Name[256];
        char Format[8];
        BSResource::ID ResourceId;
        __int64 MemorySize;
        __int64 TotalSize;
        unsigned int Height;
        unsigned int Width;
        unsigned int ArrayCount;
        unsigned int MipCount;
        unsigned short MinLOD;
        __int64 RefCount;
    };
};

// src: PC_PDB_2019 0x142928e30
const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo& BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo::operator=(const TextureInfo& arOther)
{
    strcpy_s(Name, arOther.Name);
    strcpy_s(Format, arOther.Format);
    ResourceId = arOther.ResourceId;
    MemorySize = arOther.MemorySize;
    TotalSize = arOther.TotalSize;
    Height = arOther.Height;
    Width = arOther.Width;
    ArrayCount = arOther.ArrayCount;
    MipCount = arOther.MipCount;
    MinLOD = arOther.MinLOD;
    RefCount = arOther.RefCount;
    return *this;
}
}   // namespace f4m_142928e30

// @f4 0x142928f50
// `anonymous namespace'::SendModelInfoFunctor::operator()   bssystemmonitor.cpp:108
namespace f4m_142928f60 {
// src: PC_PDB_2019 0x142928f60

extern "C" const char* BSFixedString_QString(const BSFixedString* pName);
extern "C" void BSSystemMonitor_SendClientMessage(void* pMonitor, void* pPacket);
extern "C" void BSVisit_TraverseScenegraphGeometries(void* pNode, void* pFunctor);
extern "C" void memset_f(void* pDest, int iValue, unsigned int uiSize);

struct BSResourceID
{
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
    unsigned int uiDir;    // 0x08
};

struct NiTransform
{
    float m_fRotate[9];      // 0x00
    float m_fTranslate[3];   // 0x24
    float m_fScale;          // 0x30
};

class NiNode
{
public:
    virtual void Unk00();       // 0x00
    virtual void DeleteThis();  // 0x08

    long m_uiRefCount;          // 0x08
    char m_pad0C[4];            // 0x0C
    BSFixedString m_kName;      // 0x10
    char m_pad18[0x24];         // 0x18
    NiTransform m_kLocal;       // 0x3C
};

struct BSModelDBEntry
{
    char m_pad00[0x20];         // 0x00
    NiNode* m_pObject;          // 0x20
};

struct BSModelDBHandle
{
    BSModelDBEntry* pEntry;     // 0x00
};

// src: PDB 1.10.155
struct BSSystemMonitorModelInfo
{
    char Name[0x100];                   // 0x000
    BSResourceID ResourceId;            // 0x100
    unsigned __int64 VertexCount;       // 0x110
    unsigned __int64 TriangleCount;     // 0x118
    unsigned int GeometryCount;         // 0x120
    float Scale;                        // 0x124
    unsigned int RefCount;              // 0x128
};

// src: PDB 1.10.155
struct BSSystemMonitorModelInfoSendPacket
{
    void* pUnk00;                               // 0x00
    unsigned int unk08;                         // 0x08
    unsigned int NumInfo;                       // 0x0C
    BSSystemMonitorModelInfo Info[64];          // 0x10
};

struct ModelInfoFunctor
{
    BSSystemMonitorModelInfo* pInfo;    // 0x00
};

struct SendModelInfoFunctor
{
    void* Monitor;                                  // 0x00
    BSSystemMonitorModelInfoSendPacket* PacketMessage;   // 0x08

    int operator()(const BSResourceID& arId, const BSModelDBHandle& aHandle);
};

int SendModelInfoFunctor::operator()(const BSResourceID& arId, const BSModelDBHandle& aHandle)
{
    NiNode* model = aHandle.pEntry->m_pObject;
    if ( model )
        _InterlockedIncrement(&model->m_uiRefCount);

    BSSystemMonitorModelInfo info;
    info.ResourceId.uiFile = 0;
    info.ResourceId.uiExt = 0;
    info.ResourceId.uiDir = 0;
    info.VertexCount = 0;
    info.TriangleCount = 0;
    info.GeometryCount = 0;
    info.Scale = 0.0f;
    info.RefCount = 0;
    memset_f(info.Name, 0, sizeof(info.Name));

    strcpy_s(info.Name, sizeof(info.Name), BSFixedString_QString(&model->m_kName));

    // the model resource id travels as one 64-bit file id plus its directory
    info.ResourceId.uiDir = arId.uiDir;
    unsigned __int64 fileId = (static_cast<unsigned __int64>(arId.uiExt) << 32) | arId.uiFile;
    info.ResourceId.uiFile = static_cast<unsigned int>(fileId);
    info.ResourceId.uiExt = static_cast<unsigned int>(fileId >> 32);
    info.Scale = model->m_kLocal.m_fScale;
    info.RefCount = model->m_uiRefCount;

    ModelInfoFunctor acc;
    acc.pInfo = &info;
    BSVisit_TraverseScenegraphGeometries(model, &acc);

    BSSystemMonitorModelInfoSendPacket* packet = this->PacketMessage;
    BSSystemMonitorModelInfo* pInfo = &packet->Info[packet->NumInfo];
    strcpy_s(pInfo->Name, sizeof(pInfo->Name), info.Name);
    pInfo->ResourceId.uiDir = info.ResourceId.uiDir;
    unsigned __int64 recordId = (static_cast<unsigned __int64>(info.ResourceId.uiExt) << 32) | info.ResourceId.uiFile;
    pInfo->ResourceId.uiFile = static_cast<unsigned int>(recordId);
    pInfo->ResourceId.uiExt = static_cast<unsigned int>(recordId >> 32);
    pInfo->VertexCount = info.VertexCount;
    pInfo->TriangleCount = info.TriangleCount;
    pInfo->GeometryCount = info.GeometryCount;
    pInfo->Scale = info.Scale;
    pInfo->RefCount = info.RefCount;
    ++packet->NumInfo;

    if ( this->PacketMessage->NumInfo == 64 )
    {
        BSSystemMonitor_SendClientMessage(this->Monitor, this->PacketMessage);
        this->PacketMessage->NumInfo = 0;
    }

    if ( _InterlockedDecrement(&model->m_uiRefCount) == 0 )
        model->DeleteThis();

    return 1;
}
}   // namespace f4m_142928f60

// @f4 0x1429290f0
// BSSystemMonitor::MemOpsThread::`scalar deleting destructor'
namespace f4m_142929100 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThread_dtor(void*, int);

void* BSSystemMonitor_MemOpsThread_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSThread_dtor(apArg1, apArg2);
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
}   // namespace f4m_142929100

// @f4 0x142929150
// BSSystemMonitor::SocketThread::`scalar deleting destructor'
namespace f4m_142929160 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThread_dtor(void*, int);

void* BSSystemMonitor_SocketThread_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSThread_dtor(apArg1, apArg2);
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
}   // namespace f4m_142929160

// @f4 0x1429292e0
// BSSystemMonitorMessageModelInfoSendPacket::AddInfo   bssystemmonitormessage.h:1635
namespace f4m_1429292f0 {
extern "C" void BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_op_assign(void* item);

// One record of the list, 0x130 bytes.
// src: reasoned name
struct Record {
    char data[0x130];
};

// A counted list: the count sits before the inline record storage.
// src: reasoned name
struct RecordList {
    char pad0[0xc];
    uint32_t count;   // +0x0c
    Record records[1]; // +0x10
};

// Constructs a default record at the end of the list and counts it.
// src: reasoned name
void AppendRecord(RecordList* self)
{
    BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_op_assign(&self->records[self->count]);
    ++self->count;
}
}   // namespace f4m_1429292f0

// @f4 0x142929310
// BSSystemMonitorMessageTextureInfoSendPacket::AddInfo   bssystemmonitormessage.h:1502
namespace f4m_142929320 {
// A record stored in the table below: a 256-character name, an 8-character extension and the
// per-record data that follows them.
struct TableEntry {
    char name[0x100];
    char extension[8];
    uint32_t field108;
    uint32_t field10c;
    uint32_t field110;
    uint32_t unk114;
    uint64_t field118;
    uint64_t field120;
    uint32_t field128;
    uint32_t field12c;
    uint32_t field130;
    uint32_t field134;
    uint16_t field138;
    uint16_t unk13a;
    uint32_t unk13c;
    uint64_t field140;
};

// Copies one record over another.  Defined elsewhere.
void BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_op_assign(TableEntry* dest, const TableEntry* source);

// A table whose records live directly behind a small header.
struct EntryTable {
    void* vtable;
    uint32_t unk08;
    uint32_t count;
    TableEntry entries[1];
};

// Appends a copy of the given record to the table and returns nothing.
void BSSystemMonitorMessageTextureInfoSendPacket_AddInfo(EntryTable* table, const TableEntry* entry)
{
    TableEntry* slot = &table->entries[table->count];
    BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_op_assign(slot, entry);
    table->count++;
}
}   // namespace f4m_142929320

// @f4 0x142929340
// BSSystemMonitorMessageMemOps::AddMemOp   bssystemmonitormessage.h:1360
namespace f4m_142929350 {
// src: reasoned from the target's 0x220-byte element stride and 16-byte alignment
struct __declspec(align(16)) Record {
    __m128 fields[0x220 / sizeof(__m128)];
};

struct RecordArray {
    uint32_t reserved[3];
    uint32_t size;
    Record records[1];
};

// src: reasoned name - appends a record to the array and advances the count
void AppendRecord(RecordArray* array, const Record& value)
{
    array->records[array->size] = value;
    ++array->size;
}
}   // namespace f4m_142929350

// @f4 0x142929440
// BSCaptureStackBackTrace   bscoreutils_win32.inl:122
namespace f4m_142929450 {
extern uint32_t BSCoreUtils_StackTrace_uiFramesS;
struct Trace_142929450 {
    uint32_t count;     // 00
    char pad04[4];
    void* frames[1];    // 08
};

// Captures the call stack (up to the limit at 0x143845970 frames, skipping skip) into the trace.
void BSCaptureStackBackTrace_f(Trace_142929450* trace, uint32_t skip)
{
    trace->count = RtlCaptureStackBackTrace(skip, BSCoreUtils_StackTrace_uiFramesS, trace->frames, 0);
}
}   // namespace f4m_142929450

// @f4 0x142b50420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142b50430 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142b50430

// @f4 0x142b50430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b50440 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142b50440

// @f4 0x142b50440
// `anonymous namespace'::`dynamic initializer for 'DefaultVersionStringC''   bssystemmonitor.cpp:33
namespace f4m_142b50450 {
class BSFixedString;

extern BSFixedString DefaultVersionStringC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DefaultVersionStringC();

// src: The initializer's string literal supplies the name.
void InitializeNAFixedString()
{
    BSFixedString_ctor(&DefaultVersionStringC_f, "NA");
    atexit_f(destroy_DefaultVersionStringC);
}
}   // namespace f4m_142b50450

// @f4 0x142b50470
// `anonymous namespace'::`dynamic initializer for 'FrameCapturedEventSource''   bssystemmonitor.cpp:98
namespace f4m_142b50480 {
struct ArrayStorage;
struct ArrayCount;

extern volatile uint64_t DAT_1467338b0;
extern volatile uint32_t DAT_1467338b4;
extern ArrayStorage DAT_1467338b8;
extern ArrayCount DAT_1467338c8;
extern ArrayStorage DAT_1467338d0;
extern ArrayCount DAT_1467338e0;
extern ArrayStorage DAT_1467338e8;
extern ArrayCount DAT_1467338f8;
extern bool DAT_146733900;

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);
void destroy_FrameCapturedEventSource();
int atexit_f(void (*cleanup)());

void init_FrameCapturedEventSource()
{
    DAT_1467338b4 = 0;
    (void)DAT_1467338b0;
    BSTArrayHeapAllocator_ctor(&DAT_1467338b8);
    BSTArrayBase_ctor(&DAT_1467338c8);
    BSTArrayHeapAllocator_ctor(&DAT_1467338d0);
    BSTArrayBase_ctor(&DAT_1467338e0);
    BSTArrayHeapAllocator_ctor(&DAT_1467338e8);
    BSTArrayBase_ctor(&DAT_1467338f8);
    DAT_146733900 = false;
    atexit_f(destroy_FrameCapturedEventSource);
}
}   // namespace f4m_142b50480

// @f4 0x142b50540
// `anonymous namespace'::`dynamic initializer for 'MemOpsThreadNameC''   bssystemmonitor.cpp:32
namespace f4m_142b50550 {
class BSFixedString;

extern BSFixedString MemOpsThreadNameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MemOpsThreadNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSSysMonMemOpsFixedString()
{
    BSFixedString_ctor(&MemOpsThreadNameC_f, "BSSysMonMemOps");
    atexit_f(destroy_MemOpsThreadNameC);
}
}   // namespace f4m_142b50550

// @f4 0x142b50570
// `anonymous namespace'::`dynamic initializer for 'SocketThreadNameC''   bssystemmonitor.cpp:31
namespace f4m_142b50580 {
class BSFixedString;

extern BSFixedString SocketThreadNameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_SocketThreadNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSSysMonSocketFixedString()
{
    BSFixedString_ctor(&SocketThreadNameC_f, "BSSysMonSocket");
    atexit_f(destroy_SocketThreadNameC);
}
}   // namespace f4m_142b50580

// @f4 0x142b505a0
// `anonymous namespace'::`dynamic initializer for 'TimerAS''   bssystemmonitor.cpp:95
namespace f4m_142b505b0 {
struct Timer_142b505b0
{
    __m128i start;
    float value10;
    float value14;
    uint64_t value18;
    uint64_t value20;
    uint64_t value28;
    __m128i stop;
    uint64_t value40;
};

extern Timer_142b505b0 TimerAS_f;

// src: PC_PDB_2019 0x142b505b0
void init_TimerAS()
{
    TimerAS_f.value10 = 0.0f;
    TimerAS_f.value14 = 0.0f;
    TimerAS_f.value18 = 0;
    TimerAS_f.value20 = 0;
    TimerAS_f.value28 = 0;
    TimerAS_f.start = _mm_setzero_si128();
    TimerAS_f.stop = _mm_setzero_si128();
    TimerAS_f.value40 = 0;
}
}   // namespace f4m_142b505b0

// @f4 0x142c0bc40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142c0bc50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142c0bc50

// @f4 0x142c0bc50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0bc60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142c0bc60

// @f4 0x142c0bc60
// `anonymous namespace'::`dynamic atexit destructor for 'DefaultVersionStringC''
namespace f4m_142c0bc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultVersionStringC_f;
void BSFixedString_dtor(void *object);

void destroy_DefaultVersionStringC() { BSFixedString_dtor(&DefaultVersionStringC_f); }
}   // namespace f4m_142c0bc70

// @f4 0x142c0bc70
// `anonymous namespace'::`dynamic atexit destructor for 'FrameCapturedEventSource''
namespace f4m_142c0bc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1467338b0;
void BSTEventSource_dtor(void *object);

void destroy_FrameCapturedEventSource_2() { BSTEventSource_dtor(&DAT_1467338b0); }
}   // namespace f4m_142c0bc80

// @f4 0x142c0bc80
// `anonymous namespace'::`dynamic atexit destructor for 'MemOpsThreadNameC''
namespace f4m_142c0bc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MemOpsThreadNameC_f;
void BSFixedString_dtor(void *object);

void destroy_MemOpsThreadNameC() { BSFixedString_dtor(&MemOpsThreadNameC_f); }
}   // namespace f4m_142c0bc90

// @f4 0x142c0bc90
// `anonymous namespace'::`dynamic atexit destructor for 'SocketThreadNameC''
namespace f4m_142c0bca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SocketThreadNameC_f;
void BSFixedString_dtor(void *object);

void destroy_SocketThreadNameC() { BSFixedString_dtor(&SocketThreadNameC_f); }
}   // namespace f4m_142c0bca0
