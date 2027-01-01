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

// @f4 0x141ba5df0
// BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>::BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:145
namespace f4m_141ba5e00 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	Object* p8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};



Object* BSTObjectArena_ctor(Object* apThis)
{
	apThis->p8 = apThis;
	apThis->u0 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_141ba5e00

// @f4 0x141ba5e10
// NiPointer<NiRefObject>::NiPointer<NiRefObject>   nismartpointer.h:113
namespace f4m_141ba5e20 {
class Obj_141ba5e20
{
public:
    virtual void v0();
    volatile long refCount;     // 0x08
};

struct Ptr_141ba5e20
{
    Ptr_141ba5e20* NiPointer_ctor(Ptr_141ba5e20* other);
    Obj_141ba5e20* ptr;
};

Ptr_141ba5e20* Ptr_141ba5e20::NiPointer_ctor(Ptr_141ba5e20* other)
{
    ptr = other->ptr;
    Obj_141ba5e20* p = other->ptr;
    if (p)
        _InterlockedIncrement(&p->refCount);
    ptr = p;
    return this;
}
}   // namespace f4m_141ba5e20

// @f4 0x141ba5e30
// BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>::Page::Page   bstobjectarena.h:55
namespace f4m_141ba5e40 {
struct UnknownObject {
    uint8_t unk00[0x800];
    uint64_t unk800;
};

void* BSTObjectArena_Page_ctor(UnknownObject* self, void* ptr_to_ptr, void* unused) {
    UnknownObject* sub_obj = (UnknownObject*)((uint8_t*)self + 0x800);
    *(uint64_t*)sub_obj = 0;
    void* val = *(void**)ptr_to_ptr;
    *(void**)val = self;
    *(void**)ptr_to_ptr = sub_obj;
    return self;
}
}   // namespace f4m_141ba5e40

// @f4 0x141ba5e50
// BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_141ba5e60 {
struct RefObj_141ba5e60 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_141ba5e60 {
    RefObj_141ba5e60* ptr;
    ~QueueElem_141ba5e60() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_141ba5e60 {
    QueueElem_141ba5e60 items[256];
    QueuePage_141ba5e60* next;
};

struct PagedQueue_141ba5e60 {
    QueuePage_141ba5e60* headPage;
    QueuePage_141ba5e60** tailNextPtr;
    QueuePage_141ba5e60* tailPage;
    QueuePage_141ba5e60* freePages;
    QueueElem_141ba5e60* writePtr;
    QueueElem_141ba5e60* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_141ba5e60* queue, QueuePage_141ba5e60* page);

inline void PagedQueue_141ba5e60::ReleaseHeadPage(bool freeMem) {
    QueuePage_141ba5e60* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_141ba5e60(PagedQueue_141ba5e60* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141ba5e60();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_141ba5e60* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_141ba5e60

// @f4 0x141ba5f80
// NiPointer<NiRefObject>::`scalar deleting destructor'
namespace f4m_141ba5f90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ba5f90

// @f4 0x141ba5ff0
// BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_141ba6000 {
uint64_t BSTObjectArena_Reserve();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t BSTObjectArena_Add(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult161 = BSTObjectArena_Reserve();
    if (!(callResult161 == 0)) {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(callResult161) = value261;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value321 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult161) = value321;
    }
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    return (value471 - 1);
}
}   // namespace f4m_141ba6000

// @f4 0x141ba6030
// BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_141ba6040 {
struct RefObj_141ba6040 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_141ba6040 {
    RefObj_141ba6040* ptr;
    ~QueueElem_141ba6040() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_141ba6040 {
    QueueElem_141ba6040 items[256];
    QueuePage_141ba6040* next;
};

struct PagedQueue_141ba6040 {
    QueuePage_141ba6040* headPage;
    QueuePage_141ba6040** tailNextPtr;
    QueuePage_141ba6040* tailPage;
    QueuePage_141ba6040* freePages;
    QueueElem_141ba6040* writePtr;
    QueueElem_141ba6040* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_141ba6040* queue, QueuePage_141ba6040* page);

inline void PagedQueue_141ba6040::ReleaseHeadPage(bool freeMem) {
    QueuePage_141ba6040* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_141ba6040(PagedQueue_141ba6040* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141ba6040();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_141ba6040* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_141ba6040

// @f4 0x141ba6180
// BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_141ba6190 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA10*  m_next;        // 800
};

struct PointerQueueEA10_141ba6190;

void BSTObjectArena_RemoveHeadPage(PointerQueueEA10_141ba6190* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront drops the front entry.
struct PointerQueueEA10_141ba6190
{
	PointerQueuePageEA10*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront(bool a_arg);
};

void PointerQueueEA10_141ba6190::BSTObjectArena_ClearFront(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_141ba6190

// @f4 0x141ba6210
// BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141ba6220 {
struct QueuePage2048141ba6220 {
    void* entries[256];
    QueuePage2048141ba6220* next;
};

struct PagedPointerQueue2048141ba6220 {
    QueuePage2048141ba6220* first;
    QueuePage2048141ba6220** tailLink;
    QueuePage2048141ba6220* last;
    QueuePage2048141ba6220* recycled;
    void** writeCursor;
    QueuePage2048141ba6220* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048141ba6220* queue, QueuePage2048141ba6220* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_141ba6220(PagedPointerQueue2048141ba6220* queue, bool releaseMemory)
{
    QueuePage2048141ba6220* page = queue->first;
    QueuePage2048141ba6220* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048141ba6220* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_141ba6220

// @f4 0x141ba6290
// BSTObjectArena<NiPointer<NiRefObject>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_141ba62a0 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_141ba62a0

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
