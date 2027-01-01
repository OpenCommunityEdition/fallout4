#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "TESForm.h"
#include "BSTArray_inst.h"

// @f4 0x140d12000
// BGSAcousticSpaceListener::Update   bgsacousticspacelistener.cpp:252
namespace f4m_140d12010 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
};

struct ObjectRefHandle
{
    uint32_t handle;

    ObjectRefHandle() {}
    ObjectRefHandle(uint32_t value) : handle(value) {}
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}

    bool operator!=(const ObjectRefHandle& other) const
    {
        return handle != other.handle;
    }
};

struct ASpaceRefData
{
    ObjectRefHandle handle;
    uint32_t extra;
};

struct SpaceRefStack
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        ASpaceRefData* heapData;
        char inlineStorage[64];
    };
    uint32_t size;

    ASpaceRefData* Data()
    {
        return (capacity & 0x80000000u)
            ? reinterpret_cast<ASpaceRefData*>(inlineStorage)
            : heapData;
    }
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;
};

struct RemoveLambda
{
};

extern SpaceRefStack DAT_14378a750;
extern ObjectRefHandle BSUntypedPointerHandle_hNull;
extern BSSpinLock DAT_145a73a60;

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& out);
void BSTArray_ConditionalRemove(SpaceRefStack* stack, RemoveLambda& pred, unsigned int flag);

namespace TESAudio
{
    void EnterAcousticSpaceBound(TESObjectREFR& ref);
}

namespace BGSAcousticSpaceListener
{
    // src: PC_PDB_2019 0x140d12010
    void Update()
    {
        DAT_145a73a60.Lock();

        const ObjectRefHandle* oldTop;
        ObjectRefHandle topCopy;
        ObjectRefHandle emptyCopy;
        if (DAT_14378a750.size)
        {
            topCopy = DAT_14378a750.Data()[DAT_14378a750.size - 1].handle;
            oldTop = &topCopy;
        }
        else
        {
            emptyCopy = BSUntypedPointerHandle_hNull;
            oldTop = &emptyCopy;
        }

        RemoveLambda pred;
        BSTArray_ConditionalRemove(&DAT_14378a750, pred, 0);

        ObjectRefHandle hnewTopRef(DAT_14378a750.size
            ? ObjectRefHandle(DAT_14378a750.Data()[DAT_14378a750.size - 1].handle)
            : ObjectRefHandle(BSUntypedPointerHandle_hNull));

        if (*oldTop != hnewTopRef && hnewTopRef != BSUntypedPointerHandle_hNull)
        {
            SmartPtr_14000ac90 spref = { 0 };
            ResolveHandle_14000ac90(&hnewTopRef.handle, spref);
            TESObjectREFR* ref = spref.ptr;
            if (ref)
            {
                TESAudio::EnterAcousticSpaceBound(*ref);
                ref->handleRef.DecRefCount();
            }
        }

        DAT_145a73a60.Unlock();
    }
}
}   // namespace f4m_140d12010

// @f4 0x140d12140
// BGSAcousticSpaceListener::EnableDelayedRemoval   bgsacousticspacelistener.cpp:288
namespace f4m_140d12150 {
void BSSpinLock_Lock(void* lock, const char* id);

extern unsigned char DAT_14378a700;
extern int DAT_145a73a60;
extern long DAT_145a73a64;

void BGSAcousticSpaceListener_EnableDelayedRemoval(uint8_t value)
{
    BSSpinLock_Lock(&DAT_145a73a60, 0);
    DAT_14378a700 = value;
    int count = DAT_145a73a64;
    int remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a73a60 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a73a64, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145a73a64);
    }
}
}   // namespace f4m_140d12150

// @f4 0x140d121a0
// BGSAcousticSpaceListener::ContactEvent   bgsacousticspacelistener.cpp:218
namespace f4m_140d121b0 {
// src: PC_PDB_2019 0x140d121b0

class hknpBSWorld {};
struct hknpBodyId {
    uint32_t m_id;
};

namespace TESHavokUtilities {
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& a_world, hknpBodyId a_bodyId);
}

struct GlobalMgr_140d121b0 {
    uint8_t m_unk00[0x148];
    uint32_t m_val148;
};

extern GlobalMgr_140d121b0* DAT_1458ceb28;
extern BSSpinLock DAT_145a73a60;

extern "C" void __fastcall HandleBoundEnter_f(TESObjectREFR* a_ref);
extern "C" void __fastcall HandleBoundExit_f(TESObjectREFR* a_ref);

