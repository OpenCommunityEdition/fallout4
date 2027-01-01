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

// @f4 0x1419eeb30
// hkArray<hkgpJobQueue::IJob *,hkContainerHeapAllocator>::~hkArray<hkgpJobQueue::IJob *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419eeb40 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeb40)

struct hkMemoryAllocator_1419eeb40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419eeb40 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eeb40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eeb40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eeb40<Elem_1419eeb40>;
}   // namespace f4m_1419eeb40

// @f4 0x1419eeb90
// hkArray<hkThread *,hkContainerHeapAllocator>::~hkArray<hkThread *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419eeba0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeba0)

struct hkMemoryAllocator_1419eeba0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419eeba0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eeba0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eeba0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eeba0<Elem_1419eeba0>;
}   // namespace f4m_1419eeba0

// @f4 0x1419eec10
// hkInplaceArray<hkThread *,8,hkContainerHeapAllocator>::~hkInplaceArray<hkThread *,8,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1419eec20 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eec20)

struct hkMemoryAllocator_1419eec20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419eec20 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eec20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eec20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eec20<Elem_1419eec20>;
}   // namespace f4m_1419eec20

// @f4 0x1419eec80
// hkThread::operator new   hkthread.h:16
namespace f4m_1419eec90 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkThread_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1419eec90

// @f4 0x1419eecb0
// hkThread::operator delete   hkthread.h:16
namespace f4m_1419eecc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkThread_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419eecc0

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

// @f4 0x1419eed60
// hkArrayBase<hkgpJobQueue::IJob *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419eed70 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419eed70

// @f4 0x1419eedc0
// hkArrayBase<hkThread *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419eedd0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419eedd0

// @f4 0x1419eee20
// hkArrayBase<hkgpJobQueue::IJob *>::_pushBack   hkarray.inl:274
namespace f4m_1419eee30 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpJobQueue { struct IJob; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419eee30
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpJobQueue::IJob*>::_pushBack(hkMemoryAllocator& alloc, hkgpJobQueue::IJob* const& t);
}   // namespace f4m_1419eee30

// @f4 0x1419eee70
// hkArrayBase<hkThread *>::_reserve   hkarray.inl:76
namespace f4m_1419eee80 {
struct HashSlot_1419e2670;
struct HashTable_1419e2670;

struct HashSlot_1419eee80
{
    uint32_t value;
};

struct HashTable_1419eee80
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1419e2670*,void*,HashTable_1419e2670*,int,int);

HashSlot_1419eee80* hkArrayBase_reserve(HashTable_1419eee80* table, HashSlot_1419eee80* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419e2670*)slot, key, (HashTable_1419e2670*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419eee80

// @f4 0x1419eeec0
// hkArrayBase<hkThread *>::_setSize   hkarray.inl:319
namespace f4m_1419eeed0 {
class hkMemoryAllocator { public: virtual void v0(); };
class hkThread;

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n, T const& fill);
};

// src: PC_PDB_2019 0x1419eeed0
template <>
void hkArrayBase<hkThread*>::_setSize(hkMemoryAllocator& alloc, int n, hkThread* const& fill)
{
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, 8);
    }
    int count = n - m_size;
    hkThread** p = m_data + m_size;
    for (int i = 0; i < count; i++)
        p[i] = fill;
    m_size = n;
}
}   // namespace f4m_1419eeed0

// @f4 0x1419eef80
// hkArray<hkgpJobQueue::IJob *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419eef90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eef90)

struct hkMemoryAllocator_1419eef90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419eef90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eef90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eef90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eef90<Elem_1419eef90>;
}   // namespace f4m_1419eef90

// @f4 0x1419eefe0
// hkArray<hkThread *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419eeff0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419eeff0)

struct hkMemoryAllocator_1419eeff0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419eeff0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419eeff0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419eeff0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419eeff0<Elem_1419eeff0>;
}   // namespace f4m_1419eeff0

// @f4 0x1419ef090
// hkArray<hkgpJobQueue::IJob *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1419ef0a0 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_1419ef0a0

// @f4 0x1419ef140
// hkArray<hkThread *,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_1419ef150 {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
class hkThread;

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void reserve(int n)
	{
		const int capacity = getCapacity();
		if (capacity < n) {
			const int cap2 = 2 * capacity;
			const int newSize = (n < cap2) ? cap2 : n;
			hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
		}
	}
	void setSize(int size, const T& fill);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419ef150
template <>
void hkArray<hkThread*, hkContainerHeapAllocator>::setSize(int size, hkThread* const& fill)
{
	reserve(size);
	const int numToAdd = size - m_size;
	hkThread** dst = m_data + m_size;
	for (int i = 0; i < numToAdd; ++i)
		dst[i] = fill;
	m_size = size;
}
}   // namespace f4m_1419ef150
