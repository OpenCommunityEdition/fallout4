#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include <cstdint>

// @f4 0x1419edfa0
// hkgpJobQueue::hkgpJobQueue   hkgpjobqueue.cpp:18
namespace f4m_1419edfb0 {
struct HashSlot_1419e2670;
struct HashTable_1419e2670;

void hkArrayUtil_reserve(HashSlot_1419e2670*,void*,HashTable_1419e2670*,int,int);
extern void* hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4bb83;

struct HardwareInfo_1419edfb0
{
    char pad00[0x10];
    int numThreads;
};

extern HardwareInfo_1419edfb0* hkSingleton_s_instance;

struct BlockAllocator_1419edfb0
{
    virtual void unk00();
    virtual void* unk08(int numBytes);
};

extern DWORD hkMemoryRouter_s_memoryRouter;

struct MemoryRouter_1419edfb0
{
    char m_pad00[0x58];
    BlockAllocator_1419edfb0* m_heap;
};

inline void* heapAlloc_1419edfb0(int numBytes)
{
    return static_cast<MemoryRouter_1419edfb0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->m_heap->unk08(numBytes);
}

struct Result_1419edfb0
{
    int m_value;
};

// src: PC_PDB_2019 hkThread
class hkThread;

void hkThread_startThread(hkThread* thread, Result_1419edfb0* result, void* (*func)(void*), void* parameter, const char* name,
                   int stackSize);

// src: PC_PDB_2019 0x14174e170
class hkCriticalSection
{
public:
    void* operator new(size_t numBytes) throw() { return heapAlloc_1419edfb0(static_cast<int>(numBytes)); }  // src: PC_PDB_2019 0x14175b4f0

    hkCriticalSection(int spinCount) throw();  // src: PC_PDB_2019 0x14174e170

    char m_section[0x28];
};

// src: PC_PDB_2019 0x1418e7290
class hkSemaphore
{
public:
    hkSemaphore(int initialCount, int maxCount, int priority) throw();  // src: PC_PDB_2019 0x1418e7290

    void* m_semaphore;
};

// src: PC_PDB_2019 0x14174e1a0
class hkThread
{
public:
    void* operator new(size_t numBytes) throw() { return heapAlloc_1419edfb0(static_cast<int>(numBytes)); }  // src: PC_PDB_2019 0x1419eec90

    hkThread() throw();  // src: PC_PDB_2019 0x14174e1a0

