#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141b50280
// BSJobs::JobList::JobList   bsjobs.cpp:1957
namespace f4m_141b50290 {
// The object allocated and registered here.  src: reasoned name
struct Object {
    char pad00[0xc8];
    uint32_t fieldc8;   // +0xc8
};

extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);
extern "C" Object* BSJobs_JobListLocal_ctor(Object* object, void* a2, bool a3, int32_t a4,
                                 uint32_t a5, uint32_t a6, uint64_t a8, bool a9);
extern "C" void BSJobs_JobListLocal_Register(Object** out);

// Allocates and constructs the object, applies the flag and registers it.
// src: reasoned name
Object** BSJobs_JobList_ctor(Object** out, void* a2, bool a3, int32_t a4,
                       uint32_t a5, uint32_t a6, bool a7, uint64_t a8, bool a9)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    Object* object = (Object*)((MemoryManager*)DAT_1438cc980)->Allocate(0xd0, 0, false);
    if (object != NULL)
        object = BSJobs_JobListLocal_ctor(object, a2, a3, a4, a5, a6, a8, a9);

    *out = object;

    if (a7)
        object->fieldc8 |= 0x10;
    else
        object->fieldc8 &= ~0x10;

    BSJobs_JobListLocal_Register(out);
    return out;
}
}   // namespace f4m_141b50290

// @f4 0x141b50360
// BSJobs::JobList::~JobList   bsjobs.cpp:1964
namespace f4m_141b50370 {
extern "C" void BSJobs_JobListLocal_Free(void* self);
extern "C" void BSJobs_JobListLocal_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b50370 {
    void* head;
};

extern "C" void BSJobs_JobList_dtor(Cls_141b50370* self)
{
    BSJobs_JobListLocal_Free(self);
    void* node = self->head;
    if (node != nullptr) {
        BSJobs_JobListLocal_dtor(node);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_141b50370

// @f4 0x141b50470
// BSJobs::JobList::InsertSyncPoint   bsjobs.cpp:1984
namespace f4m_141b50480 {
void BSJobs_JobListLocal_InsertSyncPoint(void*);

void BSJobs_JobList_InsertSyncPoint(void* apArg1)
{
    BSJobs_JobListLocal_InsertSyncPoint(*(void**)apArg1);
}
}   // namespace f4m_141b50480

// @f4 0x141b50480
// BSJobs::JobList::SetConcurrencyParameters   bsjobs.cpp:1990
namespace f4m_141b50490 {
// src: reasoned layout of the shared state
struct State_141b50490 {
    char unk00[0xc4];
    unsigned int count;  // c4
    char unkc8[4];
    unsigned char mode;  // cc
};

struct Handle_141b50490 {
    State_141b50490* state;  // 00
};

// src: reasoned; sets the mode and the count (capped at 32). Name unknown.
void BSJobs_JobList_SetConcurrencyParameters(const Handle_141b50490* handle, unsigned char mode, unsigned int count)
{
    State_141b50490* state = handle->state;
    state->mode = mode;
    state->count = count < 0x20 ? count : 0x20;
}
}   // namespace f4m_141b50490

// @f4 0x141b504b0
// BSJobs::JobList::GetSingleThreaded   bsjobs.cpp:1995
namespace f4m_141b504c0 {
// src: reasoned layout of the shared state
struct State_141b504c0 {
    char unk00[0xc4];
    unsigned int count;  // c4
};

struct Handle_141b504c0 {
    State_141b504c0* state;  // 00
};

// src: reasoned; 1 when the count is zero. Name unknown.
int BSJobs_JobList_GetSingleThreaded(const Handle_141b504c0* handle)
{
    return handle->state->count == 0;
}
}   // namespace f4m_141b504c0

// @f4 0x141b504d0
// BSJobs::JobList::GetNumPendingJobsInList   bsjobs.cpp:2002
namespace f4m_141b504e0 {
// A base object whose value field sits at 0x10.
struct Base
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int value;
};

// An owner that holds the base object by pointer.
struct Owner
{
    Base* base;
};

// src: reasoned name (single-pointer field read).
int BSJobs_JobList_GetNumPendingJobsInList(Owner* self)
{
    return self->base->value;
}
}   // namespace f4m_141b504e0

// @f4 0x141b504e0
// BSJobs::JobList::GetNumUsedThreads   bsjobs.cpp:2011
namespace f4m_141b504f0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xc4];
	unsigned int uc4;
};



unsigned int BSJobs_JobList_GetNumUsedThreads(Object* apThis)
{

	return apThis->p0->uc4;
}
}   // namespace f4m_141b504f0

// @f4 0x141b504f0
// BSJobs::JobList::Submit   bsjobs.cpp:2036
namespace f4m_141b50500 {
struct FUN_141b50500_Object;
void BSJobs_JobListLocal_Submit(FUN_141b50500_Object* a, FUN_141b50500_Object* b);

// Reasoned: a reference; calls BSJobs_JobListLocal_Submit with its object and the other reference's object (or NULL).
struct FUN_141b50500_Ref
{
    FUN_141b50500_Object* object;
    void BSJobs_JobList_Submit(const FUN_141b50500_Ref* other) const;
};

void FUN_141b50500_Ref::BSJobs_JobList_Submit(const FUN_141b50500_Ref* other) const
{
    BSJobs_JobListLocal_Submit(object, other ? other->object : NULL);
}
}   // namespace f4m_141b50500

// @f4 0x141b50510
// BSJobs::JobList::Wait   bsjobs.cpp:2017
namespace f4m_141b50520 {
void BSJobs_JobListLocal_Wait(void* apObject);

void BSJobs_JobList_Wait(void** apThis)
{
	if (*apThis)
		BSJobs_JobListLocal_Wait(*apThis);
}
}   // namespace f4m_141b50520

// @f4 0x141b50530
// BSJobs::JobList::TryWait   bsjobs.cpp:2031
namespace f4m_141b50540 {
bool BSJobs_JobListLocal_TryWait(void* state);

struct Handle_141b50540 {
    void* state;  // 00
};

// src: reasoned; BSJobs_JobListLocal_TryWait on the state, or true without one. Name unknown.
bool BSJobs_JobList_TryWait(const Handle_141b50540* handle)
{
    void* state = handle->state;
    if (state) {
        return BSJobs_JobListLocal_TryWait(state);
    }
    return true;
}
}   // namespace f4m_141b50540

// @f4 0x141b50550
// BSJobs::JobList::Reset   bsjobs.cpp:2022
namespace f4m_141b50560 {
void BSJobs_JobListLocal_Reset(void* apObject);

void BSJobs_JobList_Reset(void** apThis)
{
	if (*apThis)
		BSJobs_JobListLocal_Reset(*apThis);
}
}   // namespace f4m_141b50560

// @f4 0x141b50570
// BSJobs::JobList::IsSubmitted   bsjobs.cpp:2043
namespace f4m_141b50580 {
struct Object
{
    uint8_t unknown000[0xC8];
    uint32_t flags;
};

struct Wrapper
{
    Object* object;
};

bool BSJobs_JobList_IsSubmitted(const Wrapper* wrapper)
{
    Object* object = wrapper->object;
    uint32_t flags = object->flags;
    flags >>= 1;
    return (uint8_t)~flags & 1;
}
}   // namespace f4m_141b50580

// @f4 0x141b50590
// BSJobs::JobList::GetName   bsjobs.cpp:2049
namespace f4m_141b505a0 {
extern "C" void BSFixedString_ctor(void* self, void* name);
extern "C" void atexit_f(void* self);
extern "C" uint32_t DAT_1458d4178;
extern "C" char DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char QEmptyString_2_destroy_empty;

extern "C" void* BSJobs_JobList_GetName(void* self)
{
    void* p = *reinterpret_cast<void**>(self);
    if (p != nullptr) {
        return reinterpret_cast<uint8_t*>(p) + 0x60;
    }
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    return &DAT_1458d4170;
}
}   // namespace f4m_141b505a0

// @f4 0x141b50620
// BSJobs::JobList::WaitForAll   bsjobs.cpp:2132
namespace f4m_141b50630 {
struct Worker;
void BSJobs_JobListLocal_Wait(Worker* worker);

struct WorkerSlot {
    Worker* worker;
};

struct WorkerList {
    struct iterator {
        explicit iterator(WorkerSlot** p) : current(p) {}
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++() { ++current; return *this; }
        WorkerSlot* operator*() const { return *current; }
        WorkerSlot** current;
    };
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    WorkerSlot** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern WorkerList BSJobs_JobListLocal_JobListA;

// Wakes every registered worker.
void BSJobs_JobList_WaitForAll() {
    for (WorkerList::iterator it = BSJobs_JobListLocal_JobListA.begin(), last = BSJobs_JobListLocal_JobListA.end(); it != last; ++it) {
        if ((*it)->worker) {
            BSJobs_JobListLocal_Wait((*it)->worker);
        }
    }
}
}   // namespace f4m_141b50630

// @f4 0x141b50680
// BSJobs::InitSystem   bsjobs.cpp:2141
namespace f4m_141b50690 {
// BSJobs_InitSystem: starts the job system with a_threadCount workers (clamped to 1..32 and to the
// number of available processors), recording the processor information globally first.

struct ProcessorInfo
{
    ProcessorInfo() {}

    uint32_t value00;
    uint32_t value04;
    uint32_t processorCount;
    unsigned char pad0c[0x34];
};

ProcessorInfo BSJobs_GetCPUInfo();

extern uint32_t BSJobs_iNumPhysicalCpuCores;
extern uint32_t BSJobs_iNumLogicalCpuCores;
extern uint32_t BSJobs_iNumCpuPackages;

struct JobSystem
{
    void BSJobs_InitSystem(uint32_t a_arg, uint32_t a_threadCount);
    void BSJobs_JobThread_InitThreads(uint32_t a_arg, uint32_t a_threadCount);
};

void JobSystem::BSJobs_InitSystem(uint32_t a_arg, uint32_t a_threadCount)
{
    uint32_t threads = a_threadCount;
    if (a_threadCount - 1 > 0x1f) {
        threads = 0x20;
    }
    uint32_t workers;
    {
        ProcessorInfo info = BSJobs_GetCPUInfo();
        BSJobs_iNumLogicalCpuCores = info.value04;
        BSJobs_iNumPhysicalCpuCores = info.processorCount;
        BSJobs_iNumCpuPackages = info.value00;
        workers = threads < info.processorCount ? threads : info.processorCount;
    }
    BSJobs_JobThread_InitThreads(a_arg, workers);
}
}   // namespace f4m_141b50690

// @f4 0x141b50700
// BSJobs::ShutdownSystem   bsjobs.cpp:2156
namespace f4m_141b50710 {
void BSJobs_JobThread_ShutDown();

void BSJobs_ShutdownSystem(void)
{
    BSJobs_JobThread_ShutDown();
    return;
}
}   // namespace f4m_141b50710

// @f4 0x141b50710
// BSJobs::SetCallback   bsjobs.cpp:1251
namespace f4m_141b50720 {
extern void* BSJobs_pInitCallback;

void BSJobs_SetCallback(void* rcx)
{
    BSJobs_pInitCallback = rcx;
}
}   // namespace f4m_141b50720

// @f4 0x141b50720
// BSJobs::SetThreadEntryCallback   bsjobs.cpp:1260
namespace f4m_141b50730 {
extern void* BSJobs_pThreadEntryCallback;

void BSJobs_SetThreadEntryCallback(void* rcx)
{
    BSJobs_pThreadEntryCallback = rcx;
}
}   // namespace f4m_141b50730

// @f4 0x141b50730
// BSJobs::GetNumJobThreads   bsjobs.cpp:2161
namespace f4m_141b50740 {
// mov eax, dword ptr [rip -> BSJobs_JobThread_uiNumJobThreads]. // src: reasoned name

extern "C" { extern int BSJobs_JobThread_uiNumJobThreads; }

int BSJobs_GetNumJobThreads(void)
{
    return BSJobs_JobThread_uiNumJobThreads;
}
}   // namespace f4m_141b50740

// @f4 0x141b50740
// BSJobs::GetJobThread   bsjobs.cpp:2166
namespace f4m_141b50750 {
// src: reasoned; a 0xa78-byte slot
struct Slot_141b50750 {
    char data[0xa78];
};

extern unsigned int BSJobs_JobThread_uiNumJobThreads;
extern Slot_141b50750 BSJobs_JobThread_ThreadA[];

// src: reasoned; the global slot for the index, or null past the count. Name unknown.
Slot_141b50750* BSJobs_GetJobThread(unsigned int index)
{
    if (index < BSJobs_JobThread_uiNumJobThreads) {
        return &BSJobs_JobThread_ThreadA[index];
    }
    return 0;
}
}   // namespace f4m_141b50750

// @f4 0x141b50770
// BSJobs::SetPrioritize   bsjobs.cpp:1245
namespace f4m_141b50780 {
// mov byte ptr [rip -> bPrioritize], cl. // src: reasoned name

extern "C" { extern unsigned char bPrioritize; }

void BSJobs_SetPrioritize(char v)
{
    bPrioritize = v;
}
}   // namespace f4m_141b50780

// @f4 0x141b50780
// BSJobs::CountSetBits   bsjobs.cpp:175
namespace f4m_141b50790 {
namespace BSJobs
{
    unsigned int CountSetBits(unsigned __int64 bitMask);
}

// src: PC_PDB_2019 0x141b50790
unsigned int BSJobs::CountSetBits(unsigned __int64 bitMask)
{
    unsigned int count = 0;
    unsigned __int64 mask = 0x8000000000000000ULL;
    for (int i = 0; i < 64; ++i)
    {
        count += ((bitMask & mask) != 0);
        mask >>= 1;
    }
    return count;
}
}   // namespace f4m_141b50790

// @f4 0x141b50a30
// BSJobs::GetCPUCount   bsjobs.cpp:300
namespace f4m_141b50a40 {
struct Localm48;
struct Arg1;
struct Object;
struct Arg2;

struct Localm48
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x34];
};

