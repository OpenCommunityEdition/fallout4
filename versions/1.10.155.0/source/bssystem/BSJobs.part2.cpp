#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "Setting.h"
#include <windows.h>
#include <intrin.h>
#include <io.h>

// @f4 0x141b503c0
// BSJobs::JobList::AddJob   bsjobs.cpp:1970
namespace f4m_141b503d0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141b503d0
{
    explicit ScopedMemoryContext_141b503d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141b503d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Triple_141b503d0
{
    void* a;
    void* b;
    void* c;
};
struct TripleArray_141b503d0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10
};
struct Holder_141b503d0
{
    TripleArray_141b503d0* array;
    void BSJobs_JobList_AddJob(void* a, void* b, void* c);
};
void Holder_141b503d0::BSJobs_JobList_AddJob(void* a, void* b, void* c)
{
//@@BODY
    TripleArray_141b503d0* self = array;
    ScopedMemoryContext_141b503d0 scope(0x56);
    uint32_t cap = self->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, cap, sizeof(Triple_141b503d0));
    Triple_141b503d0* item = (Triple_141b503d0*)self->data + index;
    item->a = a;
    item->b = b;
    item->c = c;
}
}   // namespace f4m_141b503d0

// @f4 0x141b50820
// BSJobs::GetCPUInfo   bsjobs.cpp:195
namespace f4m_141b50830 {
extern "C" {
__declspec(dllimport) void *__stdcall GetModuleHandleA(const char *) throw();
__declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *) throw();
__declspec(dllimport) unsigned long __stdcall GetLastError() throw();
}

struct CACHE_DESCRIPTOR {
  unsigned char Level;
  unsigned char Associativity;
  unsigned short LineSize;
  unsigned long Size;
  int Type;
};
struct SYSTEM_LOGICAL_PROCESSOR_INFORMATION {
  unsigned __int64 ProcessorMask;
  int Relationship;
  union {
    CACHE_DESCRIPTOR Cache;
    unsigned __int64 Reserved[2];
  };
};
typedef int(__stdcall *GLPI)(SYSTEM_LOGICAL_PROCESSOR_INFORMATION *,
                             unsigned long *);

class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment,
                 bool abAlignmentRequired) throw();
  void Deallocate(void *apMem, bool abAlignmentRequired) throw();
  friend MemoryManager &GetMemoryManager() throw();

protected:
  static void UpdateInitState(char *apInstanceBuffer,
                              unsigned int *apuiInitFence) throw();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() throw() {
  if (DAT_1438cce00 != 2)
    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *(MemoryManager *)DAT_1438cc980;
}
__forceinline void *bsmalloc(unsigned __int64 size) throw() {
  return GetMemoryManager().Allocate(size, 0, false);
}
__forceinline void bsfree(void *p) throw() {
  GetMemoryManager().Deallocate(p, false);
}

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  ~MemoryContext() { etMemContextS = previous; }
};