struct Event_140d121b0 {
    uint8_t m_unk00[0x08];
    hknpBodyId m_bodies[2];
    uint8_t m_unk10;
    uint8_t m_state;
};

class Host_140d121b0 {
public:
    void Handle_140d121b0(const Event_140d121b0* a_event);

    hknpBSWorld* m_world;
    uint8_t m_unk08[0x20 - 0x08];
    uint32_t m_idx;
};

void Host_140d121b0::Handle_140d121b0(const Event_140d121b0* a_event) {
    uint8_t state = a_event->m_state;
    if (state == 0) {
        uint32_t idx = m_idx;
        if (a_event->m_bodies[1 - idx].m_id == DAT_1458ceb28->m_val148) {
            TESObjectREFR* ref = TESHavokUtilities::FindBodyIdRef(*m_world, a_event->m_bodies[idx]);
            if (ref) {
                DAT_145a73a60.Lock();
                HandleBoundEnter_f(ref);
                DAT_145a73a60.Unlock();
            }
        }
    } else if (state == 1) {
        uint32_t idx = m_idx;
        if (a_event->m_bodies[1 - idx].m_id == DAT_1458ceb28->m_val148) {
            TESObjectREFR* ref = TESHavokUtilities::FindBodyIdRef(*m_world, a_event->m_bodies[idx]);
            if (ref) {
                DAT_145a73a60.Lock();
                HandleBoundExit_f(ref);
                DAT_145a73a60.Unlock();
            }
        }
    }
}
}   // namespace f4m_140d121b0

// @f4 0x140d12290
// BGSAcousticSpaceListener::Evict   bgsacousticspacelistener.cpp:241
namespace f4m_140d122a0 {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};


// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore
{
public:
	void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

	union
	{
		BSTSmallArrayHeapAllocatorCore Core;
		char cStorage[N + sizeof(uint64_t)];
	} ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
	T& operator[](unsigned int i) { return QData()[i]; }
	void Clear()
	{
		if (QData())
			size = 0;
	}
	void RemoveAt(unsigned int auiIndex)
	{
		if (size == 1)
			Clear();
		else
		{
			unsigned int uiCount = size - auiIndex - 1;
			T* pData = QData();
			MoveItems(pData, auiIndex, auiIndex + 1, uiCount, sizeof(T));
			--size;
		}
	}

};

namespace
{
	struct ASpaceRefData
	{
		BSPointerHandle<TESObjectREFR> hRef;
		char cState;
	};
}

// BSTSmallArray<`anonymous namespace'::ASpaceRefData,64> SpaceStack
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefDataArray;
extern ASpaceRefDataArray DAT_14378a750;

namespace BGSAcousticSpaceListener
{
	// src: PC_PDB_2019 0x140d122a0
	void Evict(TESObjectREFR& arRef)
	{
		BSPointerHandle<TESObjectREFR> href = arRef.GetHandle();
		unsigned int uiIndex = (unsigned int)-1;
		const unsigned int uiSize = DAT_14378a750.size;
		for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
		{
			if (DAT_14378a750[i].hRef == href)
				uiIndex = i;
		}
		if (uiIndex != (unsigned int)-1)
			DAT_14378a750.RemoveAt(uiIndex);
	}
}
}   // namespace f4m_140d122a0

// @f4 0x140d12380
// BGSAcousticSpaceListener::KillSDM   bgsacousticspacelistener.cpp:152
namespace f4m_140d12390 {
extern "C" void BSSpinLock_Lock(void* lock, int flag);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" volatile long DAT_145a73a60;
extern "C" volatile long DAT_145a73a64;
extern "C" uint32_t DAT_14378a750;
extern "C" void* DAT_14378a758;
extern "C" uint32_t DAT_14378a798;

extern "C" void BGSAcousticSpaceListener_KillSDM()
{
    BSSpinLock_Lock(const_cast<long*>(&DAT_145a73a60), 0);
    if ((DAT_14378a750 & 0x80000000U) != 0 || DAT_14378a758 != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_14378a750);
        DAT_14378a798 = 0;
    }
    long eax = DAT_145a73a64;
    long ecx = eax - 1;
    if (ecx == 0) {
        DAT_145a73a60 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a73a64, 0, eax);
    } else {
        _InterlockedDecrement(&DAT_145a73a64);
    }
}
}   // namespace f4m_140d12390