struct Arg1
{
	unsigned int u0;
};

struct Object
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

void BSJobs_GetCPUInfo(void*);

void BSJobs_GetCPUCount(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	Localm48 kLocalm48;
	BSJobs_GetCPUInfo(&kLocalm48);
	apArg1->u0 = kLocalm48.u4;
	apThis->u0 = kLocalm48.u8;
	unsigned int v0 = kLocalm48.u0;
	apArg2->u0 = v0;
}
}   // namespace f4m_141b50a40

// @f4 0x141b50cb0
// BSJobs::JobListLocal::Submit   bsjobs.cpp:1894
namespace f4m_141b50cc0 {
struct JobListLocal;

struct ThreadJobListState
{
    void* p0;
    int v8;
    int vc;
    int v10;
    int v14;
    unsigned char v18;
    unsigned char v19;
};

struct JobListLocal
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x7c];
    int64_t m90;
    uint8_t pad98[0x8];
    int ma0;
    char pada4[0x4];
    void* ma8;
    void* mb0;
    uint8_t padb8[0x8];
    unsigned int mc0;
    unsigned int mc4;
    unsigned int mc8;
};

void BSJobs_JobListLocal_AddTerminator(JobListLocal*);
void BSJobs_JobListLocal_RunJobsInternal(JobListLocal*, unsigned int, ThreadJobListState&, bool);
void BSJobs_JobThread_OnSubmit(JobListLocal*);

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

void BSJobs_JobListLocal_Submit(JobListLocal* self, JobListLocal* apWaitForJobList, bool abSingleThreaded)
{
    self->m90 = 0;
    unsigned int& usedThreads = self->mc4;
    bool empty = (usedThreads == 0);
    abSingleThreaded = abSingleThreaded | empty;
    self->mc8 &= 0xfffffffd;

    if (self->m10 != 0)
    {
        BSJobs_JobListLocal_AddTerminator(self);
        if (apWaitForJobList != 0)
        {
            unsigned int c = apWaitForJobList->mc0;
            self->ma8 = (void*)((uint8_t*)apWaitForJobList + ((uint64_t)c + 0xe) * 8);
        }
        else
        {
            self->ma8 = 0;
        }
        unsigned int idx = (self->mc0 + 1) & 3;
        self->mc0 = idx;
        *((__int64*)((uint8_t*)self + 0x70) + idx) = 1;

        if (abSingleThreaded)
        {
            ThreadJobListState state;
            state.p0 = 0;
            *(__int64*)&state.vc = 0;
            state.v8 = self->ma0;
            state.v14 = 0;
            state.v18 = abSingleThreaded;
            state.v19 = 0;
            BSJobs_JobListLocal_RunJobsInternal(self, 0, state, false);
        }
        else
        {
            BSJobs_JobThread_OnSubmit(self);
        }
    }
    else
    {
        void* eventFlag = self->mb0;
        if (eventFlag != 0)
        {
            SetEvent(*((void**)eventFlag));
        }
    }
}
}   // namespace f4m_141b50cc0

// @f4 0x141b50db0
// BSJobs::JobListLocal::Wait   bsjobs.cpp:1049
namespace f4m_141b50dc0 {
namespace BSJobs
{
	class JobListLocal  // src: RTTI
	{
	public:
		void Reset();
		void BSJobs_JobListLocal_Wait();

		bool IsFinished() const { return ((flags >> 1) & 1) != 0; }

		uint8_t  unk00[0x10];
		uint32_t jobCount;    // 10
		uint32_t pad14;       // 14
		int64_t* slots;       // 18
		uint8_t  unk20[8];
		uint32_t slotCount;   // 28
		uint8_t  unk2C[0x3C];
		HANDLE   doneEvent;   // 68
		uint8_t  unk70[0x28];
		int64_t  pending;     // 98
		int64_t  waiters;     // A0
		uint8_t  unkA8[0x20];
		uint32_t flags;       // C8
	};
}

void BSJobs::JobListLocal::BSJobs_JobListLocal_Wait()
{
	if (jobCount > 0) {
		if (IsFinished() || slotCount == 0)
			return;
		while (*(slotCount == 0 ? 0 : &slots[slotCount - 1]) > 0)
			SwitchToThread();
		_InterlockedIncrement64(&waiters);
		while (pending > 0)
			WaitForSingleObjectEx(doneEvent, INFINITE, FALSE);
		Reset();
	}
	flags |= 2;
}
}   // namespace f4m_141b50dc0

// @f4 0x141b51160
// <lambda_037b9db994ee83a1696f9f648c01023b>::<lambda_037b9db994ee83a1696f9f648c01023b>   bsjobs.cpp:811
namespace f4m_141b51170 {
void BSFixedString_ctor_2(void* apThis);

void* lambda_037b9db9_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_141b51170

// @f4 0x141b51180
// <lambda_037b9db994ee83a1696f9f648c01023b>::operator()   bsjobs.cpp:811
namespace f4m_141b51190 {
// src: PC_PDB_2019 0x141b51190
// <lambda_037b9db994ee83a1696f9f648c01023b>::operator()
// Original source file: BSSystem/BSJobs.cpp
//
// Reports whether a job's name differs from the name captured by this
// predicate. A null job compares against the empty string the lambda keeps
// in a lazily constructed function-local static.

class BSFixedString
{
public:
    BSFixedString(char const*) throw();
    ~BSFixedString() throw();

    char const* data;           // +0x00
};

extern "C" {
    extern int DAT_1458d4178;               // guard for the function-local static
    extern BSFixedString DAT_1458d4170;     // BSFixedString empty
    extern char DAT_142c4bb83[];            // ""
    void QEmptyString_2_destroy_empty_2();                   // atexit destructor for the static
}

struct Job
{
    char pad[0x60];
    BSFixedString name;         // +0x60
};

struct Lambda_037b9db994ee83a1696f9f648c01023b
{
    BSFixedString name;         // +0x00, captured by value

    int operator()(Job** apJobList);
};

// src: PC_PDB_2019 0x141b51190
int Lambda_037b9db994ee83a1696f9f648c01023b::operator()(Job** apJobList)
{
    Job* p = *apJobList;
    BSFixedString* n;
    if (p)
    {
        n = &p->name;
    }
    else
    {
        int guard = DAT_1458d4178;
        if (!(guard & 1))
        {
            DAT_1458d4178 = guard | 1;
            BSFixedString* e = &DAT_1458d4170;
            e->BSFixedString::BSFixedString(DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty_2);
        }
        n = &DAT_1458d4170;
    }
    return n->data != name.data;
}
}   // namespace f4m_141b51190

// @f4 0x141b51220
// BSJobs::JobThread::RunJob   bsjobs.cpp:1779
namespace f4m_141b51230 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern bool bPrioritize;

namespace BSJobs {
struct ThreadJobListState;
class JobListLocal {
public:
    char jobArraysAndName[0x68];
    void *ThreadSignOffEvent;
    __int64 lDoneGuards[4], CurrentJob, lNumThreadsSignedUp, lVersion;
    __int64 *lpWaitForGuard;
    void *pEventFlag;
    unsigned NumSyncs, LastSignalJob, CurrentDoneGuard, UsedThreads, Flags;
    unsigned char OverallPriority;

    bool canRun() const { return lpWaitForGuard ? *lpWaitForGuard <= 0 : true; }

private:
    friend class JobThread;
    int RunJobsInternal(unsigned, ThreadJobListState &, bool);
};
struct ThreadJobListState {
    JobListLocal *pJobList;
    int Version;
    unsigned SignalIndex, LastJobIndex, NextJobIndex;
    bool bSingleThreaded;
    unsigned char Priority;
};
struct SubmitJobDesc {
    JobListLocal *pJobList;
    unsigned JobIndexStart, SignalIndexStart;
    int Version;
};
class JobThread {
    class SubmitRingBuffer {
    public:
        struct Desc : SubmitJobDesc {
            long ToConsume, ToConsumeCommit;
            char cacheLineTail[32];
        };
        Desc BufferA[256];
        volatile unsigned __int64 Cursor;
        char cursorLineTail[56];
        volatile unsigned __int64 Committed;
        void AdvanceCursor();
    };
    char threadState[0x50];
    ThreadJobListState StateA[64];
    unsigned LinkA[64][2];
    void *pSemaphore;
    SubmitRingBuffer *pRingBuffer;
    unsigned __int64 NextRingFetch;
    unsigned NextAvailStateIndex, ActiveStateList, ThreadNum;
    volatile bool bShutDown;
    static const unsigned LinkNull = ~0u;
    unsigned ActivateNextAvail();
public:
    void OnResubmit(const ThreadJobListState &);
private:
    void RunJob();

    bool isActive(const SubmitJobDesc &desc) const {
        unsigned found = LinkNull;
        if (ActiveStateList != LinkNull) {
            unsigned i = ActiveStateList;
            do {
                JobListLocal *list = StateA[i].pJobList;
                if (list == desc.pJobList && static_cast<int>(list->lVersion) == desc.Version)
                    found = i;
                else
                    i = LinkA[i][0];
            } while (found == LinkNull && i != ActiveStateList);
        }
        return found != LinkNull;
    }