namespace BSJobs {
struct cacheInfo_t {
  int count;
  unsigned int associativity;
  unsigned int lineSize;
  unsigned int size;
};
struct cpuInfo_t {
  int numPhysicalPackages;
  int numProcessorCores;
  int numLogicalProcessors;
  int numNUMANodes;
  cacheInfo_t cache[3];
};
unsigned int CountSetBits(unsigned __int64 bitMask) throw();

// src: PC_PDB_2019 0x141b50830
bool GetCPUInfo(cpuInfo_t &cpuInfo) {
  MemoryContext context(0x56);
  memset((unsigned __int64 *)&cpuInfo, 0, sizeof(cpuInfo));
  SYSTEM_LOGICAL_PROCESSOR_INFORMATION *buffer = 0;
  unsigned long returnLength = 0;
  unsigned int byteOffset = 0;
  GLPI glpi = (GLPI)GetProcAddress(GetModuleHandleA("kernel32"),
                                   "GetLogicalProcessorInformation");
  if (!glpi)
    return false;
  bool done = false;
  while (!done) {
    if (glpi(buffer, &returnLength)) {
      done = true;
    } else {
      if (GetLastError() != 0x7a)
        return false;
      if (buffer)
        bsfree(buffer);
      buffer = (SYSTEM_LOGICAL_PROCESSOR_INFORMATION *)bsmalloc(returnLength);
    }
  }
  SYSTEM_LOGICAL_PROCESSOR_INFORMATION *ptr = buffer;
  unsigned __int64 length = returnLength;
  while (byteOffset + sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION) <= length) {
    switch (ptr->Relationship) {
    case 0:
      cpuInfo.numProcessorCores++;
      cpuInfo.numLogicalProcessors += CountSetBits(ptr->ProcessorMask);
      break;
    case 1:
      cpuInfo.numNUMANodes++;
      break;
    case 2: {
      CACHE_DESCRIPTOR *Cache = &ptr->Cache;
      if (Cache->Level >= 1 && Cache->Level <= 3) {
        int idx = Cache->Level - 1;
        if (cpuInfo.cache[idx].count > 0) {
          cpuInfo.cache[idx].count++;
        } else {
          cpuInfo.cache[idx].associativity = Cache->Associativity;
          cpuInfo.cache[idx].lineSize = Cache->LineSize;
          cpuInfo.cache[idx].size = Cache->Size;
        }
      }
    } break;
    case 3:
      cpuInfo.numPhysicalPackages++;
      break;
    }
    byteOffset += sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION);
    ptr++;
  }
  bsfree(buffer);
  return true;
}
} // namespace BSJobs
}   // namespace f4m_141b50830

// @f4 0x141b50a80
// BSJobs::JobListLocal::AddJob   bsjobs.cpp:959
namespace f4m_141b50a90 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141b50a90
{
    explicit ScopedMemoryContext_141b50a90(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141b50a90() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Triple_141b50a90
{
    void* a;
    void* b;
    void* c;
};
struct TripleArray_141b50a90 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10
    void BSJobs_JobListLocal_AddJob(void* a, void* b, void* c);
};
void TripleArray_141b50a90::BSJobs_JobListLocal_AddJob(void* a, void* b, void* c)
{
    ScopedMemoryContext_141b50a90 scope(0x56);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Triple_141b50a90));
    Triple_141b50a90* item = (Triple_141b50a90*)data + index;
    item->a = a;
    item->b = b;
    item->c = c;
}
}   // namespace f4m_141b50a90

// @f4 0x141b50b30
// BSJobs::JobListLocal::InsertSyncPoint   bsjobs.cpp:980
namespace f4m_141b50b40 {
// Adds a sync point to a job list: a signal job closing the current group, or a wait job after a signal.

// Files the thread's allocations under one memory context for the life of the object.
class ScopedMemoryContext_
{
public:
    explicit ScopedMemoryContext_(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext_() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

template <class T>
class BSTAtomicValue
{
public:
    BSTAtomicValue() : value(0) {}
    BSTAtomicValue& operator=(T aValue) { value = aValue; return *this; }

    T value;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;

    template <class U>
    uint32_t Add(U aItem);

    uint32_t AddDefault_()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(data)[uiIndex]) T();
        return uiIndex;
    }
    uint32_t AddUninitialized_()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, capacity, sizeof(T));
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

class BSEventFlag;
extern char BSJobs_JobListLocal_Nop;
extern char BSJobs_JobListLocal_JOB_SIGNAL;
extern char BSJobs_JobListLocal_JOB_SYNCHRONIZE;

namespace BSJobs
{
    enum SyncType
    {
        SYNC_NONE = 0,
        SYNC_SIGNAL = 1,
        SYNC_WAIT = 2
    };

    class JobListLocal
    {
    public:
        struct JobInstance
        {
            void* pJob;
            void* pData;
            const char* pName;
        };

        enum
        {
            FLAG_SIGNALLED = 0x4,
            FLAG_TERMINATED = 0x8,
            FLAG_STATIC_SIGNALS = 0x10
        };

        void InsertSyncPoint(SyncType aeSyncType);

