#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <stddef.h>
#include <float.h>
#include <new>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141ba5820
// NiObjectGarbage::Add   niobjectgarbage.cpp:56
namespace f4m_141ba5830 {
extern "C" {
extern uint8_t NiObjectGarbage_bClearing;
extern uint32_t NiObjectGarbage_CritSec;
extern uint32_t DAT_145c08fbc;
extern uint8_t NiObjectGarbage_ObjectGarbageA;
extern uint32_t (*imp_GetCurrentThreadId)();
extern void (*imp_Sleep)(uint32_t);
}

void* BSTObjectArena_Reserve(void* allocator);

struct RefObject_141ba5830 {
    uint64_t unk00;           
    uint32_t refCount;        
};

struct SourceHolder_141ba5830 {
    RefObject_141ba5830* object;  
};

struct Slot_141ba5830 {
    RefObject_141ba5830* object;  
};

bool NiObjectGarbage_Add(SourceHolder_141ba5830* holder)
{
    bool added = false;
    uint32_t threadId = imp_GetCurrentThreadId();

    if (NiObjectGarbage_CritSec == threadId) {
        _InterlockedIncrement((long*)&DAT_145c08fbc);
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&DAT_145c08fbc, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                imp_Sleep(0);
            } else {
                imp_Sleep(1);
            }
        }
        NiObjectGarbage_CritSec = threadId;
        _mm_mfence();
    }

    if (NiObjectGarbage_bClearing == 0) {
        RefObject_141ba5830* checked = holder->object;
        if (checked != 0 && checked->refCount <= 2) {
            added = true;
            Slot_141ba5830* slot = (Slot_141ba5830*)BSTObjectArena_Reserve(&NiObjectGarbage_ObjectGarbageA);
            if (slot != 0) {
                slot->object = holder->object;
                RefObject_141ba5830* tracked = holder->object;
                if (tracked != 0)
                    _InterlockedIncrement((long*)&tracked->refCount);
                slot->object = tracked;
            }
        }
    }

    uint32_t previous = DAT_145c08fbc;
    uint32_t remaining = previous - 1;
    if (remaining == 0) {
        NiObjectGarbage_CritSec = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145c08fbc, 0, (long)previous);
    } else {
        _InterlockedDecrement((long*)&DAT_145c08fbc);
    }

    return added;
}
}   // namespace f4m_141ba5830

// @f4 0x141ba5940
// NiObjectGarbage::Update   niobjectgarbage.cpp:77
namespace f4m_141ba5950 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// NiRefObject  // src: F4SE
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount; // 08
};

// BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Page  // src: PDB 1.10.155
struct BSTObjectArenaPage
{
    NiRefObject* pEntries[256];  // 000
    BSTObjectArenaPage* pNext;   // 800
};

// NiObjectGarbage state  // src: PDB 1.10.155
extern bool NiObjectGarbage_bClearing;                 // bClearing
extern __int64 udTimer_f;              // udTimer.iStartTime
extern __int64 DAT_145c08fc8;              // udTimer.iTargetTime
extern unsigned int DAT_145c08fd0;         // udTimer initialization guard
extern unsigned int NiObjectGarbage_CritSec;         // CritSec owning thread id
extern volatile long DAT_145c08fbc;        // CritSec lock count
extern BSTObjectArenaPage* NiObjectGarbage_ObjectGarbageA;  // ObjectGarbageA.pHead
extern BSTObjectArenaPage** DAT_143848b48; // ObjectGarbageA.ppTail
extern BSTObjectArenaPage* DAT_143848b50;  // ObjectGarbageA.pCurr
extern NiRefObject** DAT_143848b60;        // ObjectGarbageA.pCurrAddPos
extern NiRefObject** DAT_143848b68;        // ObjectGarbageA.pCurrHeadPos
extern unsigned int DAT_143848b70;         // ObjectGarbageA.Size
extern float NiObjectGarbage_fMaxTime;                // fMaxTime
extern float BSPrecisionTimer_fFrequencyMS;                // BSPrecisionTimer::fFrequencyMS
extern const float DAT_142c5442c;          // 0.1f
extern const float DAT_142c66a40;          // 0.02f