// @f4 0x140d12940
// `anonymous namespace'::HandleBoundEnter   bgsacousticspacelistener.cpp:91
namespace f4m_140d12950 {
// src: PC_PDB_2019 0x140d12950

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace TESAudio
{
	void EnterAcousticSpaceBound(TESObjectREFR& arRef);
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore
{
public:
	void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

	union
	{
		BSTSmallArrayHeapAllocatorCore Core;
		char cStorage[N + sizeof(uint64_t)];
	} ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
	T& operator[](unsigned int i) { return QData()[i]; }

};

namespace
{
	struct ASpaceRefData
	{
		BSPointerHandle<TESObjectREFR> hRef;
		char cState;
	};
}

// BSTSmallArray<`anonymous namespace'::ASpaceRefData,64> SpaceStack
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefDataArray;
extern ASpaceRefDataArray DAT_14378a750;

// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::Add<BSPointerHandle<TESObjectREFR> >
unsigned int BSTArray_Add(ASpaceRefDataArray* apArray, BSPointerHandle<TESObjectREFR> aP0);

namespace
{
	// src: PC_PDB_2019 0x140d12950
	void HandleBoundEnter(TESObjectREFR& arRef)
	{
		BSPointerHandle<TESObjectREFR> href = arRef.GetHandle();
		unsigned int uiIndex = (unsigned int)-1;
		const unsigned int uiSize = DAT_14378a750.size;
		for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
		{
			if (DAT_14378a750[i].hRef == href)
				uiIndex = i;
		}
		if (uiIndex != (unsigned int)-1)
		{
			DAT_14378a750[uiIndex].cState = -1;
		}
		else
		{
			BSTArray_Add(&DAT_14378a750, href);
			TESAudio::EnterAcousticSpaceBound(arRef);
		}
	}
}

void (*FUN_140d12950_ref)(TESObjectREFR&) = &HandleBoundEnter;
}   // namespace f4m_140d12950

// @f4 0x140d12a10
// `anonymous namespace'::HandleBoundExit   bgsacousticspacelistener.cpp:111
namespace f4m_140d12a20 {
// addr: 0x140d12a20
// src: public symbol (anonymous namespace)::HandleBoundExit, PC_PDB_2019 0x140d12a20

struct TESObjectREFR;
struct ObjectRefHandle_140d12a20 { uint32_t value; };

extern void TESObjectREFR_GetHandle(TESObjectREFR* arRef, ObjectRefHandle_140d12a20* out);
extern void TESAudio_ExitAcousticSpaceBound(TESObjectREFR& arRef);

struct BoundEntry_140d12a20 {
    uint32_t handle;  // +0x00
    uint8_t state;    // +0x04
};

// BSTSmallArray<BoundEntry, 8>
struct BoundArray_140d12a20 {
    uint32_t capacity;  // +0x00, top bit set when the inline buffer is in use
    uint32_t pad04;
    union {
        BoundEntry_140d12a20* heap;
        BoundEntry_140d12a20 local[8];
    };                  // +0x08
    BSTArrayBase base;  // +0x48
};

extern BoundArray_140d12a20 DAT_14378a750;
extern bool DAT_14378a700;

void HandleBoundExit_f(TESObjectREFR& arRef)
{
    ObjectRefHandle_140d12a20 href;
    TESObjectREFR_GetHandle(&arRef, &href);

    uint32_t iIndex = (uint32_t)-1;
    uint32_t uiSize = DAT_14378a750.base.size;
    for (int32_t i = 0; (uint32_t)i < uiSize && iIndex == (uint32_t)-1; ++i) {
        if (((DAT_14378a750.capacity & 0x80000000u) ? &DAT_14378a750.local[0] : DAT_14378a750.heap)[i].handle == href.value)
            iIndex = i;
    }
    uint32_t uiIndex = iIndex;
    if (uiIndex == (uint32_t)-1)
        return;

    if (DAT_14378a700) {
        ((DAT_14378a750.capacity & 0x80000000u) ? &DAT_14378a750.local[0] : DAT_14378a750.heap)[uiIndex].state = 10;
        return;
    }

    if (DAT_14378a750.base.size == 1) {
        if (((DAT_14378a750.capacity & 0x80000000u) ? &DAT_14378a750.local[0] : DAT_14378a750.heap))
            DAT_14378a750.base.size = 0;
    } else {
        uint32_t uiMove = DAT_14378a750.base.size - uiIndex - 1;
        DAT_14378a750.base.MoveItems(((DAT_14378a750.capacity & 0x80000000u) ? &DAT_14378a750.local[0] : DAT_14378a750.heap), uiIndex, uiIndex + 1, uiMove, sizeof(BoundEntry_140d12a20));
        --DAT_14378a750.base.size;
    }
    TESAudio_ExitAcousticSpaceBound(arRef);
}
}   // namespace f4m_140d12a20

// @f4 0x140d12b60
// <lambda_0d4d38aeafdf64e1ffd914650f57a2c2>::operator()   bgsacousticspacelistener.cpp:260
namespace f4m_140d12b70 {
struct HandleRefObject_140d12b70
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_140d12b70
{
    char pad00[0x20];
    HandleRefObject_140d12b70 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_140d12b70* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void TESAudio_ExitAcousticSpaceBound(TESObjectREFR_140d12b70* refr);

struct Entry_140d12b70
{
    uint32_t handle;                  // 0x00
    uint8_t remaining;                // 0x04

    bool Countdown()
    {
        bool result = false;
        if (remaining != 0xff)
        {
            --remaining;
            result = remaining == 0;
        }
        return result;
    }
};

// lambda in BGSAcousticSpaceListener.cpp (PC_PDB_2019 0x140d12b70: params arData, arRemove)
int lambda_0d4d38ae_op_call(void* self, Entry_140d12b70* entry, bool* fired)
{
    if (entry->Countdown())
    {
        *fired = true;
        uint32_t handle = entry->handle;
        SmartPtr_14000ac90 sp;
        sp.ptr = 0;
        ResolveHandle_14000ac90(&handle, sp);
        TESObjectREFR_140d12b70* refr = sp.ptr;
        if (refr)
        {
            TESAudio_ExitAcousticSpaceBound(refr);
            HandleRefObject_140d12b70* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    return 1;
}
}   // namespace f4m_140d12b70

// @f4 0x140d12ea0
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarray.inl:629
namespace f4m_140d12eb0 {
// addr: 0x140d12eb0
// src: RTTI

template <uint32_t N>
class BSTSmallArrayHeapAllocator;

struct Handle_140d12eb0 { uint32_t v; };

struct ASpaceRefData_140d12eb0 {
    Handle_140d12eb0 handle;
    uint8_t flag;
};

struct Arr_140d12eb0 {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad;
    union {
        void* heap;
        char buf[64];
    };
    BSTArrayBase base;
};

uint32_t BSTArray_Add(Arr_140d12eb0* self, const Handle_140d12eb0* handle)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > functor(
        reinterpret_cast<BSTSmallArrayHeapAllocator<64>*>(self));
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, 8);
    if (index != 0xffffffff) {
        Handle_140d12eb0 h = *handle;
        ASpaceRefData_140d12eb0* items = self->local ? (ASpaceRefData_140d12eb0*)self->buf : (ASpaceRefData_140d12eb0*)self->heap;
        ASpaceRefData_140d12eb0* e = items + index;
        if (e) {
            e->handle = h;
            e->flag = 0xff;
        }
    }
    return index;
}
}   // namespace f4m_140d12eb0

// @f4 0x140d12f30
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::ConditionalRemove<<lambda_0d4d38aeafdf64e1ffd914650f57a2c2> >   bstarray.h:614
namespace f4m_140d12f40 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct TESObjectREFR {
  char form[0x20];
  BSHandleRefObject handleRef;
  void TESAudio_ExitAcousticSpaceBound();
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &handle, TESObjectREFR *&reference);

struct TimedHandle {
  unsigned handle;
  unsigned char remaining;
  bool tick() {
    if (remaining == 0xff)
      return false;
    return --remaining == 0;
  }
};

struct HandleList;
struct HandleIterator {
  TimedHandle *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    TimedHandle *heap;
    TimedHandle stored[8];
  };
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : (list.local ? list.stored : list.heap) + index;
}

enum VisitAction { Stop, Continue };

struct ExpirationVisitor {
  VisitAction operator()(TimedHandle &entry, bool &remove) const {
    remove = entry.tick();
    if (!remove)
      return Continue;
    unsigned handle = entry.handle;
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, resolved);
    TESObjectREFR *reference = resolved;
    if (reference) {
      reference->TESAudio_ExitAcousticSpaceBound();
      reference->handleRef.release();
    }
    return Continue;
  }
};