    void deactivate(unsigned selected) {
        unsigned next = LinkA[selected][0];
        if (next == selected)
            ActiveStateList = LinkNull;
        else {
            unsigned prev = LinkA[selected][1];
            if (ActiveStateList == selected)
                ActiveStateList = next;
            LinkA[next][1] = prev;
            LinkA[prev][0] = next;
        }
        LinkA[selected][0] = NextAvailStateIndex;
        LinkA[selected][1] = LinkNull;
        NextAvailStateIndex = selected;
    }
};

// src: PC_PDB_2019 0x141b51230
void JobThread::RunJob() {
    NextRingFetch = pRingBuffer->Cursor;
    bool done = false;
    while (!done) {
        done = bShutDown;
        if (done)
            break;
        if (NextAvailStateIndex != LinkNull) {
            SubmitRingBuffer *source = pRingBuffer;
            SubmitRingBuffer::Desc *item = 0;
            source->AdvanceCursor();
            while (NextRingFetch != source->Committed && !item) {
                const unsigned __int64 position = NextRingFetch;
                if (source->BufferA[position & 255].ToConsume > 0)
                    item = &source->BufferA[position & 255];
                else
                    NextRingFetch = position + 1;
            }
            if (item && !isActive(*item) && item->ToConsume > 0 &&
                _InterlockedDecrement(&item->ToConsume) >= 0) {
                int version = item->Version;
                unsigned signal = item->SignalIndexStart, start = item->JobIndexStart;
                ThreadJobListState &work = StateA[ActivateNextAvail()];
                work.pJobList = item->pJobList;
                work.Version = version;
                work.SignalIndex = signal;
                work.NextJobIndex = start;
                work.LastJobIndex = start;
                work.Priority = work.pJobList->OverallPriority;
                SubmitRingBuffer *owner = pRingBuffer;
                _InterlockedDecrement(&item->ToConsumeCommit);
                owner->AdvanceCursor();
            }
        }
        if (ActiveStateList == LinkNull)
            break;
        bool changed;
        do {
            unsigned selected = LinkNull, i = ActiveStateList;
            unsigned char priority = 255;
            changed = false;
            do {
                const ThreadJobListState &slot = StateA[i];
                if (slot.Priority < priority && slot.pJobList->canRun()) {
                    priority = slot.Priority;
                    selected = i;
                }
                i = LinkA[i][0];
            } while (i != ActiveStateList);
            if (selected != LinkNull) {
                bool singleJob = bPrioritize;
                if (!priority)
                    singleJob = false;
                ThreadJobListState &work = StateA[selected];
                int result = work.pJobList->RunJobsInternal(ThreadNum, work, singleJob);
                if (result & 16) {
                    OnResubmit(work);
                    changed = true;
                }
                if (result & 0x26) {
                    JobListLocal *list = work.pJobList;
                    if (list) {
                        if (!(result & 4) && !_InterlockedDecrement64(&list->lNumThreadsSignedUp))
                            SetEvent(list->ThreadSignOffEvent);
                        work.pJobList = 0;
                    }
                    deactivate(selected);
                    changed = true;
                }
            }
            changed &= ActiveStateList != LinkNull;
        } while (changed);
    }
}
} // namespace BSJobs
}   // namespace f4m_141b51230

// @f4 0x141b51530
// <lambda_5220284ce831716c97b5bc25b3cdce5f>::operator()   bsjobs.cpp:1622
namespace f4m_141b51540 {
namespace BSThread {
    enum StackSize {
        kDefault = 0
    };
}

namespace BSJobs {
    class JobThread {
    public:
        void Start(BSThread::StackSize aeStackSize, int32_t aiPriority, int32_t aiAffinity, uint32_t auiIndex);
    };
}

struct JobThreadConfig {
    BSThread::StackSize eStackSize;
    int32_t iPriority;
    int32_t iAffinity;
};

extern JobThreadConfig BSJobs_DefaultThreadPropertiesA[];

struct JobThreadStartLambda {
    const uint32_t* pConfigCount;
    const JobThreadConfig* const* ppConfigs;

    bool lambda_5220284c_op_call(BSJobs::JobThread& arThread, uint32_t auiIndex) const;
};

bool JobThreadStartLambda::lambda_5220284c_op_call(BSJobs::JobThread& arThread, uint32_t auiIndex) const {
    const JobThreadConfig* pConfig = (auiIndex < *pConfigCount) ? &(*ppConfigs)[auiIndex] : &BSJobs_DefaultThreadPropertiesA[auiIndex];
    arThread.Start(pConfig->eStackSize, pConfig->iPriority, pConfig->iAffinity, auiIndex);
    return true;
}
}   // namespace f4m_141b51540

// @f4 0x141b515e0
// <lambda_20c53c2eb568576a5ce3182f86172fa6>::operator()   bsjobs.cpp:2134
namespace f4m_141b515f0 {
void BSJobs_JobListLocal_Wait(void* ptr);

int32_t lambda_20c53c2e_op_call(void* unused, const void** value)
{
    if (*value != nullptr)
        BSJobs_JobListLocal_Wait(const_cast<void*>(*value));
    return 1;
}
}   // namespace f4m_141b515f0

// @f4 0x141b51610
// <lambda_20c53c2eb568576a5ce3182f86172fa6>::<helper_func_cdecl>   bsjobs.cpp:2137
namespace f4m_141b51620 {
void BSJobs_JobListLocal_Wait(void* state);

struct Handle_141b51620 {
    void* state;  // 00
};

// src: reasoned; BSJobs_JobListLocal_Wait on the held state when there is one; returns 1. Name unknown.
int lambda_20c53c2e(const Handle_141b51620* handle)
{
    void* state = handle->state;
    if (state) {
        BSJobs_JobListLocal_Wait(state);
    }
    return 1;
}
}   // namespace f4m_141b51620

// @f4 0x141b51650
// BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>::Add<int>   bstarray.inl:629
namespace f4m_141b51660 {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_Add(int value);
};

uint32_t IntArray::BSTArray_Add(int value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace f4m_141b51660

// @f4 0x141b516b0
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::Add<unsigned int>   bstarray.inl:629
namespace f4m_141b516c0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};



unsigned int BSTArray_Add_2(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned __int64)((unsigned int)auiArg1);
	}
	}
	return r0;
}
}   // namespace f4m_141b516c0

// @f4 0x141b51940
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::CopyTo<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_141b51950 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b51950Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown141b51950Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown141b51950Iterator {
public:
    explicit Unknown141b51950Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown141b51950Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown141b51950Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown141b51950Item;

// A BSTArray of pointers on the heap allocator.
class Unknown141b51950Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown141b51950Item* T;

    Unknown141b51950Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown141b51950Iterator<const T>(first);
    }
    Unknown141b51950Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown141b51950Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown141b51950Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown141b51950Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo(const Unknown141b51950Array* source, Unknown141b51950Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_141b51950

// @f4 0x141b51ad0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::ForEach<<lambda_037b9db994ee83a1696f9f648c01023b> >   bstarray.h:676
namespace f4m_141b51ae0 {
// A pooled, shared string; two strings are the same when they share their data.
// src: shared symbol map (class name and constructor), modding community
class BSFixedString {
public:
    BSFixedString(const char* text) throw();

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    void* data;
};

int atexit_f(void (*function)()) throw();
void QEmptyString_2_destroy_empty_2();

// The once-only flag and the storage of the empty string below.  In the game they belong to a function-local
// static; here they are named by address so that they bind to the game's own.
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;

// The empty string, built the first time it is asked for and ended at exit by QEmptyString_2_destroy_empty_2.
inline const BSFixedString& EmptyString()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return DAT_1458d4170;
}

// What an entry is about; its name is at 0x60.
struct NamedThing {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    BSFixedString name;
};

// An entry of the list.
struct Entry {
    const BSFixedString& GetName() const { return thing ? thing->name : EmptyString(); }

    NamedThing* thing;
};

// Stops the walk at the first entry with a given name.
struct NameIsNot {
    uint32_t operator()(Entry* entry) const
    {
        if (entry->GetName() == name) {
            return 0;
        }
        return 1;
    }

    BSFixedString name;
};

// The entries, laid out as the engine's dynamic array.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Entry** begin() { return empty() ? 0 : static_cast<Entry**>(data); }
    Entry** end() { return empty() ? 0 : static_cast<Entry**>(data) + size; }

    uint32_t BSTArray_ForEach(NameIsNot& functor);
};

// Shows the functor every entry until it answers something other than 1 (go on): answers 0 when an entry has the
// name, 1 when none has.
uint32_t EntryArray::BSTArray_ForEach(NameIsNot& functor)
{
    uint32_t result = 1;
    Entry** entry = begin();
    Entry** last = end();
    for (; entry != last; ++entry) {
        result = functor(*entry);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141b51ae0

// @f4 0x141b51bb0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::ForEach<<lambda_20c53c2eb568576a5ce3182f86172fa6> >   bstarray.h:676
namespace f4m_141b51bc0 {
class NestedObject;

extern "C" void BSJobs_JobListLocal_Wait(NestedObject* object);

struct Entry
{
    NestedObject* nested;
};

struct ObjectArray
{
    Entry** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_2(ObjectArray* array)
{
    Entry** current = array->count == 0 ? 0 : array->items;
    Entry** end = array->count == 0 ? 0 : array->items + array->count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        NestedObject* nested = entry->nested;
        if (nested)
            BSJobs_JobListLocal_Wait(nested);
    }
    return 1;
}
}   // namespace f4m_141b51bc0

// @f4 0x141b51c10
// BSJobs::JobListLocal::ForEachJobList<<lambda_037b9db994ee83a1696f9f648c01023b> >   bsjobs.cpp:799
namespace f4m_141b51c20 {
extern unsigned char BSJobs_JobListLocal_JobListA[];
void BSFixedString_dtor(void*);
void BSTArray_ForEach(void*, void*);

void BSJobs_JobListLocal_ForEachJobList(void* apArg1)
{
    BSTArray_ForEach(BSJobs_JobListLocal_JobListA, apArg1);
    BSFixedString_dtor(apArg1);
}
}   // namespace f4m_141b51c20

// @f4 0x141b51c40
// BSJobs::JobListLocal::ForEachJobList<<lambda_20c53c2eb568576a5ce3182f86172fa6> >   bsjobs.cpp:799
namespace f4m_141b51c50 {
struct Registration {
    void* handler;
};

void BSJobs_JobListLocal_Wait(void* handler);

// A forward iterator over an array of pointers.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

// A global list of registrations.
struct RegistrationList {
    Registration** entries;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<Registration*> begin() { return ArrayIterator<Registration*>(!size ? 0 : entries); }
    ArrayIterator<Registration*> end() { return ArrayIterator<Registration*>(size ? entries + size : 0); }
};

extern RegistrationList BSJobs_JobListLocal_JobListA;

// Notifies every registered handler.
void BSJobs_JobListLocal_ForEachJobList_2() {
    for (ArrayIterator<Registration*> it = BSJobs_JobListLocal_JobListA.begin(), end = BSJobs_JobListLocal_JobListA.end(); it != end; ++it) {
        if ((*it)->handler) {
            BSJobs_JobListLocal_Wait((*it)->handler);
        }
    }
}
}   // namespace f4m_141b51c50

// @f4 0x141b51ca0
// BSJobs::JobThread::ForEachThread<<lambda_5220284ce831716c97b5bc25b3cdce5f> >   bsjobs.cpp:1599
namespace f4m_141b51cb0 {
struct SetupEntry_141b51cb0 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct SetupBlock_141b51cb0 {
    uint32_t* count;
    SetupEntry_141b51cb0** items;
};

extern uint32_t BSJobs_JobThread_uiNumJobThreads;
extern unsigned char BSJobs_JobThread_ThreadA[];
extern SetupEntry_141b51cb0 BSJobs_DefaultThreadPropertiesA[];

void BSJobs_JobThread_Start(void* target, uint32_t a, uint32_t b, uint32_t c, uint32_t index);

void BSJobs_JobThread_ForEachThread(SetupBlock_141b51cb0* block)
{
    for (uint32_t i = 0; i < BSJobs_JobThread_uiNumJobThreads; ++i) {
        SetupEntry_141b51cb0* entry;
        if (i < *block->count) {
            entry = (*block->items) + i;
        } else {
            entry = BSJobs_DefaultThreadPropertiesA + i;
        }
        BSJobs_JobThread_Start(BSJobs_JobThread_ThreadA + (size_t)i * 0xa78, entry->a, entry->b, entry->c, i);
    }
}
}   // namespace f4m_141b51cb0

// @f4 0x141b51d90
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141b51da0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141b51da0

// @f4 0x141b51df0
// BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>::BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141b51e00 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor18ByteEntries_141b51e00(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x18);
    return fields;
}
}   // namespace f4m_141b51e00

