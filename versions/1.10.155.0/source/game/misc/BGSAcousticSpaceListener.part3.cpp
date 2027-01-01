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

// @f4 0x140d11f60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d11f70 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d11f70

// @f4 0x140d11fb0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d11fc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d11fc0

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

// @f4 0x140d12c30
// <lambda_88574ffeeb182f9a3f092d91fc9e06c3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d12c40 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_88574ffe_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d12c40

// @f4 0x140d12cb0
// <lambda_8b71f82e838b8b7ba34a7cbaace64a5a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d12cc0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8b71f82e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d12cc0

// @f4 0x140d12d80
// <lambda_b8c850b66a395d5338aba6f3c592232b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d12d90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d12d90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d12d90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d12d90* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140d12d90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_b8c850b6_op_call(void* context, Entry140d12d90** item)
{
    EntryManager140d12d90* manager = DAT_1438ccfd0;
    Entry140d12d90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d12d90

// @f4 0x140d12dd0
// <lambda_b8c850b66a395d5338aba6f3c592232b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d12de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b8c850b6(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d12de0

// @f4 0x140d12e50
// <lambda_8a0574a38268e4926113428d1b654637>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d12e60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8a0574a3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d12e60

// @f4 0x140d12e70
// <lambda_8a0574a38268e4926113428d1b654637>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d12e80 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8a0574a3(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d12e80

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

// @f4 0x140d13280
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:43
namespace f4m_140d13290 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140d13290

// @f4 0x140d132f0
// BSTSmallArray<`anonymous namespace'::ASpaceRefData,8>::BSTSmallArray<`anonymous namespace'::ASpaceRefData,8>   bstsmallarray.inl:129
namespace f4m_140d13300 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140d13300

// @f4 0x140d13330
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::~BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:155
namespace f4m_140d13340 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140d13340 {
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

struct SmallArray_140d13340 {
    void BSTArray_dtor();

    SmallArrayAllocator_140d13340 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140d13340::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140d13340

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

// @f4 0x140d13470
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::AddUninitialized   bstarray.inl:731
namespace f4m_140d13480 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140d13480

// @f4 0x140d134e0
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::Clear   bstarray.inl:1188
namespace f4m_140d134f0 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140d134f0 {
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

struct SmallArray_140d134f0 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_140d134f0 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140d134f0::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140d134f0

// @f4 0x140d13550
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::DestructItems   bstarray.inl:1452
namespace f4m_140d13560 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140d13560

// @f4 0x140d13560
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::GetIndex   bstarray.inl:865
namespace f4m_140d13570 {
// An array that keeps small contents inline (high bit of the header set) and larger ones on the heap.
struct SmallArray {
    uint32_t header;
    uint32_t unk04;
    union {
        void* inlineItems[1];
        void** heapItems;
    };

    void** Begin() { return (header & 0x80000000) ? inlineItems : heapItems; }
};

// BSTArray_GetIndex: returns the index of an iterator in the array.  src: reasoned name (placeholder kept)
ptrdiff_t BSTArray_GetIndex(SmallArray* self, void** const* iterator)
{
    return *iterator - self->Begin();
}
}   // namespace f4m_140d13570

// @f4 0x140d13590
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::GetLast   bstarray.inl:546
namespace f4m_140d135a0 {
struct Entry;

// An array with inline storage, used when the top flag bit is set.  src: reasoned name
struct List {
    uint32_t flags;
    uint32_t unknown004;
    union {
        Entry** heap;
        Entry* local[8];
    };
    uint32_t count;

    Entry** BSTArray_GetLast();
};

// Address of the last entry.
Entry** List::BSTArray_GetLast()
{
    Entry** data = (flags & 0x80000000) ? local : heap;
    return &data[count - 1];
}
}   // namespace f4m_140d135a0

// @f4 0x140d135b0
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::MoveItems   bstarray.inl:1478
namespace f4m_140d135c0 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_140d135c0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x48)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140d135c0

// @f4 0x140d13610
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::Remove   bstarray.inl:1040
namespace f4m_140d13620 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8_140d13620(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x48);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140d13620

// @f4 0x140d13690
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::RemoveAt   bstarray.inl:1076
namespace f4m_140d136a0 {
struct ASpaceRefData
{
    uint64_t value;
};

struct Iter
{
    ASpaceRefData* ptr;
    ~Iter() {
}Iter& operator=(const Iter& rhs_) { ptr = (&rhs_.ptr)[0]; return *this; }
    Iter(const Iter& rhs_) : ptr((&rhs_.ptr)[0]) {  }
    Iter() {}
};

void BSTArray_Remove(void* array, uint32_t count, uint32_t flag);

struct Array
{
    uint32_t flags; // +0x0
    void* data; // +0x8
    uint8_t pad10[0x38]; // +0x10
    uint32_t count; // +0x48

    Iter RemoveAt(Iter aWhere);
    static __forceinline ASpaceRefData* GetEnd(Iter aWhere);
};

ASpaceRefData* Array::GetEnd(Iter aWhere)
{
    return (&aWhere.ptr)[0];
}

template<class T> inline T QLoad(const T& v) { return v; }

Iter Array::RemoveAt(Iter aWhere)
{
    ASpaceRefData* __restrict end = GetEnd(aWhere);
    auto t1 = (uint8_t*)this;
    ASpaceRefData* data;
    ASpaceRefData* inlineData = (ASpaceRefData*)(t1 + 8);
    if (flags & 0x80000000u)
        data = inlineData;
    else
        data = (ASpaceRefData*)this->data;

    uint32_t n = (uint32_t)(((uint8_t*)end - ((uint8_t*)data)) >> 3);
    BSTArray_Remove(this, n, 1);

    Iter result;
    if (count == 0)
        (&result.ptr)[0] = 0;
    else
    {
        ASpaceRefData* tail;
        if (flags & 0x80000000u)
            tail = inlineData;
        else
            tail = (ASpaceRefData*)this->data;
        result.ptr = tail + n;
    }
    return result;
}
}   // namespace f4m_140d136a0

// @f4 0x140d13710
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::RemoveFast   bstarray.inl:1121
namespace f4m_140d13720 {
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

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefArray;
typedef BSTArrayIterator<ASpaceRefData> ASpaceRefIterator;

template<>
// src: PC_PDB_2019 0x140d13720
ASpaceRefIterator ASpaceRefArray::RemoveFast(ASpaceRefIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ASpaceRefData));
    --size;
    return ASpaceRefIterator(*this, index);
}
}   // namespace f4m_140d13720

// @f4 0x140d137d0
// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::RemoveFast   bstarray.inl:1146
namespace f4m_140d137e0 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x48);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140d137e0