__int64 BSPrecisionTimer_GetTimer(void);                   // BSPrecisionTimer::GetTimer
void BSTObjectArenaHeapAlloc_Deallocate(void* pAlloc, void* pPage); // BSTObjectArenaHeapAlloc::Deallocate

// Drops one reference to an object queued for deletion.  src: reasoned
inline void ReleaseGarbageObject(NiRefObject* pObject)
{
    long uiRefCount = _InterlockedDecrement(&pObject->m_uiRefCount);
    if (uiRefCount == 0)
        pObject->DeleteThis();
}

// NiObjectGarbage  // src: PDB 1.10.155
class NiObjectGarbage
{
public:
    static void Update();
};

// src: PC_PDB_2019 0x141ba5950
void NiObjectGarbage::Update()
{
    unsigned long currentThread = GetCurrentThreadId();
    if (NiObjectGarbage_CritSec == currentThread)
    {
        _InterlockedIncrement(&DAT_145c08fbc);
    }
    else
    {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange(&DAT_145c08fbc, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        NiObjectGarbage_CritSec = currentThread;
        _mm_mfence();
    }

    // udTimer is a function-local static; its one-time initialization zeroes it.
    int timerGuard = DAT_145c08fd0;
    if ((timerGuard & 1) == 0)
    {
        DAT_145c08fd0 = timerGuard | 1;
        udTimer_f = 0;
        DAT_145c08fc8 = 0;
    }

    float maxTime = NiObjectGarbage_fMaxTime;
    if (DAT_143848b70 > 0x4E20)
    {
        maxTime += DAT_142c5442c;
    }
    else if (DAT_143848b70 > 0xC8)
    {
        maxTime += DAT_142c66a40;
    }

    udTimer_f = BSPrecisionTimer_GetTimer();
    NiObjectGarbage_bClearing = true;
    for (DAT_145c08fc8 = (__int64)(BSPrecisionTimer_fFrequencyMS * maxTime); DAT_143848b70 != 0; --DAT_143848b70)
    {
        if (BSPrecisionTimer_GetTimer() - udTimer_f > DAT_145c08fc8)
            break;

        NiRefObject** pCurrHeadPos = DAT_143848b68;
        NiRefObject* pObject = *pCurrHeadPos;
        if (pObject != nullptr)
        {
            ReleaseGarbageObject(pObject);
            pCurrHeadPos = DAT_143848b68;
        }
        DAT_143848b68 = ++pCurrHeadPos;

        BSTObjectArenaPage* pPage = NiObjectGarbage_ObjectGarbageA;
        if (pCurrHeadPos >= (NiRefObject**)&pPage->pNext)
        {
            BSTObjectArenaPage* pNextPage = pPage->pNext;
            if (pPage == DAT_143848b50)
            {
                DAT_143848b60 = nullptr;
                DAT_143848b68 = nullptr;
                DAT_143848b48 = &NiObjectGarbage_ObjectGarbageA;
                DAT_143848b50 = nullptr;
            }
            else
            {
                DAT_143848b68 = (NiRefObject**)pNextPage;
            }
            BSTObjectArenaHeapAlloc_Deallocate(&NiObjectGarbage_ObjectGarbageA, pPage);
            NiObjectGarbage_ObjectGarbageA = pNextPage;
        }
    }
    NiObjectGarbage_bClearing = false;

    long lockCount = DAT_145c08fbc;
    if (lockCount - 1 == 0)
    {
        NiObjectGarbage_CritSec = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145c08fbc, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement(&DAT_145c08fbc);
    }
}
}   // namespace f4m_141ba5950

// @f4 0x141ba5b40
// NiObjectGarbage::ClearAll   niobjectgarbage.cpp:112
namespace f4m_141ba5b50 {
extern void BSTObjectArenaHeapAlloc_Deallocate(void *queue, void *block);
template <class Element, unsigned Capacity> struct PageQueue {
  struct Page {
    Element items[Capacity];
    Page *next;
  };
  Page *first;
  Page **appendLink;
  Page *last;
  Page *spare;
  Element *write;
  Element *read;
  unsigned count;

  void reset() {
    appendLink = &first;
    last = 0;
    write = 0;
    read = 0;
  }
  void releaseFirst(Page *page) {
    Page *next = page->next;
    if (page == last) {
      write = 0;
      read = 0;
      appendLink = &first;
      last = 0;
    } else
      read = next->items;
    BSTObjectArenaHeapAlloc_Deallocate(this, page);
    first = next;
  }
};

inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = lock.lockCount;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  long references;
  unsigned DecRefCount() {
    unsigned n = _InterlockedDecrement(&references);
    if (!n)
      DeleteThis();
    return n;
  }
};
struct DeferredReference {
  NiObject *object;
  ~DeferredReference() {
    NiObject *held = object;
    if (held)
      held->DecRefCount();
  }
};
extern PageQueue<DeferredReference, 256> NiObjectGarbage_ObjectGarbageA;
extern bool NiObjectGarbage_bClearing;
extern BSSpinLock NiObjectGarbage_CritSec;