        BSTArray<JobInstance> JobA;
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountA;
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountAStatic;
        BSTArray<BSTAtomicValue<unsigned int> > StalledJobCountA;
        BSFixedString Name;
        BSEventFlag* ThreadSignOffEvent;
        BSTAtomicValue<__int64> lDoneGuards[4];
        BSTAtomicValue<__int64> CurrentJob;
        BSTAtomicValue<__int64> lNumThreadsSignedUp;
        BSTAtomicValue<__int64> lVersion;
        BSTAtomicValue<__int64>* lpWaitForGuard;
        BSEventFlag* pEventFlag;
        unsigned int NumSyncs;
        unsigned int LastSignalJob;
        unsigned int CurrentDoneGuard;
        unsigned int UsedThreads;
        unsigned int Flags;
        unsigned char OverallPriority;
    };
}

// src: PC_PDB_2019 0x141b50b40
void BSJobs::JobListLocal::InsertSyncPoint(BSJobs::SyncType aeSyncType)
{
    ScopedMemoryContext_ context(0x56);
    switch (aeSyncType)
    {
    case SYNC_SIGNAL:
        if (JobA.GetSize())
        {
            SignalJobCountA.Add(JobA.GetSize() - LastSignalJob);
            LastSignalJob = JobA.GetSize();
            JobInstance& rJob = JobA[JobA.AddUninitialized_()];
            rJob.pJob = &BSJobs_JobListLocal_Nop;
            rJob.pData = &BSJobs_JobListLocal_JOB_SIGNAL;
            rJob.pName = "Signal";
            Flags |= FLAG_SIGNALLED;
        }
        break;
    case SYNC_WAIT:
        if (static_cast<unsigned char>(Flags >> 2) & 1)
        {
            JobInstance& rJob = JobA[JobA.AddUninitialized_()];
            rJob.pJob = &BSJobs_JobListLocal_Nop;
            rJob.pData = &BSJobs_JobListLocal_JOB_SYNCHRONIZE;
            rJob.pName = "Sync";
            Flags &= ~FLAG_SIGNALLED;
            StalledJobCountA.Add(0);
            ++NumSyncs;
        }
        break;
    }
}
}   // namespace f4m_141b50b40

// @f4 0x141b51020
// BSJobs::JobListLocal::AddTerminator   bsjobs.cpp:1029
namespace f4m_141b51030 {
// Closes a job list: records where the last signal group ends and appends the terminating job.

// Files the thread's allocations under one memory context for the life of the object.
class ScopedMemoryContext_
{
public:
    explicit ScopedMemoryContext_(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext_() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

template <class T>
class BSTAtomicValue
{
public:
    BSTAtomicValue() : value(0) {}
    BSTAtomicValue& operator=(T aValue) { value = aValue; return *this; }

    T value;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;

    uint32_t AddDefault_()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(data)[uiIndex]) T();
        return uiIndex;
    }
    uint32_t AddUninitialized_()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, capacity, sizeof(T));
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

class BSEventFlag;
extern char BSJobs_JobListLocal_Nop;
extern char BSJobs_JobListLocal_JOB_LIST_DONE;

namespace BSJobs
{
    class JobListLocal
    {
    public:
        struct JobInstance
        {
            void* pJob;
            void* pData;
            void* pUnk10;
        };

        enum
        {
            FLAG_TERMINATED = 0x8,
            FLAG_STATIC_SIGNALS = 0x10
        };

        void AddTerminator();