// @f4 0x141b51e50
// BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141b51e60 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* BSTArray_ctor_2(BSTArray_1400a7ca0* self, uint32_t count)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, count, 4);
    return self;
}
}   // namespace f4m_141b51e60

// @f4 0x141b51eb0
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141b51ec0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_141b51ec0
{
    void* value;
};

// BSTArray<PointerEntry_141b51ec0, BSTArrayHeapAllocator>
struct PointerEntryArray_141b51ec0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_141b51ec0* BSTArray_ctor_3(PointerEntryArray_141b51ec0* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry_141b51ec0));
    return array;
}
}   // namespace f4m_141b51ec0

// @f4 0x141b51f10
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b51f20 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_4(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141b51f20

// @f4 0x141b52040
// BSJobs::JobListLocal::JobListLocal   bsjobs.cpp:607
namespace f4m_141b52050 {
// Windows: makes an event object.  src: Windows SDK (kernel32)
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes, int bManualReset, int bInitialState,
    const char* lpName);

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString(const BSFixedString& arOther);
    const char* pData;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 0x141b10d50 (called by placeholder: BSTArray.h does not declare
// it)
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
    uint32_t itemSize);
// A dynamic array on the heap.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    explicit BSTArray(uint32_t auiReserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, auiReserve, sizeof(T));
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A value changed with atomic operations.  src: PC_PDB_2019 (class name)
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue() : value(0) {}
    T value;
};
// An event to wait on.  src: PC_PDB_2019 (class name and field)
class BSEventFlag {
public:
    BSEventFlag() : hEvent(CreateEventA(0, 0, 0, 0)) {}
    void* hEvent;
};

// The number of worker threads.  src: reasoned
extern uint32_t BSJobs_JobThread_uiNumJobThreads;

// The engine's jobs.  src: PC_PDB_2019 (namespace name)
namespace BSJobs {
    // A list of jobs run by the caller's threads.  src: PC_PDB_2019 (class name, field names and types)
    class JobListLocal {
    public:
        // One job.  src: PC_PDB_2019 (struct name); layout src: reasoned
        struct JobInstance {
            uint64_t pad00[3];
        };

        // src: PC_PDB_2019 (bound names)
        JobListLocal(const BSFixedString& arName, unsigned char aucPriority, unsigned int auiMaxThreads,
            unsigned int auiExtraJobs, unsigned int auiMaxJobs, BSEventFlag* apDoneFlag, bool abForceParallel);
        void Reset();

        BSTArray<JobInstance> JobA;                                 // +00
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountA;          // +18
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountAStatic;    // +30
        BSTArray<BSTAtomicValue<unsigned int> > StalledJobCountA;    // +48
        BSFixedString Name;                                          // +60
        BSEventFlag ThreadSignOffEvent;                              // +68
        BSTAtomicValue<__int64> lDoneGuards[4];                      // +70
        BSTAtomicValue<__int64> CurrentJob;                          // +90
        BSTAtomicValue<__int64> lNumThreadsSignedUp;                 // +98
        BSTAtomicValue<__int64> lVersion;                            // +A0
        BSTAtomicValue<__int64>* lpWaitForGuard;                     // +A8
        BSEventFlag* pEventFlag;                                     // +B0
        unsigned int NumSyncs;                                       // +B8
        unsigned int LastSignalJob;                                  // +BC
        unsigned int CurrentDoneGuard;                               // +C0
        unsigned int UsedThreads;                                    // +C4
        unsigned int Flags;                                          // +C8
        unsigned char OverallPriority;                               // +CC
    };
}

// Reserves room for the jobs, makes the sign-off event and decides whether the list runs in parallel.
// src: PC_PDB_2019 0x141b52050
BSJobs::JobListLocal::JobListLocal(const BSFixedString& arName, unsigned char aucPriority, unsigned int auiMaxThreads,
    unsigned int auiExtraJobs, unsigned int auiMaxJobs, BSEventFlag* apDoneFlag, bool abForceParallel) :
    JobA(auiMaxJobs * 2 + 1 + auiExtraJobs), SignalJobCountA(auiMaxJobs + 1), StalledJobCountA(auiMaxJobs + 1),
    Name(arName), lpWaitForGuard(0), pEventFlag(apDoneFlag), NumSyncs(0), LastSignalJob(0), CurrentDoneGuard(0),
    UsedThreads(auiMaxThreads < 32 ? auiMaxThreads : 32), Flags(0), OverallPriority(aucPriority)
{
    if (BSJobs_JobThread_uiNumJobThreads > 6 && (abForceParallel || UsedThreads > 6))
        Flags = 0x40;
    else
        Flags = 0;
    Reset();
}
}   // namespace f4m_141b52050

// @f4 0x141b52220
// BSJobs::JobThread::JobThread   bsjobs.cpp:1458
namespace f4m_141b52230 {
class BSCriticalSection { public: CRITICAL_SECTION cs; };
class BSThread {
public:
    BSThread();
    virtual ~BSThread();
    BSCriticalSection CriticalSection;
    void* m_ThreadHandle;
    void* m_ParentHandle;
    unsigned int m_ThreadID, m_ParentID;
    volatile bool bThreadIsActive;
};
class BSSemaphore;
namespace BSJobs {
class JobListLocal;
struct ThreadJobListState {
    JobListLocal* pJobList;
    int Version;
    unsigned int SignalIndex, LastJobIndex, NextJobIndex;
    bool bSingleThreaded;
    unsigned char Priority;
    ThreadJobListState() : pJobList(0), Version(-1), SignalIndex(0), LastJobIndex(0), NextJobIndex(0), bSingleThreaded(false), Priority(0) {}
};
class JobThread : public BSThread {
public:
    JobThread();
    virtual ~JobThread();
    struct SubmitRingBuffer;
    ThreadJobListState StateA[64];
    unsigned int LinkA[64][2];
    BSSemaphore* pSemaphore;
    SubmitRingBuffer* pRingBuffer;
    uint64_t NextRingFetch;
    unsigned int NextAvailStateIndex, ActiveStateList, ThreadNum;
    volatile bool bShutDown;
};
// src: PC_PDB_2019 0x141b52230
JobThread::JobThread()
    : pSemaphore(0), pRingBuffer(0), NextRingFetch(0), NextAvailStateIndex(0), ActiveStateList(~0u), ThreadNum(0), bShutDown(false)
{
    for (unsigned int index = 0; index < 63; ++index) {
        LinkA[index][0] = index + 1;
        LinkA[index][1] = ~0u;
    }
    LinkA[63][0] = LinkA[63][1] = ~0u;
}
}
}   // namespace f4m_141b52230

// @f4 0x141b523d0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::~BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b523e0 {
struct BSJobs_JobList;  // BSJobs::JobList
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator>
struct BSJobs_JobListPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSJobs_JobListPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b523e0

// @f4 0x141b52410
// BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>::~BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b52420 {
struct BSJobs_JobListLocal_JobInstance;  // BSJobs::JobListLocal::JobInstance
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>
struct BSJobs_JobListLocal_JobInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSJobs_JobListLocal_JobInstanceArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b52420

// @f4 0x141b52450
// BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b52460 {
struct BSTAtomicValueUint;  // BSTAtomicValue<uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTAtomicValue<uint>, BSTArrayHeapAllocator>
struct BSTAtomicValueUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTAtomicValueUintArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b52460

// @f4 0x141b52490
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::~BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b524a0 {
struct BSTAtomicValueInt64;  // BSTAtomicValue<__int64>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>
struct BSTAtomicValueInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTAtomicValueInt64Array::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b524a0

// @f4 0x141b52530
// BSJobs::JobListLocal::~JobListLocal   bsjobs.cpp:626
namespace f4m_141b52540 {
typedef void (*Callback)(void);
typedef void (*Callback2)(__int64, int, int);
typedef void (*Callback3)(__int64);
extern __int64 imp_WaitForSingleObjectEx;
extern __int64 imp_SwitchToThread;
extern __int64 imp_CloseHandle;
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);
void BSFixedString_dtor(__int64);
void BSJobs_JobListLocal_Reset(__int64);

void BSJobs_JobListLocal_dtor(__int64 obj, int value)
{
    unsigned int value2;
    unsigned int value3;
    __int64 ptr;
    value2 = (unsigned int)*(int*)((char*)obj + 0xc8) >> 1;
    if (((unsigned char)~(unsigned char)(unsigned int)(unsigned char)value2 & 1) != 0) {
        if ((unsigned int)*(int*)((char*)obj + 0x10) > 0) {
            if (((unsigned char)value2 & 1) != 0) goto done;
            if (*(int*)((char*)obj + 0x28) == 0) goto done;
            again:
            value3 = *(int*)((char*)obj + 0x28);
            if (value3 == 0) {
                ptr = 0;
            } else {
                ptr = *(__int64*)((char*)obj + 0x18) + ((__int64)(value3 + -1) << 3);
            }
            if (*(__int64*)ptr > 0) {
                ((Callback)imp_SwitchToThread)();
                goto again;
            }
            _InterlockedIncrement64((__int64*)((char*)obj + 0xa0));
            if (*(__int64*)((char*)obj + 0x98) > 0) {
                do {
                    ((Callback2)imp_WaitForSingleObjectEx)(*(__int64*)((char*)obj + 0x68), (int)(value | (unsigned int)-1), 0);
                } while (*(__int64*)((char*)obj + 0x98) > 0);
            }
            BSJobs_JobListLocal_Reset(obj);
        }
        *(int*)((char*)obj + 0xc8) |= 2;
    }
    done:
    ((Callback3)imp_CloseHandle)(*(__int64*)((char*)obj + 0x68));
    BSFixedString_dtor(obj + 96);
    if (*(__int64*)((char*)obj + 0x48) != 0) {
        BSTArrayHeapAllocator_Deallocate(obj + 72);
        *(int*)((char*)obj + 0x58) = 0;
    }
    BSTArrayBase_dtor(obj + 88);
    BSTArrayHeapAllocator_dtor(obj + 72);
    if (*(__int64*)((char*)obj + 0x30) != 0) {
        BSTArrayHeapAllocator_Deallocate(obj + 48);
        *(int*)((char*)obj + 0x40) = 0;
    }
    BSTArrayBase_dtor(obj + 64);
    BSTArrayHeapAllocator_dtor(obj + 48);
    if (*(__int64*)((char*)obj + 0x18) != 0) {
        BSTArrayHeapAllocator_Deallocate(obj + 24);
        *(int*)((char*)obj + 0x28) = 0;
    }
    BSTArrayBase_dtor(obj + 40);
    BSTArrayHeapAllocator_dtor(obj + 24);
    if (*(__int64*)obj != 0) {
        BSTArrayHeapAllocator_Deallocate(obj);
        *(int*)((char*)obj + 0x10) = 0;
    }
    BSTArrayBase_dtor(obj + 16);
    BSTArrayHeapAllocator_dtor(obj);
}
}   // namespace f4m_141b52540