inline bool tryLock(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  bool acquired;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
    acquired = true;
  } else {
    acquired = _InterlockedCompareExchange(count, 1, 0) == 0;
    if (acquired) {
      lock.owningThread = thread;
      _mm_mfence();
    }
  }
  return acquired;
}

void NiObjectGarbage_ClearAll(bool tryOnly) {
  if (tryOnly) {
    if (!tryLock(NiObjectGarbage_CritSec))
      return;
  } else {
    BSSpinLock &lock = NiObjectGarbage_CritSec;
    unsigned thread = GetCurrentThreadId();
    long *count = (long*)&lock.lockCount;
    if (lock.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      unsigned spins = 0;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        if (spins < 10000) {
          ++spins;
          Sleep(0);
        } else
          Sleep(1);
      }
      lock.owningThread = thread;
      _mm_mfence();
    }
  }
  NiObjectGarbage_bClearing = true;
  PageQueue<DeferredReference, 256> &queue = NiObjectGarbage_ObjectGarbageA;

  while (queue.count) {
    queue.read->~DeferredReference();
    ++queue.read;
    if (queue.read >= queue.first->items + 256)
      queue.releaseFirst(queue.first);
    --queue.count;
  }
  while (queue.first)
    queue.releaseFirst(queue.first);
  queue.reset();
  while (queue.spare) {
    PageQueue<DeferredReference, 256>::Page *next = queue.spare->next;
    BSTObjectArenaHeapAlloc_Deallocate(&queue, queue.spare);
    queue.spare = next;
  }

  NiObjectGarbage_bClearing = false;
  unlock(NiObjectGarbage_CritSec);
}
}   // namespace f4m_141ba5b50

// @f4 0x141ba5dc0
// NiObjectGarbage::IsEmpty   niobjectgarbage.cpp:133
namespace f4m_141ba5dd0 {
extern uint32_t DAT_143848b70;

bool NiObjectGarbage_IsEmpty()
{
    return DAT_143848b70 == 0;
}
}   // namespace f4m_141ba5dd0

// @f4 0x141ba5de0
// NiObjectGarbage::GetCount   niobjectgarbage.cpp:141
namespace f4m_141ba5df0 {
// mov eax, dword ptr [rip -> DAT_143848b70]. // src: reasoned name

extern "C" { extern int DAT_143848b70; }

int NiObjectGarbage_GetCount(void)
{
    return DAT_143848b70;
}
}   // namespace f4m_141ba5df0

// @f4 0x142aeed10
// `dynamic initializer for 'NiObjectGarbage::CritSec''   niobjectgarbage.cpp:34
namespace f4m_142aeed20 {
extern uint32_t DAT_145c08fbc;

void init_CritSec()
{
    DAT_145c08fbc = 0;
}
}   // namespace f4m_142aeed20

// @f4 0x142aeed20
// `dynamic initializer for 'NiObjectGarbage::ObjectGarbageA''   niobjectgarbage.cpp:32
namespace f4m_142aeed30 {
void destroy_ObjectGarbageA();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ObjectGarbageA()
{
    atexit_f(destroy_ObjectGarbageA);
}
}   // namespace f4m_142aeed30

// @f4 0x142bfe030
// `dynamic atexit destructor for 'NiObjectGarbage::ObjectGarbageA''
namespace f4m_142bfe040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NiObjectGarbage_ObjectGarbageA;
void BSTObjectArena_dtor(void *object);

void destroy_ObjectGarbageA() { BSTObjectArena_dtor(&NiObjectGarbage_ObjectGarbageA); }
}   // namespace f4m_142bfe040