    void* m_thread;
    unsigned __int64 m_threadId;
};

template <class T>
struct Object_1419edfb0
{
    Object_1419edfb0() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000)) {}
    Object_1419edfb0(T* data, int capacityAndFlags) : m_data(data), m_size(0), m_capacityAndFlags(capacityAndFlags) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void setSize(int size, const T& fill)
    {
        const int capacity = getCapacity();
        if (capacity < size)
        {
            const int doubled = capacity * 2;
            Result_1419edfb0 result;
            hkArrayUtil_reserve(reinterpret_cast<HashSlot_1419e2670*>(&result), &hkContainerHeapAllocator_s_alloc,
                          reinterpret_cast<HashTable_1419e2670*>(this), size < doubled ? doubled : size, sizeof(T));
        }
        const int count = size - m_size;
        T* destination = m_data + m_size;
        for (int i = 0; i < count; ++i)
        {
            destination[i] = fill;
        }
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, int N>
struct InplaceArray_1419edfb0 : Object_1419edfb0<T>
{
    InplaceArray_1419edfb0() : Object_1419edfb0<T>(m_storage, static_cast<int>(0x80000000) | N) {}

    T m_storage[N];
};

// src: PC_PDB_2019 hkgpJobQueue
struct hkgpJobQueue
{
    hkgpJobQueue(int numThreads);

private:
    static void* threadStart(void* parameter);  // src: PC_PDB_2019 0x1419ee980

    InplaceArray_1419edfb0<hkThread*, 8> m_threads;
    hkCriticalSection* m_jobsLock;
    hkSemaphore* m_newJobEvent;
    hkSemaphore* m_endJobEvent;
    hkSemaphore* m_endThreadEvent;
    Object_1419edfb0<void*> m_jobs;
    Object_1419edfb0<void*> m_jobsToDelete;
    Object_1419edfb0<int> m_pendingJobIds;
    int m_numPendings;
};

// src: PC_PDB_2019 0x1419edfb0
hkgpJobQueue::hkgpJobQueue(int numThreads)
{
    if (numThreads <= 0)
    {
        numThreads = hkSingleton_s_instance->numThreads;
    }
    m_numPendings = 0;
    m_jobsLock = new hkCriticalSection(0);
    m_newJobEvent = new (heapAlloc_1419edfb0(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_endJobEvent = new (heapAlloc_1419edfb0(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_endThreadEvent = new (heapAlloc_1419edfb0(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_threads.setSize(numThreads, 0);
    if (numThreads > 1)
    {
        for (int i = 0; i < numThreads; ++i)
        {
            m_threads.m_data[i] = new hkThread();
            Result_1419edfb0 result;
            hkThread_startThread(m_threads.m_data[i], &result, threadStart, this, &DAT_142c4bb83, 0);
        }
    }
}
}   // namespace f4m_1419edfb0

// @f4 0x1419ee4e0
// hkgpJobQueue::waitForCompletion   hkgpjobqueue.cpp:89
namespace f4m_1419ee4f0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

class hkThread;
class hkSemaphore;
extern "C" void hkSemaphore_acquire(hkSemaphore* semaphore);

// Havok 2014.1 hkgpJobQueue.h
struct hkgpJobQueue
{
private:
    struct IJob
    {
        virtual ~IJob() {}
        virtual void run() const = 0;

        int m_id;
        int m_multiplicity;
        hkInplaceArray<int,8> m_dependencies;
    };

public:
    void waitForCompletion();

    hkInplaceArray<class hkThread*,8> m_threads;
    class hkCriticalSection* m_jobsLock;
    class hkSemaphore* m_newJobEvent;
    class hkSemaphore* m_endJobEvent;
    class hkSemaphore* m_endThreadEvent;
    hkArray<IJob*> m_jobs;
    hkArray<IJob*> m_jobsToDelete;
    hkArray<int> m_pendingJobIds;
    int m_numPendings;
};

// src: PC_PDB_2019 0x1419ee4f0
void hkgpJobQueue::waitForCompletion()
{
    if (m_threads.getSize() > 1)
    {
        for (;;)
        {
            m_jobsLock->enter();
            const bool busy = m_numPendings != 0 || m_jobs.getSize() != 0;
            m_jobsLock->leave();
            if (!busy)
            {
                break;
            }
            hkSemaphore_acquire(m_endJobEvent);
        }
    }
    while (m_jobsToDelete.getSize())
    {
        delete m_jobsToDelete.back();
        m_jobsToDelete.popBack();
    }
}
}   // namespace f4m_1419ee4f0

// @f4 0x1419ee6f0
// hkgpJobQueue::threadMain   hkgpjobqueue.cpp:114
namespace f4m_1419ee700 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
}
class hkSemaphore {
public:
  void release(int);
};
extern void hkSemaphore_acquire(hkSemaphore *);
class hkThread;
class hkgpJobQueue {
  struct IJob {
    virtual ~IJob();
    virtual void run() = 0;
    int m_id, m_multiplicity;
    hkInplaceArray<int, 8> m_dependencies;
    bool ready(const hkArray<int> &pending) const {
      for (int i = 0; i < m_dependencies.getSize(); ++i)
        if (pending.indexOf(m_dependencies[i]) != -1)
          return false;
      return true;
    }
  };
  hkInplaceArray<hkThread *, 8> m_threads;
  hkCriticalSection *m_jobsLock;
  hkSemaphore *m_newJobEvent, *m_endJobEvent, *m_endThreadEvent;
  hkArray<IJob *> m_jobs, m_jobsToDelete;
  hkArray<int> m_pendingJobIds;
  int m_numPendings;
  void threadMain();
};
// src: PC_PDB_2019 0x1419ee700
void hkgpJobQueue::threadMain() {
  bool quit;
  do {
    hkSemaphore_acquire(m_newJobEvent);
    IJob *job = 0;
    int remaining = 0;
    EnterCriticalSection(m_jobsLock);
    if (m_jobs.getSize()) {
      for (int i = m_jobs.getSize() - 1; i >= 0; --i) {
        IJob *candidate = m_jobs[i];
        if (candidate != reinterpret_cast<IJob *>(1) &&
            !candidate->ready(m_pendingJobIds))
          continue;
        job = candidate;
        if (job == reinterpret_cast<IJob *>(1) ||
            !(remaining = --job->m_multiplicity))
          m_jobs.removeAt(i);
        if (job)
          ++m_numPendings;
        break;
      }
      if (m_jobs.getSize())
        m_newJobEvent->release(1);
    }
    LeaveCriticalSection(m_jobsLock);
    if (!job)
      continue;
    quit = job == reinterpret_cast<IJob *>(1);
    if (!quit)
      job->run();
    EnterCriticalSection(m_jobsLock);
    --m_numPendings;
    if (!quit) {
      if (!remaining)
        m_jobsToDelete.pushBack(job);
      if (job->m_id != -1)
        m_pendingJobIds.removeAt(m_pendingJobIds.indexOf(job->m_id));
    }
    if (m_jobs.getSize())
      m_newJobEvent->release(1);
    LeaveCriticalSection(m_jobsLock);
    m_endJobEvent->release(1);
    if (quit)
      break;
  } while (true);
  m_endJobEvent->release(1);
  m_endThreadEvent->release(1);
}
}   // namespace f4m_1419ee700

// @f4 0x1419ee970
// hkgpJobQueue::threadStart   hkgpjobqueue.cpp:178
namespace f4m_1419ee980 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void*, const char*, int);
    virtual void* vf4(void*, int);
};

void* hkMemoryRouter_ctor(void*);
void* hkMemoryAllocator_dtor(void*);
void* hkBaseSystem_initThread(void*, void*);
void* hkBaseSystem_quitThread(void*);
void* hkgpJobQueue_threadMain(void*);
Object* hkMemorySystem_getInstance();

int hkgpJobQueue_threadStart(void* apArg1)
{
    unsigned char tmp[128];
    int tmp2;
    hkMemoryRouter_ctor(tmp);
    Object* result2 = (Object*)hkMemorySystem_getInstance();
    result2->vf3(tmp, "hkgpJobsQueue", 3);
    hkBaseSystem_initThread(&tmp2, tmp);
    hkgpJobQueue_threadMain(apArg1);
    hkBaseSystem_quitThread(&tmp2);
    Object* result7 = (Object*)hkMemorySystem_getInstance();
    result7->vf4(tmp, 3);
    hkMemoryAllocator_dtor(tmp);
    return 0;
}
}   // namespace f4m_1419ee980

// @f4 0x1419eed10
// hkThread::`scalar deleting destructor'
namespace f4m_1419eed20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkThread_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1419eed20(void* self, uint32_t flags) {
    hkThread_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_1419eed20