// @f4 0x141b52820
// BSJobs::ThreadJobListState::`default constructor closure'
namespace f4m_141b52830 {
struct Entry_141b52830 { uint64_t first; int index; unsigned values[3]; unsigned short flags; };

void BSJobs_ThreadJobListState_default_constructor_closure(Entry_141b52830* self)
{
    self->index = -1;
    self->first = 0;
    self->values[2] = self->values[1] = self->values[0] = 0;
    self->flags = 0;
}
}   // namespace f4m_141b52830

// @f4 0x141b52840
// BSJobs::JobListLocal::`scalar deleting destructor'
namespace f4m_141b52850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSJobs_JobListLocal_dtor(void*, int);

void* BSJobs_JobListLocal_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSJobs_JobListLocal_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b52850

// @f4 0x141b528a0
// BSJobs::JobThread::`scalar deleting destructor'
namespace f4m_141b528b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSJobs {
    class JobThread;
}

void BSThread_dtor(BSJobs::JobThread* object);  // BSJobs::JobThread's destructor

// src: RTTI (slot 0 of BSJobs::JobThread's vtable, .?AVJobThread@BSJobs@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSJobs::JobThread* object, unsigned int flags)
{
    BSThread_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b528b0

// @f4 0x141b52900
// BSJobs::JobThread::ActivateNextAvail   bsjobs.cpp:1697
namespace f4m_141b52910 {
struct FreeListEntry_141b52910 {
    uint32_t next;
    uint32_t prev;
};

struct FreeList_141b52910 {
    uint8_t unk00[0x850];
    FreeListEntry_141b52910 entries[0x43];
    uint32_t head;
    uint32_t tail;
};

uint32_t BSJobs_JobThread_ActivateNextAvail(FreeList_141b52910* list)
{
    uint32_t index = list->head;
    uint32_t next = list->entries[index].next;
    list->head = next;

    if (list->tail == 0xFFFFFFFF) {
        list->entries[index].prev = index;
        list->entries[index].next = index;
        list->tail = index;
        return index;
    }

    uint32_t tailPrev = list->entries[list->tail].prev;
    list->entries[index].next = list->tail;
    list->entries[index].prev = tailPrev;
    list->entries[tailPrev].next = index;
    list->entries[list->tail].prev = index;
    return index;
}
}   // namespace f4m_141b52910

// @f4 0x141b52970
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b52980 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_3(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b52980

// @f4 0x141b529d0
// BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141b529e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_4();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add_4()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141b529e0

// @f4 0x141b52a10
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b52a20 {
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155

extern const unsigned char DAT_142c4a948[]; // allocator functor vftable

// BSTAtomicValue<__int64>  // src: PDB 1.10.155
struct AtomicValue {
    int64_t Value;
};

// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AtomicValueArray {
    AtomicValue* buffer;      // +0x00 pBuffer
    unsigned int allocSize;   // +0x08 iAllocSize
    unsigned int pad;         // +0x0c
    BSTArrayBase base;        // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor {
    const void* vftable;
    AtomicValueArray* owner;
};

unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* base, HeapAllocatorFunctor* functor, unsigned int allocSize, unsigned int elemSize); // src: PDB 1.10.155

unsigned int BSTArray_Add_5(AtomicValueArray* array, const AtomicValue* value) // src: PDB 1.10.155
{
    HeapAllocatorFunctor functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = array;
    unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        AtomicValue* dest = &array->buffer[index];
        if (dest != nullptr)
            dest->Value = value->Value;
    }
    return index;
}
}   // namespace f4m_141b52a20

// @f4 0x141b52a70
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_141b52a80 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_6(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_141b52a80

// @f4 0x141b52ae0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b52af0 {
struct BSJobs_JobList;  // BSJobs::JobList

// BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator>
struct BSJobs_JobListPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSJobs_JobListPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSJobs_JobList*));
}
}   // namespace f4m_141b52af0

// @f4 0x141b52b20
// BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b52b30 {
struct BSJobs_JobListLocal_JobInstance;  // BSJobs::JobListLocal::JobInstance

// BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>
struct BSJobs_JobListLocal_JobInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSJobs_JobListLocal_JobInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSJobs::JobListLocal::JobInstance) */);
}
}   // namespace f4m_141b52b30

// @f4 0x141b52b60
// BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b52b70 {
struct BSTAtomicValueUint;  // BSTAtomicValue<uint>

// BSTArray<BSTAtomicValue<uint>, BSTArrayHeapAllocator>
struct BSTAtomicValueUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTAtomicValueUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSTAtomicValue<uint>) */);
}
}   // namespace f4m_141b52b70

// @f4 0x141b52ba0
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b52bb0 {
struct BSTAtomicValueInt64;  // BSTAtomicValue<__int64>

// BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>
struct BSTAtomicValueInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTAtomicValueInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTAtomicValue<__int64>) */);
}
}   // namespace f4m_141b52bb0

// @f4 0x141b52be0
// BSJobs::JobThread::SubmitRingBuffer::AdvanceCursor   bsjobs.cpp:1346
namespace f4m_141b52bf0 {
// src: PC_PDB_2019 BSTAtomicValue
template <class T>
class BSTAtomicValue
{
public:
    union
    {
        T Value;
        volatile long long Raw;
    };

    uint64_t CompareAndSwap(T aNewValue, T aExpectedValue)
    {
        return static_cast<uint64_t>(
            _InterlockedCompareExchange64(
                &Raw,
                static_cast<long long>(aNewValue),
                static_cast<long long>(aExpectedValue)));
    }
};

namespace BSJobs
{
    class JobThread
    {
    public:
        // src: PC_PDB_2019 BSJobs::JobThread::SubmitRingBuffer
        class SubmitRingBuffer
        {
        public:
            struct Desc
            {
                uint64_t unk00;
                uint64_t unk08;
                uint64_t unk10;
                uint32_t unk18;
                uint32_t uiState;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };

            Desc BufferA[256];
            BSTAtomicValue<volatile uint64_t> Cursor;
            uint64_t padCursor[7];
            volatile uint64_t Committed;
            uint64_t padCommitted[7];
            BSTAtomicValue<uint64_t> Claimed;

            void AdvanceCursor();
        };
    };

    // src: PC_PDB_2019 0x141b52bf0
    void JobThread::SubmitRingBuffer::AdvanceCursor()
    {
        uint64_t cursor = Cursor.Value;
        uint64_t committed = Committed;
        uint64_t old = cursor;
        uint64_t next = cursor + 1;
        while ((cursor & 0xff) != (committed & 0xff) && BufferA[cursor & 0xff].uiState == 0) {
            cursor = Cursor.CompareAndSwap(next, cursor);
            committed = Committed;
            if (cursor == old) {
                cursor = next;
            }
            old = cursor;
            next = cursor + 1;
        }
    }
}
}   // namespace f4m_141b52bf0

// @f4 0x141b52c60
// BSAtomicAdd   bscoremath_win32.inl:282
namespace f4m_141b52c70 {
int64_t BSAtomicAdd_f(int64_t* target, int64_t addend)
{
    return _InterlockedExchangeAdd64(target, addend);
}
}   // namespace f4m_141b52c70

// @f4 0x141b52c70
// BSAtomicCompareExchange   bscoremath_win32.inl:269
namespace f4m_141b52c80 {
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t BSAtomicCompareExchange_f(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}
}   // namespace f4m_141b52c80

// @f4 0x141b52c80
// BSAtomicDecrement   bscoremath_win32.inl:251
namespace f4m_141b52c90 {
// src: reasoned; atomically decrements the 64-bit counter and returns the new value. Name unknown.
long long BSAtomicDecrement_f(volatile long long* counter)
{
    return _InterlockedDecrement64(counter);
}
}   // namespace f4m_141b52c90

// @f4 0x141b52c90
// BSAtomicIncrement   bscoremath_win32.inl:247
namespace f4m_141b52ca0 {
// src: reasoned; atomically increments the 64-bit counter and returns the new value (a second copy). Name unknown.
long long BSAtomicIncrement_f(volatile long long* counter)
{
    return _InterlockedIncrement64(counter);
}
}   // namespace f4m_141b52ca0

// @f4 0x141b52ca0
// BSYield   bscoreutils_win32.inl:48
namespace f4m_141b52cb0 {
extern void (*imp_SwitchToThread)(void);

void BSYield_f(void)
{
    imp_SwitchToThread();
    return;
}
}   // namespace f4m_141b52cb0

// @f4 0x141b52cb0
// BSJobs::JobThread::SubmitRingBuffer::BufferAt   bsjobs.cpp:1332
namespace f4m_141b52cc0 {
// src: reasoned; a 64-byte entry
struct Entry_141b52cc0 {
    char data[0x40];
};

// src: reasoned; address of entry i (a byte index). Name unknown.
Entry_141b52cc0* JobThread_SubmitRingBuffer_BufferAt(Entry_141b52cc0* table, unsigned char i)
{
    return &table[i];
}
}   // namespace f4m_141b52cc0

// @f4 0x141b52cc0
// BSTAtomicValue<unsigned __int64 volatile >::CAS   bscoremath.h:166
namespace f4m_141b52cd0 {
__int64 BSTAtomicValue_CAS(volatile __int64* d, volatile __int64 cmp, volatile __int64 x) { return _InterlockedCompareExchange64(d, x, cmp); }
}   // namespace f4m_141b52cd0

// @f4 0x141b52ce0
// BSTAtomicValue<__int64>::CAS   bscoremath.h:166
namespace f4m_141b52cf0 {
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t BSTAtomicValue_CAS_2(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}
}   // namespace f4m_141b52cf0

// @f4 0x141b52cf0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b52d00 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct EntryArray
{
    ArrayStorage storage;
    uint32_t count;

    void BSTArray_Clear(bool releaseStorage);
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);

void EntryArray::BSTArray_Clear(bool releaseStorage)
{
    if (storage.entries)
    {
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
}
}   // namespace f4m_141b52d00

// @f4 0x141b52d20
// BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b52d30 {
struct BSJobs_JobListLocal_JobInstance;  // BSJobs::JobListLocal::JobInstance

// BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>
struct BSJobs_JobListLocal_JobInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSJobs_JobListLocal_JobInstanceArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b52d30

// @f4 0x141b52d50
// BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b52d60 {
struct BSTAtomicValueUint;  // BSTAtomicValue<uint>

// BSTArray<BSTAtomicValue<uint>, BSTArrayHeapAllocator>
struct BSTAtomicValueUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTAtomicValueUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b52d60

// @f4 0x141b52d80
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b52d90 {
struct BSTAtomicValueInt64;  // BSTAtomicValue<__int64>

// BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>
struct BSTAtomicValueInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTAtomicValueInt64Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b52d90

// @f4 0x141b52ea0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b52eb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141b52eb0

// @f4 0x141b52eb0
// BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b52ec0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141b52ec0

// @f4 0x141b52ec0
// BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b52ed0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_141b52ed0

// @f4 0x141b52ed0
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b52ee0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_141b52ee0

// @f4 0x141b52ee0
// BSJobs::JobListLocal::Free   bsjobs.cpp:828
namespace f4m_141b52ef0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BSJobs {
class JobListLocal;
class JobList {
public:
  JobListLocal *pLocal;
  void Wait();
};
class JobListLocal {
public:
  void Wait();
  bool IsFinished() const { return ((Flags >> 1) & 1) != 0; }
  static void Free(JobList *apJobList);

  char pad[200];
  unsigned int Flags;
  unsigned char OverallPriority;
};
inline void JobList::Wait() { if (pLocal) pLocal->Wait(); }
} // namespace BSJobs

struct JobListIterator {
  BSJobs::JobList **current;
  explicit JobListIterator(unsigned index);
  JobListIterator(const JobListIterator &rhs) : current(rhs.current) {}
  ~JobListIterator() {}
  JobListIterator &operator=(const JobListIterator &rhs) {
    if (this != &rhs)
      current = rhs.current;
    return *this;
  }
  bool operator!=(const JobListIterator &rhs) const { return current != rhs.current; }
};
extern long BSJobs_JobListLocal_RegisterLock;
struct JobListArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BSJobs::JobList **data() const { return static_cast<BSJobs::JobList **>(allocator.data); }
};
extern JobListArray BSJobs_JobListLocal_JobListA;
inline JobListIterator::JobListIterator(unsigned index) {
  current = !BSJobs_JobListLocal_JobListA.count.size ? 0 : BSJobs_JobListLocal_JobListA.data() + index;
}
enum VisitAction { StopVisit, ContinueVisit };
struct RemoveJobList {
  BSJobs::JobList *pJobList;
  VisitAction operator()(BSJobs::JobList *&apEntry, bool &remove) const {
    remove = apEntry == pJobList;
    return remove ? StopVisit : ContinueVisit;
  }
};