// src: small-array visitor and reference-handle expiration callback
void BSTArray_ConditionalRemove(HandleList &list, const ExpirationVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(
            it.entry - (list.local ? list.stored : list.heap));
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.local ? list.stored : list.heap, index,
                             source, moved, sizeof(TimedHandle));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(
            it.entry - (list.local ? list.stored : list.heap));
        if (list.count.size == 1) {
          if (list.local ? list.stored : list.heap)
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.local ? list.stored : list.heap, index,
                               index + 1, remaining, sizeof(TimedHandle));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_140d12f40

// @f4 0x140d131c0
// Find<`anonymous namespace'::ASpaceRefData,ArrayEqualFunctor<`anonymous namespace'::ASpaceRefData,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTSmallArrayHeapAllocator<64>,BSPointer   bstarrayalg.h:197
namespace f4m_140d131d0 {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
class TESObjectREFR;
template<class Object, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

namespace {
class ASpaceRefData {
public:
    RefHandle reference;
    unsigned data;
    bool operator==(const RefHandle& other) const { return reference.value == other.value; }
};
}

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator> class BSTArray;
template<class T, unsigned N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const {
        const void* items = this->capacityAndFlags & 0x80000000u ? this->local : this->heap;
        return static_cast<const T*>(items)[i];
    }
};
template<class T, class V>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const V& value) const { return item == value; }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x140d131d0
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> >&,
                       const RefHandle&, unsigned, const ArrayEqualFunctor<ASpaceRefData, RefHandle>&);
}   // namespace f4m_140d131d0