        BSTArray<JobInstance> JobA;
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountA;
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountAStatic;
        BSTArray<BSTAtomicValue<unsigned int> > StalledJobCountA;
        BSFixedString Name;
        BSEventFlag* ThreadSignOffEvent;
        BSTAtomicValue<__int64> lDoneGuards[4];
        BSTAtomicValue<__int64> CurrentJob;
        BSTAtomicValue<__int64> lNumThreadsSignedUp;
        BSTAtomicValue<__int64> lVersion;
        BSTAtomicValue<__int64>* lpWaitForGuard;
        BSEventFlag* pEventFlag;
        unsigned int NumSyncs;
        unsigned int LastSignalJob;
        unsigned int CurrentDoneGuard;
        unsigned int UsedThreads;
        unsigned int Flags;
        unsigned char OverallPriority;
    };
}

// src: PC_PDB_2019 0x141b51030
void BSJobs::JobListLocal::AddTerminator()
{
    ScopedMemoryContext_ context(0x56);
    if (static_cast<unsigned char>(Flags >> 3) & 1)
        return;

    uint32_t uiNumJobs = JobA.GetSize();
    uint32_t uiSignal = SignalJobCountA.AddDefault_();
    SignalJobCountA[uiSignal] = uiNumJobs - LastSignalJob;
    if (static_cast<unsigned char>(Flags >> 4) & 1)
        SignalJobCountA.CopyTo(SignalJobCountAStatic);

    JobInstance& rJob = JobA[JobA.AddUninitialized_()];
    rJob.pJob = &BSJobs_JobListLocal_Nop;
    rJob.pData = &BSJobs_JobListLocal_JOB_LIST_DONE;
    Flags |= FLAG_TERMINATED;
}
}   // namespace f4m_141b51030

// @f4 0x141b51710
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_dd306f0972dcb7e39eaa19829fe06c53> >   bstarray.h:614
namespace f4m_141b51720 {
namespace BSJobs {
class JobList;
}

// Result of a conditional-remove predicate: remove the element and stop, or keep it and go on.
enum ConditionalRemoveResult
{
    kRemoveAndStop = 0,
    kKeepAndContinue = 1
};

// Removes one specific job list from an array of job lists.
struct RemoveJobListFunctor
{
    BSJobs::JobList* pJobList;