namespace BSJobs {
// src: PC_PDB_2019 0x141b52ef0
void JobListLocal::Free(JobList *apJobList) {
  if (apJobList) {
    bool bWait = !apJobList->pLocal->IsFinished();
    if (bWait)
      apJobList->Wait();
    unsigned spins = 0;
    while (_InterlockedCompareExchange(&BSJobs_JobListLocal_RegisterLock, 1, 0)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else
        Sleep(1);
    }
    _mm_mfence();
    RemoveJobList visit = {apJobList};
    VisitAction action = ContinueVisit;
    JobListIterator it(0);
    while (it != JobListIterator(BSJobs_JobListLocal_JobListA.count.size) && action == ContinueVisit) {
      bool remove;
      action = visit(*it.current, remove);
      if (remove) {
        unsigned index = static_cast<unsigned>(it.current - BSJobs_JobListLocal_JobListA.data());
        unsigned remaining = BSJobs_JobListLocal_JobListA.count.size - index - 1;
        unsigned moved = remaining < 1 ? remaining : 1;
        BSJobs_JobListLocal_JobListA.count.MoveItems(BSJobs_JobListLocal_JobListA.data(), index, BSJobs_JobListLocal_JobListA.count.size - moved, moved,
                                      sizeof(JobList *));
        --BSJobs_JobListLocal_JobListA.count.size;
        it = JobListIterator(index);
      } else {
        ++it.current;
      }
    }
    _mm_mfence();
    _InterlockedExchange(&BSJobs_JobListLocal_RegisterLock, 0);
  }
}
} // namespace BSJobs
}   // namespace f4m_141b52ef0

// @f4 0x141b53110
// BSJobs::JobThread::InitThreads   bsjobs.cpp:1617
namespace f4m_141b53120 {
struct Triple {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Slot {
    char data[0xa78];
};

extern Triple BSJobs_DefaultThreadPropertiesA[];
extern Slot BSJobs_JobThread_ThreadA[];
extern uint32_t BSJobs_JobThread_uiNumJobThreads;

void BSJobs_JobThread_Start(Slot* slot, uint32_t a, uint32_t b, uint32_t c, uint32_t index);

void BSJobs_JobThread_InitThreads(Triple* entries, uint32_t count, uint32_t total)
{
    BSJobs_JobThread_uiNumJobThreads = total;
    for (uint32_t i = 0; i < BSJobs_JobThread_uiNumJobThreads; i++) {
        const Triple* src = (i < count) ? &entries[i] : &BSJobs_DefaultThreadPropertiesA[i];
        BSJobs_JobThread_Start(&BSJobs_JobThread_ThreadA[i], src->a, src->b, src->c, i);
    }
}
}   // namespace f4m_141b53120

// @f4 0x141b531b0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141b531c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_141b531c0

// @f4 0x141b531f0
// BSTArray<BSJobs::JobListLocal::JobInstance,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141b53200 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_141b53200

// @f4 0x141b53230
// BSTArray<BSTAtomicValue<unsigned int>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141b53240 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_141b53240

// @f4 0x141b53270
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141b53280 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_4(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_141b53280

// @f4 0x141b532d0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b532e0 {
struct BSJobs_JobList;  // BSJobs::JobList

// BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator>
struct BSJobs_JobListPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSJobs_JobListPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSJobs_JobList*));
}
}   // namespace f4m_141b532e0

// @f4 0x141b53300
// BSJobs::JobThread::SubmitRingBuffer::Next   bsjobs.cpp:1410
namespace f4m_141b53310 {
void JobThread_SubmitRingBuffer_AdvanceCursor();

struct Desc
{
    uint8_t data[0x18];
    int count; // +0x18
    uint8_t remainder[0x24]; // +0x1c
};

struct SubmitRingBuffer
{
    Desc BufferA[256]; // +0x0
    uint64_t Cursor[8]; // +0x4000
    volatile uint64_t Committed; // +0x4040
    uint64_t Claimed; // +0x4080
};

Desc* JobThread_SubmitRingBuffer_Next(SubmitRingBuffer* this_, uint64_t* arLocalCursor)
{
    Desc* result = 0;
    JobThread_SubmitRingBuffer_AdvanceCursor();
    uint64_t committed = this_->Committed;
    while (*arLocalCursor != committed && result == 0)
    {
        uint64_t cursor = *arLocalCursor;
        if (this_->BufferA[(uint8_t)cursor].count > 0)
            result = &this_->BufferA[(uint8_t)cursor];
        else
            *arLocalCursor = cursor + 1;
        committed = this_->Committed;
    }
    return result;
}
}   // namespace f4m_141b53310

// @f4 0x141b53370
// BSJobs::JobListLocal::Nop   bsjobs.cpp:912
namespace f4m_141b53380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSJobs_JobListLocal_Nop()
{
}
}   // namespace f4m_141b53380

// @f4 0x141b53380
// BSJobs::JobThread::OnResubmit   bsjobs.cpp:1557
namespace f4m_141b53390 {
extern unsigned int BSJobs_JobThread_uiNumJobThreads;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, int lReleaseCount, int* lpPreviousCount);
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

struct BSSemaphore // src: PC_PDB_2019
{
    void* hSemaphore;
};

namespace BSJobs // src: PC_PDB_2019
{
    struct JobListLocal // src: PC_PDB_2019
    {
        BSTArray<void*, BSTArrayHeapAllocator> JobA;
        BSTArray<__int64, BSTArrayHeapAllocator> SignalJobCountA;
        BSTArray<__int64, BSTArrayHeapAllocator> SignalJobCountAStatic;
        BSTArray<unsigned int, BSTArrayHeapAllocator> StalledJobCountA;
        BSFixedString Name;
        void* hThreadSignOffEvent;
        __int64 lDoneGuards[4];
        __int64 CurrentJob;
        __int64 lNumThreadsSignedUp;
        __int64 lVersion;
        __int64* lpWaitForGuard;
        void* pEventFlag;
        unsigned int NumSyncs;
        unsigned int LastSignalJob;
        unsigned int CurrentDoneGuard;
        unsigned int UsedThreads;
        unsigned int Flags;
        unsigned __int8 OverallPriority;
    };

    struct ThreadJobListState // src: PC_PDB_2019
    {
        JobListLocal* pJobList;
        int Version;
        unsigned int SignalIndex;
        unsigned int LastJobIndex;
        unsigned int NextJobIndex;
        bool bSingleThreaded;
        unsigned __int8 Priority;
    };

    struct SubmitJobDesc // src: PC_PDB_2019
    {
        JobListLocal* pJobList;
        unsigned int JobIndexStart;
        unsigned int SignalIndexStart;
        int Version;
    };

    class JobThread // src: PC_PDB_2019
    {
    public:
        struct SubmitRingBuffer // src: PC_PDB_2019
        {
            // Q14: __declspec(noalias) mirrors interprocedural knowledge that TrySubmit does not modify caller aliases
            __declspec(noalias) bool TrySubmit(SubmitJobDesc const& arDesc, int aValue);
        };

        void OnResubmit(ThreadJobListState const& arState);

        void* vftable;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        ThreadJobListState StateA[64];
        unsigned int LinkA[64][2];
        BSSemaphore* pSemaphore;
        SubmitRingBuffer* pRingBuffer;
        unsigned __int64 NextRingFetch;
        unsigned int NextAvailStateIndex;
        unsigned int ActiveStateList;
        unsigned int ThreadNum;
        volatile bool bShutDown;
    };
}

// src: PC_PDB_2019 0x141b53390
void BSJobs::JobThread::OnResubmit(BSJobs::ThreadJobListState const& arState)
{
    BSJobs::SubmitJobDesc d;
    d.pJobList = arState.pJobList;
    d.JobIndexStart = arState.LastJobIndex;
    d.SignalIndexStart = arState.SignalIndex;
    d.Version = arState.Version;

    unsigned int value = static_cast<unsigned int*>(arState.pJobList->StalledJobCountA.data)[arState.SignalIndex - 1];
    // Q14: checking for any non-sign bit avoids CSE with the masked TrySubmit argument, matching test + btr
    if (value != 0u && value != 0x80000000u)
    {
        while (!this->pRingBuffer->TrySubmit(d, static_cast<int>(value & 0x7FFFFFFFu)))
        {
            ::ReleaseSemaphore(this->pSemaphore->hSemaphore, BSJobs_JobThread_uiNumJobThreads, nullptr);
            ::SwitchToThread();
            value = static_cast<unsigned int*>(arState.pJobList->StalledJobCountA.data)[arState.SignalIndex - 1];
        }
        ::ReleaseSemaphore(this->pSemaphore->hSemaphore, arState.pJobList->UsedThreads, nullptr);
    }
}
}   // namespace f4m_141b53390

// @f4 0x141b53460
// BSJobs::JobThread::OnSubmit   bsjobs.cpp:1512
namespace f4m_141b53470 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSTAtomicValue {
public:
    T value;
};

namespace BSStringPool { class Entry; }

class BSEventFlag {
public:
    void* hEvent;
};

namespace BSJobs {

class JobListLocal {
public:
    class JobInstance;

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

// Submit descriptor handed to the ring buffers (field names are guesses).
struct SubmitJobDesc {
    JobListLocal* pJobList;
    unsigned int uiUnknown08;   // meaning unknown, zero on first submit
    unsigned int uiUnknown0C;   // meaning unknown, zero on first submit
    unsigned int uiVersion;     // the list version at submit time (guess)
};

class JobThread {
public:
    class SubmitRingBuffer {
    public:
        bool TrySubmit(const SubmitJobDesc& arDesc, int aiCount);
    };

    static void OnSubmit(JobListLocal* apJobList);
};

}  // namespace BSJobs

// Thin wrapper around a Win32 semaphore (only the handle is known).
class BSSemaphore {
public:
    HANDLE hSemaphore;   // name is a guess
};

extern BSSemaphore BSJobs_JobThread_SecondaryNewWorkSema;                                  // semaphore of the 26-thread pool (guess)
extern BSJobs::JobThread::SubmitRingBuffer BSJobs_JobThread_SecondaryRingBuffer;     // ring buffer of that pool (guess)
extern BSSemaphore BSJobs_JobThread_PrimaryNewWorkSema;                                  // semaphore of the job threads
extern BSJobs::JobThread::SubmitRingBuffer BSJobs_JobThread_PrimaryRingBuffer;     // ring buffer of the job threads
extern unsigned int BSJobs_JobThread_uiNumJobThreads;                            // number of job threads

// src: PC_PDB_2019 0x141b53470
void BSJobs::JobThread::OnSubmit(BSJobs::JobListLocal* apJobList)
{
    unsigned int threads = apJobList->UsedThreads;
    SubmitJobDesc d = { apJobList, 0, 0, (unsigned int)apJobList->lVersion.value };

    bool bFlagBit6 = ((apJobList->Flags >> 6) & 1) != 0;
    if (bFlagBit6) {   // meaning of flag bit 6 unknown
        unsigned int count = threads < 26 ? threads : 26;
        _InterlockedExchangeAdd64(&apJobList->lNumThreadsSignedUp.value, count);
        while (!BSJobs_JobThread_SecondaryRingBuffer.TrySubmit(d, count)) {
            ReleaseSemaphore(BSJobs_JobThread_SecondaryNewWorkSema.hSemaphore, count, NULL);
            SwitchToThread();
        }
        ReleaseSemaphore(BSJobs_JobThread_SecondaryNewWorkSema.hSemaphore, count, NULL);
        threads -= count;
    }

    if (threads) {
        _InterlockedExchangeAdd64(&apJobList->lNumThreadsSignedUp.value, threads);
        while (!BSJobs_JobThread_PrimaryRingBuffer.TrySubmit(d, threads)) {
            ReleaseSemaphore(BSJobs_JobThread_PrimaryNewWorkSema.hSemaphore, BSJobs_JobThread_uiNumJobThreads, NULL);
            SwitchToThread();
        }
        ReleaseSemaphore(BSJobs_JobThread_PrimaryNewWorkSema.hSemaphore, threads, NULL);
    }
}
}   // namespace f4m_141b53470