// @f4 0x140d13220
// Find<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64>,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:220
namespace f4m_140d13230 {
struct IdArrayOwner_140d13230 {
    uint32_t flags;               
    uint32_t unk04;               
    void* unk08;                  
    uint8_t unk10[0x38];          
    uint32_t count;               
};

uint32_t Find_f(IdArrayOwner_140d13230* owner, const uint32_t* id)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = owner->count;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        uint64_t* items = (owner->flags & 0x80000000u)
            ? reinterpret_cast<uint64_t*>(&owner->unk08)
            : reinterpret_cast<uint64_t*>(owner->unk08);
        if (static_cast<uint32_t>(items[index]) == *id)
            found = index;
    }
    return found;
}
}   // namespace f4m_140d13230

// @f4 0x140d13390
// BSTSmallArray<`anonymous namespace'::ASpaceRefData,8>::~BSTSmallArray<`anonymous namespace'::ASpaceRefData,8>
namespace f4m_140d133a0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140d133a0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140d133a0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_140d133a0 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140d133a0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140d133a0

// @f4 0x142a9e260
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9e270 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a9e270

// @f4 0x142a9e290
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9e2a0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9e2a0

// @f4 0x142a9e2d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9e2e0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9e2e0

// @f4 0x142a9e2e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9e2f0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9e2f0

// @f4 0x142a9e340
// `anonymous namespace'::`dynamic initializer for 'SpaceDataLock''   bgsacousticspacelistener.cpp:78
namespace f4m_142a9e350 {
extern int DAT_145a73a64;

void init_SpaceDataLock()
{
    DAT_145a73a64 = 0;
}
}   // namespace f4m_142a9e350

// @f4 0x142a9e350
// `anonymous namespace'::`dynamic initializer for 'SpaceStack''   bgsacousticspacelistener.cpp:79
namespace f4m_142a9e360 {
extern unsigned char DAT_14378a798[];
void BSTArrayBase_ctor(void*);
void atexit_f(void (*)());
void destroy_SpaceStack();

void init_SpaceStack()
{
    BSTArrayBase_ctor(DAT_14378a798);
    atexit_f(destroy_SpaceStack);
}
}   // namespace f4m_142a9e360

// @f4 0x142bd8d00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd8d10 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd8d10

// @f4 0x142bd8d90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd8da0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd8da0

// @f4 0x142bd8da0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8db0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd8db0

// @f4 0x142bd8db0
// `anonymous namespace'::`dynamic atexit destructor for 'SpaceStack''
namespace f4m_142bd8dc0 {
extern uint32_t DAT_14378a750;
extern uint64_t DAT_14378a758;
extern uint32_t DAT_14378a798;

void BSTArray_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void destroy_SpaceStack()
{
    if ((DAT_14378a750 & 0x80000000u) != 0 || DAT_14378a758 != 0)
    {
        BSTArray_DestructItems(&DAT_14378a750, 0, DAT_14378a798);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_14378a750);
        DAT_14378a798 = 0;
    }
    BSTArrayBase_dtor(&DAT_14378a798);
}
}   // namespace f4m_142bd8dc0