    bool operator()(BSJobs::JobList* apJobList) const
    {
        return apJobList == pJobList;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    iterator begin()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear()
    {
        if (this->data)
        {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    void BSTArray_ConditionalRemove(const RemoveJobListFunctor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x141b51720
template <class T, class Allocator>
void BSTArray<T, Allocator>::BSTArray_ConditionalRemove(const RemoveJobListFunctor& aFunctor, bool abRemoveFast)
{
    iterator it = begin();
    ConditionalRemoveResult result = kKeepAndContinue;
    while (it != end() && result == kKeepAndContinue)
    {
        bool bRemove = aFunctor(*it);
        result = bRemove ? kRemoveAndStop : kKeepAndContinue;
        if (bRemove)
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}

template void BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator>::BSTArray_ConditionalRemove(const RemoveJobListFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_141b51720

// @f4 0x141b53ef0
// BSJobs::JobThread::ThreadProc   bsjobs.cpp:1741
namespace f4m_141b53f00 {
extern void (*BSJobs_pThreadEntryCallback)(); // the per-thread start callback, if any

class BSEventFlag
{
public:
	BSEventFlag() { hEvent = CreateEventA(NULL, FALSE, FALSE, NULL); }
	~BSEventFlag() { CloseHandle(hEvent); }

	HANDLE hEvent;
};

class BSSemaphore
{
public:
	void Wait() { WaitForSingleObject(hSemaphore, INFINITE); }

	HANDLE hSemaphore;
};

namespace BSSystemFileStreamer
{
	BSEventFlag* SetThreadEventFlag(BSEventFlag* apFlag);
	void WaitInactive(unsigned int auiTimeout);
}

class BSThread
{
public:
	virtual ~BSThread();
	virtual unsigned int ThreadProc() = 0;

	char pad08[0x50 - 0x8];
};

namespace BSJobs
{
	class JobThread : public BSThread
	{
	private:
		virtual unsigned int ThreadProc();
		void RunJob();

		char pad050[0xa50 - 0x50];
		BSSemaphore* pSemaphore;
		char pada58[0xa74 - 0xa58];
		volatile bool bShutDown;
	};

	// src: PC_PDB_2019 0x141b53f00 (BSSystem/BSJobs.cpp)
	unsigned int JobThread::ThreadProc()
	{
		if (BSJobs_pThreadEntryCallback)
			BSJobs_pThreadEntryCallback();
		BSEventFlag ioEventFlag;
		BSSystemFileStreamer::SetThreadEventFlag(&ioEventFlag);
		while (!bShutDown)
		{
			pSemaphore->Wait();
			if (!bShutDown)
				RunJob();
		}
		BSSystemFileStreamer::WaitInactive(0xffffffff);
		return 0;
	}
}
}   // namespace f4m_141b53f00

// @f4 0x141b54100
// BSJobs::JobListLocal::TryWait   bsjobs.cpp:680
namespace f4m_141b54110 {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElem) : m_pElem(apElem) {}
        ~iterator() {}
        T* operator->() const { return m_pElem; }

    private:
        T* m_pElem;
    };

    bool empty() const { return size == 0; }
    iterator back() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + (size - 1)); }
};

template <class T>
class BSTAtomicValue
{
public:
    T value;
};

class BSEventFlag
{
public:
    void* hEvent;
};

namespace BSJobs {

class JobListLocal
{
public:
    struct JobInstance;

    bool TryWait();
    void Wait();
    void Reset();
    bool IsDone() const { return (Flags >> 1) & 1; }

    BSTArray<JobInstance, BSTArrayHeapAllocator> JobA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountAStatic;
    BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator> StalledJobCountA;
    BSFixedString Name;
    BSEventFlag ThreadSignOffEvent;
    BSTAtomicValue<__int64> lDoneGuards[4];
    BSTAtomicValue<__int64> CurrentJob;
    BSTAtomicValue<__int64> lNumThreadsSignedUp;
    BSTAtomicValue<__int64> lVersion;
    BSTAtomicValue<__int64>* lpWaitForGuard;
    BSEventFlag* pEventFlag;
    unsigned int NumSyncs;
    unsigned int LastSignalJob;
    unsigned int CurrentDoneGuard;
    unsigned int UsedThreads;
    unsigned int Flags;
    unsigned char OverallPriority;
};

inline void JobListLocal::Wait()
{
    if (!JobA.empty())
    {
        if (IsDone())
            return;
        if (SignalJobCountA.empty())
            return;
        while (SignalJobCountA.back()->value > 0)
            SwitchToThread();
        _InterlockedIncrement64(&lVersion.value);
        while (lNumThreadsSignedUp.value > 0)
            WaitForSingleObjectEx(ThreadSignOffEvent.hEvent, 0xffffffff, 0);
        Reset();
    }
    Flags |= 2;
}

// src: PC_PDB_2019 0x141b54110
bool JobListLocal::TryWait()
{
    if (!JobA.empty() && SignalJobCountA.back()->value > 0)
        return false;
    Wait();
    return true;
}

}
}   // namespace f4m_141b54110

// @f4 0x142aee230
// `dynamic initializer for 'BSJobs::JobThread::ThreadA''   bsjobs.cpp:1763
namespace f4m_142aee240 {
class BSThread
{
public:
    BSThread();
    virtual ~BSThread();

    uint8_t data[0x48];
};

struct _FUN_141b52830
{
    _FUN_141b52830();

    uint8_t data[0x20];
};

namespace BSJobs
{
    class JobThread : public BSThread
    {
    public:
        struct Link
        {
            uint32_t uiNext;
            uint32_t uiValue;
        };

        JobThread() :
            uiA50(0),
            uiA58(0),
            uiA60(0),
            uiA68(0),
            uiA6C(0xFFFFFFFF),
            uiA70(0),
            bA74(false)
        {
            for (uint32_t i = 0; i < 63; ++i)
            {
                Links[i].uiNext = i + 1;  // Q14: store order picks the loop pointer anchor
                Links[i].uiValue = 0xFFFFFFFF;
            }
            *reinterpret_cast<uint64_t*>(&Links[63]) = 0xFFFFFFFFFFFFFFFFull;
        }
        virtual ~JobThread();

        _FUN_141b52830 Entries[64];
        Link Links[64];
        uint64_t uiA50;
        uint64_t uiA58;
        uint64_t uiA60;
        uint32_t uiA68;
        uint32_t uiA6C;
        uint32_t uiA70;
        volatile bool bA74;  // Q14: volatile places the byte store

        static JobThread ThreadA[32];
    };
}

// src: PC_PDB_2019 0x142aee240
BSJobs::JobThread BSJobs::JobThread::ThreadA[32];
}   // namespace f4m_142aee240