// @f4 0x141b53740
// BSJobs::JobListLocal::Register   bsjobs.cpp:807
namespace f4m_141b53750 {
struct Object_141b53750 {
    void* unk00;                       
};

struct SourceObject_141b53750 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    uint64_t unk40;                    
    uint64_t unk48;                    
    uint64_t unk50;                    
    uint64_t unk58;                    
    Object_141b53750 name;      
};

struct Record_141b53750 {
    SourceObject_141b53750* unk00;     
};

void BSFixedString_ctor(Object_141b53750* str, const char* text);
void BSFixedString_ctor_2(Object_141b53750* dest, const Object_141b53750* src);
void BSFixedString_dtor(Object_141b53750* str);
void BSTArray_ForEach(BSTArrayHeapAllocator* allocator, const Object_141b53750* name);
void atexit_f(const char* id);

extern Object_141b53750 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty;
extern BSTArrayHeapAllocator BSJobs_JobListLocal_JobListA;
extern uint32_t DAT_145be80b8;
extern BSTArrayBase DAT_145be80c0;
extern uint32_t BSJobs_JobListLocal_RegisterLock;

void BSJobs_JobListLocal_Register(Record_141b53750* record)
{
    SourceObject_141b53750* object = record->unk00;
    Object_141b53750* name;
    if (object != nullptr)
    {
        name = &object->name;
    }
    else
    {
        uint32_t flags = DAT_1458d4178;
        name = &DAT_1458d4170;
        if ((flags & 1) == 0)
        {
            DAT_1458d4178 = flags | 1;
            BSFixedString_ctor(name, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
    }

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&BSJobs_JobListLocal_RegisterLock, 1, 0) != 0)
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
    _mm_mfence();

    Object_141b53750 local;
    BSFixedString_ctor_2(&local, name);
    BSTArray_ForEach(&BSJobs_JobListLocal_JobListA, &local);
    BSFixedString_dtor(&local);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&BSJobs_JobListLocal_JobListA);
    uint32_t index = DAT_145be80c0.AddUninitialized(functor, DAT_145be80b8, 8);
    if (index != 0xFFFFFFFF)
    {
        void** slot = (void**)BSJobs_JobListLocal_JobListA.data + index;
        if (slot != nullptr)
            *slot = record;
    }

    _mm_mfence();
    _InterlockedExchange((long*)&BSJobs_JobListLocal_RegisterLock, 0);
}
}   // namespace f4m_141b53750

// @f4 0x141b53870
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141b53880 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141b53880

// @f4 0x141b538d0
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_141b538e0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141b538e0

// @f4 0x141b53970
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141b53980 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141b53980

// @f4 0x141b53a00
// BSTArray<BSJobs::JobList *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141b53a10 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b53a10

// @f4 0x141b53aa0
// BSJobs::JobListLocal::Reset   bsjobs.cpp:648
namespace f4m_141b53ab0 {
template <class T>
class BSTAtomicValue
{
public:
    BSTAtomicValue& operator=(T aValue) { Value = aValue; return *this; }

    T Value;
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDest) const;

    T* QData() { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : QData()); }
    iterator end() { return iterator(size == 0 ? 0 : QData() + size); }

    void clear()
    {
        if (this->data)
            size = 0;
    }
};

namespace BSJobs
{
    class JobListLocal
    {
    public:
        void Reset();

        BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> PendingA;      // +00
        BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> Remaining;     // +18
        BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> Initial;       // +30
        BSTArray<BSTAtomicValue<int>, BSTArrayHeapAllocator> Counters;          // +48
        char pad60[0x68 - 0x60];
        HANDLE hDoneEvent;                                                      // +68
        char pad70[0xa8 - 0x70];
        void* pUnkA8;                                                           // +A8
        char padB0[0xb8 - 0xb0];
        void* pUnkB8;                                                           // +B8
        unsigned int uiUnkC0;                                                   // +C0
        char padC4[0xc8 - 0xc4];
        volatile unsigned int uiFlags;                                                   // +C8
    };
}

// src: PC_PDB_2019 0x141b53ab0
void BSJobs::JobListLocal::Reset()
{
    if ((bool)((uiFlags >> 4) & 1))
    {
        Initial.CopyTo(Remaining);
        for (BSTArray<BSTAtomicValue<int>, BSTArrayHeapAllocator>::iterator it = Counters.begin(), itEnd = Counters.end(); it != itEnd; ++it)
            *it = 0;
    }
    else
    {
        PendingA.clear();
        Remaining.clear();
        Counters.clear();
        uiFlags &= ~8u;
        pUnkA8 = 0;
        pUnkB8 = 0;
    }
    ResetEvent(hDoneEvent);
    uiUnkC0 = 0;
    uiFlags = (uiFlags & ~4u) | 3;
}
}   // namespace f4m_141b53ab0

// @f4 0x141b53b80
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141b53b90 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_141b53b90

// @f4 0x141b53c50
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141b53c60 {
struct Array_141b53c60 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_141b53c60(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_141b53c60::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange_141b53c60(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_141b53c60(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_141b53c60

// @f4 0x141b53da0
// BSJobs::JobThread::ShutDown   bsjobs.cpp:1632
namespace f4m_141b53db0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, int, int*);

extern void* BSJobs_JobThread_PrimaryNewWorkSema;
extern void* BSJobs_JobThread_SecondaryNewWorkSema;
extern unsigned int BSJobs_JobThread_uiNumJobThreads;

struct JobThread
{
    unsigned char data[0xa74]; // +0x0
    volatile bool bShutDown; // +0xa74
    unsigned char tail[3]; // +0xa75

    void ShutDown()
    {
        if (!bShutDown)
            bShutDown = true;
    }
};
extern JobThread BSJobs_JobThread_ThreadA[];

struct Flag
{
    volatile uint8_t value; // +0x0
};

void BSJobs_JobThread_ShutDown(void)
{
    ReleaseSemaphore(BSJobs_JobThread_PrimaryNewWorkSema, 6, 0);
    ReleaseSemaphore(BSJobs_JobThread_SecondaryNewWorkSema, 0x1a, 0);
    Flag flag;
    unsigned int i = 0;
    flag.value = (uint8_t)i;
    for (; i < BSJobs_JobThread_uiNumJobThreads; ++i)
        BSJobs_JobThread_ThreadA[i].ShutDown();
}
}   // namespace f4m_141b53db0

// @f4 0x141b53e10
// BSJobs::JobThread::Start   bsjobs.cpp:1478
namespace f4m_141b53e20 {
extern "C" int BSsprintf(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSThread_Initialize(void* self, uint32_t a, const char* name);
extern "C" void BSThread_SetThreadPriority(void* self, uint32_t a);
extern "C" void* BSJobs_pInitCallback;
extern "C" uint8_t DAT_142e0f6d8[];
extern "C" uint8_t BSJobs_JobThread_SecondaryRingBuffer[];
extern "C" uint8_t BSJobs_JobThread_SecondaryNewWorkSema[];
extern "C" uint8_t BSJobs_JobThread_PrimaryRingBuffer[];
extern "C" uint8_t BSJobs_JobThread_PrimaryNewWorkSema[];

struct Cls_141b53e20 {
    uint8_t unk00[0xa50];
    void* unk_a50;
    void* unk_a58;
    uint8_t unk_a60[0x10];
    uint32_t unk_a70;
};

extern "C" void BSJobs_JobThread_Start(Cls_141b53e20* self, uint32_t a, uint32_t b, uint32_t c, uint32_t index)
{
    char buffer[0x20];
    self->unk_a70 = index;
    BSsprintf(buffer, 0x20, reinterpret_cast<const char*>(DAT_142e0f6d8), index);
    void* fn = BSJobs_pInitCallback;
    if (fn != nullptr) {
        reinterpret_cast<void(*)(Cls_141b53e20*, uint32_t)>(fn)(self, index);
    }
    if (index >= 6) {
        self->unk_a58 = BSJobs_JobThread_SecondaryRingBuffer;
        self->unk_a50 = BSJobs_JobThread_SecondaryNewWorkSema;
    } else {
        self->unk_a58 = BSJobs_JobThread_PrimaryRingBuffer;
        self->unk_a50 = BSJobs_JobThread_PrimaryNewWorkSema;
    }
    BSThread_Initialize(self, a, buffer);
    BSThread_SetThreadPriority(self, c);
}
}   // namespace f4m_141b53e20

// @f4 0x141b53fd0
// BSJobs::JobThread::SubmitRingBuffer::TrySubmit   bsjobs.cpp:1371
namespace f4m_141b53fe0 {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

template <class T>
struct BSTAtomicValue
{
    T Value;

    T CompareAndSwap(T aNewValue, T aExpected)
    {
        return static_cast<T>(_InterlockedCompareExchange64(
            reinterpret_cast<__int64*>(&Value),
            static_cast<__int64>(aNewValue),
            static_cast<__int64>(aExpected)));
    }
};

namespace BSJobs
{
    class JobListLocal;

    struct SubmitJobDesc
    {
        JobListLocal* pJobList;
        unsigned int JobIndexStart;
        unsigned int SignalIndexStart;
        int Version;
    };

    class JobThread
    {
    public:
        class SubmitRingBuffer
        {
        public:
            struct __declspec(align(64)) Desc
            {
                Desc() {}
                Desc(const SubmitJobDesc& arDesc, int aToConsume)
                {
                    JobDesc = arDesc;
                    ToConsume.Value = aToConsume;
                    ToComplete.Value = aToConsume;
                }
                Desc& operator=(const Desc& arRhs)
                {
                    JobDesc = arRhs.JobDesc;
                    ToConsume.Value = arRhs.ToConsume.Value;
                    ToComplete.Value = arRhs.ToComplete.Value;
                    return *this;
                }
                SubmitJobDesc JobDesc;
                BSTAtomicValue<int> ToConsume;
                BSTAtomicValue<int> ToComplete;
            };

            void AdvanceCursor();
            bool TrySubmit(const SubmitJobDesc& arDesc, int aToConsume);

            Desc BufferA[256];
            __declspec(align(64)) BSTAtomicValue<volatile unsigned __int64> Cursor;
            __declspec(align(64)) volatile unsigned __int64 Committed;
            __declspec(align(64)) BSTAtomicValue<unsigned __int64> Claimed;
        };
    };
}

// src: PC_PDB_2019 0x141b53fe0
bool BSJobs::JobThread::SubmitRingBuffer::TrySubmit(const SubmitJobDesc& arDesc, int aToConsume)
{
    AdvanceCursor();
    unsigned __int64 claimed = Claimed.Value;
    unsigned __int64 cursor = Cursor.Value;
    unsigned __int64 next = claimed + 1;
    bool bSubmitted = false;
    unsigned __int64 expected = claimed;
    while (!bSubmitted && static_cast<unsigned char>(cursor ^ next) != 0)
    {
        claimed = Claimed.CompareAndSwap(next, claimed);
        bSubmitted = (claimed == expected);
        if (bSubmitted)
        {
            Desc desc(arDesc, aToConsume);
            BufferA[expected & 0xFF] = desc;
            _mm_mfence();
            while (Committed != expected)
            {
                SwitchToThread();
            }
            Committed = next;
        }
        else
        {
            SwitchToThread();
            AdvanceCursor();
        }
        cursor = Cursor.Value;
        expected = claimed;
        next = claimed + 1;
    }
    return bSubmitted;
}
}   // namespace f4m_141b53fe0

// @f4 0x142aee0a0
// `dynamic initializer for 'BSJobs::JobListLocal::JobListA''   bsjobs.cpp:950
namespace f4m_142aee0b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char BSJobs_JobListLocal_JobListA[];
extern unsigned char DAT_145be80c0[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_JobListA();

void init_JobListA()
{
    BSTArrayHeapAllocator_ctor(BSJobs_JobListLocal_JobListA);
    BSTArrayBase_ctor(DAT_145be80c0);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = BSJobs_JobListLocal_JobListA;
        BSTArrayBase_InitialReserve(DAT_145be80c0, &tmp, 8 + 0x38, 8);
    }
    atexit_f(destroy_JobListA);
}
}   // namespace f4m_142aee0b0

// @f4 0x142aee100
// `dynamic initializer for 'BSJobs::JobThread::PrimaryNewWorkSema''   bsjobs.cpp:1765
namespace f4m_142aee110 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


int atexit_f(void* destructor);

extern unsigned char destroy_PrimaryNewWorkSema[];
extern HANDLE BSJobs_JobThread_PrimaryNewWorkSema;

void init_PrimaryNewWorkSema()
{
    BSJobs_JobThread_PrimaryNewWorkSema = CreateSemaphoreA(NULL, 0, 0x40000000, NULL);
    atexit_f(destroy_PrimaryNewWorkSema);
}
}   // namespace f4m_142aee110

// @f4 0x142aee130
// `dynamic initializer for 'BSJobs::JobThread::PrimaryRingBuffer''   bsjobs.cpp:1766
namespace f4m_142aee140 {
// src: PC_PDB_2019 0x142aee140
// Dynamic initializer of BSJobs::JobThread::PrimaryRingBuffer (BSSystem/BSJobs.cpp).

namespace BSJobs
{
    template <class T>
    struct BSTAtomicValue
    {
        T Value;

        T operator=(T arValue)
        {
            Value = arValue;
            return Value;
        }
    };

    struct SubmitJobDesc
    {
        void* pJobList;                // +0x00
        unsigned int JobIndexStart;    // +0x08
        unsigned int SignalIndexStart; // +0x0c
        int Version;                   // +0x10
    };

    __declspec(align(64)) struct SubmitRingBuffer
    {
        __declspec(align(64)) struct Desc : SubmitJobDesc
        {
            BSTAtomicValue<int> ToConsume;       // +0x18
            BSTAtomicValue<int> ToConsumeCommit; // +0x1c
        };

        Desc BufferA[256];                                    // +0x0000
        BSTAtomicValue<volatile unsigned __int64> Cursor;     // +0x4000
        __declspec(align(64)) volatile unsigned __int64 Committed; // +0x4040
        __declspec(align(64)) volatile unsigned __int64 Claimed;   // +0x4080
    };
}

extern BSJobs::SubmitRingBuffer BSJobs_JobThread_PrimaryRingBuffer;

__int64 atexit_f(void (*apCallback)(void));
void destroy_PrimaryRingBuffer();

__int64 init_PrimaryRingBuffer()
{
    BSJobs::SubmitRingBuffer::Desc* pDesc = BSJobs_JobThread_PrimaryRingBuffer.BufferA;

    for (int i = 255; i >= 0; --i)
    {
        pDesc->pJobList = nullptr;
        pDesc->JobIndexStart = 0;
        pDesc->SignalIndexStart = 0;
        pDesc->Version = -1;
        pDesc->ToConsume = 0;
        pDesc->ToConsumeCommit = 0;
        ++pDesc;
    }

    BSJobs_JobThread_PrimaryRingBuffer.Cursor = 0;
    BSJobs_JobThread_PrimaryRingBuffer.Committed = 0;
    BSJobs_JobThread_PrimaryRingBuffer.Claimed = 0;

    return atexit_f(destroy_PrimaryRingBuffer);
}
}   // namespace f4m_142aee140

// @f4 0x142aee190
// `dynamic initializer for 'BSJobs::JobListLocal::RegisterLock''   bsjobs.cpp:951
namespace f4m_142aee1a0 {
void destroy_RegisterLock();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_RegisterLock()
{
    atexit_f(destroy_RegisterLock);
}
}   // namespace f4m_142aee1a0

// @f4 0x142aee1a0
// `dynamic initializer for 'BSJobs::JobThread::SecondaryNewWorkSema''   bsjobs.cpp:1768
namespace f4m_142aee1b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


int atexit_f(void* destructor);

extern unsigned char destroy_SecondaryNewWorkSema[];
extern HANDLE BSJobs_JobThread_SecondaryNewWorkSema;

void init_SecondaryNewWorkSema()
{
    BSJobs_JobThread_SecondaryNewWorkSema = CreateSemaphoreA(NULL, 0, 0x40000000, NULL);
    atexit_f(destroy_SecondaryNewWorkSema);
}
}   // namespace f4m_142aee1b0