// @f4 0x140d13830
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_140d13840 {
class TESObjectREFR;

template <uint32_t N, uint32_t M>
struct BSUntypedPointerHandle
{
    uint32_t iBits;
};

template <class T, class Untyped>
struct BSPointerHandle
{
    BSPointerHandle() throw() : iBits(0) {}
    uint32_t iBits;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// src: PC_PDB_2019 0x140d13840
template <>
bool BSTArray<RefHandle, BSScrapArrayAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = Allocate(aiNewSize, sizeof(RefHandle));
            else
                ok = Reallocate(aiNewSize, size, 0, 0, sizeof(RefHandle));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_140d13840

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

// @f4 0x142a9e2a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9e2b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9e2b0

// @f4 0x142a9e2b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9e2c0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9e2c0

// @f4 0x142a9e2c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9e2d0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9e2d0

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

// @f4 0x142a9e2f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9e300 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9e300

// @f4 0x142a9e310
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9e320 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9e320

// @f4 0x142a9e330
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9e340 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9e340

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

// @f4 0x142a9e370
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9e380 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9e380

// @f4 0x142a9e390
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9e3a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9e3a0

// @f4 0x142a9e3b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9e3c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9e3c0

// @f4 0x142a9e3d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9e3e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9e3e0

// @f4 0x142a9e3f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9e400 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a73a84;
extern float DAT_145a73a88;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a73a84 = fBS2HkScaleSC_f;
	DAT_145a73a88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9e400

// @f4 0x142a9e420
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9e430 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a73a74;
extern float DAT_145a73a78;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a73a74 = fHk2BSScaleSC;
	DAT_145a73a78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9e430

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

// @f4 0x142bd8d60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8d70

// @f4 0x142bd8d70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd8d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8d80

// @f4 0x142bd8d80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd8d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd8d90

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