// @f4 0x142aee1d0
// `dynamic initializer for 'BSJobs::JobThread::SecondaryRingBuffer''   bsjobs.cpp:1769
namespace f4m_142aee1e0 {
namespace BSJobs
{
    template <class T>
    struct BSTAtomicValue
    {
        T Value;
        T operator=(T arValue)
        {
            Value = arValue;
            return Value;
        }
    };

    struct SubmitJobDesc
    {
        void* pJobList;
        unsigned int JobIndexStart;
        unsigned int SignalIndexStart;
        int Version;
    };

    __declspec(align(64)) struct SubmitRingBuffer
    {
        __declspec(align(64)) struct Desc : SubmitJobDesc
        {
            BSTAtomicValue<int> ToConsume;
            BSTAtomicValue<int> ToConsumeCommit;
        };

        Desc BufferA[256];
        BSTAtomicValue<volatile unsigned __int64> Cursor;
        __declspec(align(64)) volatile unsigned __int64 Committed;
        __declspec(align(64)) volatile unsigned __int64 Claimed;
    };
}

extern BSJobs::SubmitRingBuffer BSJobs_JobThread_SecondaryRingBuffer;

__int64 atexit_f(void (*apCallback)(void));
void destroy_SecondaryRingBuffer();

__int64 init_SecondaryRingBuffer()
{
    BSJobs::SubmitRingBuffer::Desc* pDesc = BSJobs_JobThread_SecondaryRingBuffer.BufferA;

    for (int i = 255; i >= 0; --i)
    {
        pDesc->pJobList = nullptr;
        pDesc->JobIndexStart = 0;
        pDesc->SignalIndexStart = 0;
        pDesc->Version = -1;
        pDesc->ToConsume = 0;
        pDesc->ToConsumeCommit = 0;
        ++pDesc;
    }

    BSJobs_JobThread_SecondaryRingBuffer.Cursor = 0;
    BSJobs_JobThread_SecondaryRingBuffer.Committed = 0;
    BSJobs_JobThread_SecondaryRingBuffer.Claimed = 0;

    return atexit_f(destroy_SecondaryRingBuffer);
}
}   // namespace f4m_142aee1e0

// @f4 0x142aee320
// BSJobs::`dynamic initializer for 'DefaultThreadPropertiesA''   bsjobs.cpp:109
namespace f4m_142aee330 {
extern int BSJobs_DefaultThreadStackSize;
extern int BSJobs_DefaultThreadPropertiesA;
extern int DAT_143846b8c;
extern int DAT_143846b98;
extern int DAT_143846ba4;
extern int DAT_143846bb0;
extern int DAT_143846bbc;

int BSJobs_init_DefaultThreadPropertiesA()
{
    BSJobs_DefaultThreadPropertiesA = BSJobs_DefaultThreadStackSize;
    DAT_143846b8c = BSJobs_DefaultThreadStackSize;
    DAT_143846b98 = BSJobs_DefaultThreadStackSize;
    DAT_143846ba4 = BSJobs_DefaultThreadStackSize;
    DAT_143846bb0 = BSJobs_DefaultThreadStackSize;
    DAT_143846bbc = BSJobs_DefaultThreadStackSize;
    return BSJobs_DefaultThreadStackSize;
}
}   // namespace f4m_142aee330

// @f4 0x142bfdd70
// `dynamic atexit destructor for 'BSJobs::JobListLocal::JobListA''
namespace f4m_142bfdd80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSJobs_JobListLocal_JobListA;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_JobListA()
{
    if (BSJobs_JobListLocal_JobListA.heap.data) {
        BSTArray_DestructItems(&BSJobs_JobListLocal_JobListA, 0, BSJobs_JobListLocal_JobListA.base.size);
        BSJobs_JobListLocal_JobListA.heap.Deallocate();
        BSJobs_JobListLocal_JobListA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSJobs_JobListLocal_JobListA.base);
    BSTArrayHeapAllocator_dtor(&BSJobs_JobListLocal_JobListA.heap);
}
}   // namespace f4m_142bfdd80

// @f4 0x142bfddd0
// `dynamic atexit destructor for 'BSJobs::JobThread::PrimaryNewWorkSema''
namespace f4m_142bfdde0 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* BSJobs_JobThread_PrimaryNewWorkSema;

void destroy_PrimaryNewWorkSema_2()
{
    CloseHandle(BSJobs_JobThread_PrimaryNewWorkSema);
}
}   // namespace f4m_142bfdde0

// @f4 0x142bfdde0
// `dynamic atexit destructor for 'BSJobs::JobThread::PrimaryRingBuffer''
namespace f4m_142bfddf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_PrimaryRingBuffer()
{
}
}   // namespace f4m_142bfddf0

// @f4 0x142bfddf0
// `dynamic atexit destructor for 'BSJobs::JobListLocal::RegisterLock''
namespace f4m_142bfde00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_RegisterLock()
{
}
}   // namespace f4m_142bfde00

// @f4 0x142bfde00
// `dynamic atexit destructor for 'BSJobs::JobThread::SecondaryNewWorkSema''
namespace f4m_142bfde10 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* BSJobs_JobThread_SecondaryNewWorkSema;

void destroy_SecondaryNewWorkSema_2()
{
    CloseHandle(BSJobs_JobThread_SecondaryNewWorkSema);
}
}   // namespace f4m_142bfde10

// @f4 0x142bfde10
// `dynamic atexit destructor for 'BSJobs::JobThread::SecondaryRingBuffer''
namespace f4m_142bfde20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_SecondaryRingBuffer()
{
}
}   // namespace f4m_142bfde20

// @f4 0x142bfde20
// `dynamic atexit destructor for 'BSJobs::JobThread::ThreadA''
namespace f4m_142bfde30 {
struct Element_142bfde30 {
    char data[0xa78];
};
extern Element_142bfde30 BSJobs_JobThread_ThreadA[32];
void BSThread_dtor(Element_142bfde30* element);  // destroys one element

// Destroys the 32 elements of the global array at 0x145be80d0 at exit, last first.
void destroy_ThreadA()
{
    Element_142bfde30* element = BSJobs_JobThread_ThreadA + 32;
    int count = 31;
    do {
        --element;
        BSThread_dtor(element);
    } while (--count >= 0);
}
}   // namespace f4m_142bfde30
