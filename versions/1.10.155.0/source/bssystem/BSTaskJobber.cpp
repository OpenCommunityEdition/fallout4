#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <memory>

// @f4 0x141b60b00
// BSTaskJobber::Task::Task   bstaskjobber.cpp:26
namespace f4m_141b60b10 {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7Task@BSTaskJobber@@6B@. Explicit ABI storage view.
extern const unsigned char DAT_142e10460[];
struct Fields {void* first;void* second;};
namespace BSTaskJobber {
struct Task {const void* vtable;Fields fields;Task* BSTaskJobber_Task_ctor();};
Task* Task::BSTaskJobber_Task_ctor(){vtable=DAT_142e10460;memset(&fields,0,sizeof(fields));return this;}
}
}   // namespace f4m_141b60b10

// @f4 0x141b60b20
// BSTaskJobber::Task::~Task   bstaskjobber.cpp:30
namespace f4m_141b60b30 {
// The destructor of BSTaskJobber::Task: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSTaskJobber {
// src: RTTI
class Task {
public:
    virtual ~Task();
};
}

BSTaskJobber::Task::~Task()
{
}
}   // namespace f4m_141b60b30

// @f4 0x141b60b40
// BSTaskJobber::Task::TaskYield   bstaskjobber.cpp:34
namespace f4m_141b60b50 {
void* BSTaskJobber_YieldTask(void* owner, void* task);

struct Task_141b60b50 {
    void* unk00;   // 00
    void* unk08;   // 08
    void* owner;   // 10
};

// src: reasoned; BSTaskJobber_YieldTask on the task owner with the task. Name unknown.
void* BSTaskJobber_Task_TaskYield(Task_141b60b50* task)
{
    return BSTaskJobber_YieldTask(task->owner, task);
}
}   // namespace f4m_141b60b50

// @f4 0x141b60b60
// BSTaskJobber::BSTaskJobber   bstaskjobber.cpp:55
namespace f4m_141b60b70 {
// src: PC_PDB_2019 0x141b60b70

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned* apInitFence);
};

namespace BSJobs {
    class JobList;
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : uiLock(0) {}
    uint64_t uiLock;
};

class BSTaskJobber {
public:
    struct Task;

    BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs);
    virtual ~BSTaskJobber();

    BSJobs::JobList* pJobListA[2];
    Task** pJobListAddingHeads;
    Task*** ppJobListAddingTails;
    Task* pYieldingTaskHead;
    Task** ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    bool bSharedSlots;
};

BSTaskJobber::BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs)
    : pJobListAddingHeads(0)
    , ppJobListAddingTails(0)
    , pYieldingTaskHead(0)
    , ppYieldingTaskTail(&pYieldingTaskHead)
    , uiMaxJobs(auiMaxJobs)
    , uiWhichJoblistAdding(0)
    , kListProtect()
    , bSharedSlots(abSharedSlots)
{
    pJobListA[1] = 0;
    pJobListA[0] = 0;
    uiAddedCount[0] = 0;
    uiAddedCount[1] = 0;

    if (abSharedSlots) {
        size_t uiSize = static_cast<size_t>(auiMaxJobs) * 16;
        void* pMem = MemoryManager::GetSingleton()->Allocate(uiSize, 0, false);
        pJobListAddingHeads = static_cast<Task**>(pMem);
        ppJobListAddingTails = reinterpret_cast<Task***>(static_cast<Task**>(pMem) + uiMaxJobs);
        memset(pMem, 0, uiSize);
    }
}
}   // namespace f4m_141b60b70

// @f4 0x141b60c20
// BSTaskJobber::~BSTaskJobber   bstaskjobber.cpp:70
namespace f4m_141b60c30 {
extern "C" void* DAT_142e10478;
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTaskJobber_dtor(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    *reinterpret_cast<void**>(self) = &DAT_142e10478;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_141b60c30

// @f4 0x141b60dd0
// BSTaskJobber::Shutdown   bstaskjobber.cpp:130
namespace f4m_141b60de0 {
extern "C" void BSTaskJobber_Reset(void* self);
extern "C" void BSJobs_JobList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_141b60de0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTaskJobber_Shutdown(Cls_141b60de0* self)
{
    BSTaskJobber_Reset(self);

    void* p1 = self->unk08;
    if (p1 != nullptr) {
        BSJobs_JobList_dtor(p1);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p1, false);
    }

    void* p2 = self->unk10;
    if (p2 != nullptr) {
        BSJobs_JobList_dtor(p2);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p2, false);
    }
}
}   // namespace f4m_141b60de0

// @f4 0x141b60e80
// BSTaskJobber::AttachTask   bstaskjobber.cpp:240
namespace f4m_141b60e90 {
// The intrusive list node.  src: reasoned name
struct ListNode {
    void* m_pField0;    // +0x00
    void* m_pField8;    // +0x08
    void* m_pField10;   // +0x10
};

// The lock owner.  src: reasoned name
struct LockOwner {
    uint8_t m_pad000[0x30];
    ListNode* m_pField30;    // +0x30
    uint8_t m_pad038[0x10];
    volatile long m_lLock48; // +0x48
};

// Pushes the node under the spin lock.  src: reasoned name
bool BSTaskJobber_AttachTask(LockOwner* self, ListNode* node)
{
    bool acquired = _InterlockedCompareExchange(&self->m_lLock48, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();

        node->m_pField10 = self;
        node->m_pField8 = 0;

        ListNode* pOld = self->m_pField30;
        pOld->m_pField0 = node;
        self->m_pField30 = (ListNode*)((char*)node + 8);

        _mm_mfence();
        _InterlockedExchange(&self->m_lLock48, 0);
    }

    return acquired;
}
}   // namespace f4m_141b60e90

// @f4 0x141b60ed0
// BSTaskJobber::ForceProcess   bstaskjobber.cpp:253
namespace f4m_141b60ee0 {
struct BSNonReentrantSpinLock
{
    volatile long lLock;
    bool TryLock() { bool ok = _InterlockedCompareExchange(&lLock, 1, 0) == 0; if (ok) _mm_mfence(); return ok; }
    void Unlock() { _mm_mfence(); _InterlockedExchange(&lLock, 0); }
};

struct BSPrecisionTimer { static long long GetTimer(); };
extern const float BSPrecisionTimer_fFrequencyMS;

class BSTaskJobber
{
public:
    struct Task { virtual ~Task(); virtual void Run(); Task* pNext; };
    void Flush();
    void ForceProcess(float afUpdateBudgetMS);

    virtual ~BSTaskJobber();
    char pad08[0x20];
    Task* pYieldingTaskHead;                // 0x28
    Task** ppYieldingTaskTail;              // 0x30
    char pad38[0x10];
    BSNonReentrantSpinLock kListProtect;    // 0x48
};

// src: PC_PDB_2019 0x141b60ee0
void BSTaskJobber::ForceProcess(float afUpdateBudgetMS)
{
    long long start = BSPrecisionTimer::GetTimer();
    long long budget = (long long)(BSPrecisionTimer_fFrequencyMS * afUpdateBudgetMS);
    do {
        Flush();
        if (kListProtect.TryLock()) {
            Task* t = pYieldingTaskHead;
            if (t) {
                pYieldingTaskHead = t->pNext;
                if (!pYieldingTaskHead)
                    ppYieldingTaskTail = &pYieldingTaskHead;
                t->pNext = 0;
                kListProtect.Unlock();
                t->Run();
            } else {
                kListProtect.Unlock();
                return;
            }
        }
    } while (BSPrecisionTimer::GetTimer() - start <= budget);
}
}   // namespace f4m_141b60ee0

// @f4 0x141b60fa0
// BSTaskJobber::YieldTask   bstaskjobber.cpp:282
namespace f4m_141b60fb0 {
struct ListNode_141b60fb0 {
    void* data;
    ListNode_141b60fb0* next;
};

struct ListOwner_141b60fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListNode_141b60fb0** tail;
    uint64_t unk38;
    uint64_t unk40;
    BSSpinLock lock;
};

void BSTaskJobber_YieldTask(ListOwner_141b60fb0* owner, ListNode_141b60fb0* node, void* data)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&owner->lock.owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    node->next = 0;
    ListNode_141b60fb0** tailSlot = owner->tail;
    *tailSlot = node;
    owner->tail = &node->next;

    if (&owner->lock != 0) {
        _mm_mfence();
        _InterlockedExchange((long*)&owner->lock.owningThread, 0);
    }
}
}   // namespace f4m_141b60fb0

// @f4 0x141b61040
// BSTaskJobber::Flush   bstaskjobber.cpp:291
namespace f4m_141b61050 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
    unsigned int uiCount;
    SpinWait() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    volatile long lLock;
    void Lock();
    void Acquire() {
        SpinWait kSpin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            kSpin.Wait();
        _mm_mfence();
    }
    bool TryLock() {
        bool bLocked = _InterlockedCompareExchange(&lLock, 1, 0) == 0;
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

struct BSNonReentrantAutoLock {
    BSNonReentrantSpinLock *pLock;
    BSNonReentrantAutoLock(BSNonReentrantSpinLock &arLock) : pLock(&arLock) { pLock->Acquire(); }
    ~BSNonReentrantAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};

namespace BSJobs {
class JobList {
public:
    void Submit(JobList *apWaitForJobList, bool abSingleThreaded);
};
}

class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task();
        Task *pNext;
    };

    void *pVTable;
    BSJobs::JobList *pJobListA[2];
    Task **pJobListAddingHeads;
    Task ***ppJobListAddingTails;
    Task *pYieldingTaskHead;
    Task **ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    BSNonReentrantSpinLock kAddProtect;
    bool bSharedSlots;

    void Flush();

private:
    bool GetJobListAvailable();
    bool AddTaskJob(Task *apTask);
    void SubmitJobList() {
        if (uiAddedCount[uiWhichJoblistAdding]) {
            pJobListA[uiWhichJoblistAdding]->Submit(0, false);
            uiWhichJoblistAdding ^= 1;
            uiAddedCount[uiWhichJoblistAdding] = 0;
        }
    }
};

// src: PC_PDB_2019 0x141b61050
void BSTaskJobber::Flush()
{
    if (!kAddProtect.TryLock())
        return;
    if (GetJobListAvailable()) {
        kListProtect.Lock();
        Task *pTask = pYieldingTaskHead;
        Task **ppOldTail = ppYieldingTaskTail;
        ppYieldingTaskTail = &pYieldingTaskHead;
        pYieldingTaskHead = 0;
        kListProtect.Unlock();
        if (pTask) {
            Task *pNext = pTask->pNext;
            bool bAdded;
            for (;;) {
                bAdded = AddTaskJob(pTask);
                if (!bAdded) {
                    SubmitJobList();
                    if (!GetJobListAvailable())
                        break;
                    bAdded = AddTaskJob(pTask);
                }
                if (bAdded != true)
                    break;
                if (!pNext)
                    break;
                pTask = pNext;
                pNext = pNext->pNext;
            }
            if (!bAdded) {
                BSNonReentrantAutoLock kLock(kListProtect);
                *ppYieldingTaskTail = pTask;
                ppYieldingTaskTail = ppOldTail;
            }
            SubmitJobList();
        }
    }
    kAddProtect.Unlock();
}
}   // namespace f4m_141b61050

// @f4 0x141b611d0
// BSTaskJobber::Reset   bstaskjobber.cpp:106
namespace f4m_141b611e0 {
bool BSJobs_JobList_IsSubmitted(void* object);
void BSJobs_JobList_Wait(void* object);

struct State_141b611e0
{
    uint64_t unk00;                  
    void* unk08;                     
    void* unk10;                     
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t* unk30;                 
    uint32_t unk38;                  
    uint32_t unk3c;                  
    uint32_t unk40;                  
    uint32_t unk44;                  
    uint32_t lock2;                  
    uint32_t lock1;                  
};

static inline void Lock_141b611e0(uint32_t* lock, uint32_t one, uint32_t zero)
{
    uint32_t spin = zero;
    while (_InterlockedCompareExchange((long*)lock, (long)one, (long)zero) != (long)zero) {
        if (spin < 10000) {
            ++spin;
            Sleep(0);
        } else {
            Sleep(one);
        }
    }
    _mm_mfence();
}

static inline void Unlock_141b611e0(uint32_t* lock, uint32_t zero)
{
    if (lock != 0) {
        _mm_mfence();
        _InterlockedExchange((long*)lock, (long)zero);
    }
}

void BSTaskJobber_Reset(State_141b611e0* self)
{
    uint32_t* firstLock = &self->lock1;
    Lock_141b611e0(firstLock, 1, 0);

    if (BSJobs_JobList_IsSubmitted(self->unk08))
        BSJobs_JobList_Wait(self->unk08);

    if (BSJobs_JobList_IsSubmitted(self->unk10))
        BSJobs_JobList_Wait(self->unk10);

    self->unk3c = 0;
    self->unk40 = 0;
    self->unk44 = 0;

    uint32_t* secondLock = &self->lock2;
    Lock_141b611e0(secondLock, 1, 0);

    self->unk30 = &self->unk28;
    self->unk28 = 0;

    Unlock_141b611e0(secondLock, 0);
    Unlock_141b611e0(firstLock, 0);
}
}   // namespace f4m_141b611e0

// @f4 0x141b612e0
// BSTaskJobber::JobFn   bstaskjobber.cpp:351
namespace f4m_141b612f0 {
struct Node_141b612f0 {
    void* vtable;
    Node_141b612f0* next;
};

extern "C" void BSTaskJobber_JobFn(Node_141b612f0* self)
{
    Node_141b612f0* node = self;
    do {
        Node_141b612f0* next = node->next;
        void** vtable = reinterpret_cast<void**>(node->vtable);
        node->next = nullptr;
        reinterpret_cast<void(*)(Node_141b612f0*)>(vtable[1])(node);
        node = next;
    } while (node != nullptr);
}
}   // namespace f4m_141b612f0

// @f4 0x141b61330
// <lambda_224d95edc4ac28ea69ef8325aa764e33>::operator()   bstaskjobber.cpp:309
namespace f4m_141b61340 {
namespace BSJobs {
class JobList {
public:
    void Submit(JobList* apDependentList, bool abWait);
};
}

class BSTaskJobber {
public:
    class Task;

    uint8_t pad00[0x08];
    BSJobs::JobList* jobLists[2];
    uint8_t pad18[0x24];
    uint32_t activeListIndex;
    uint32_t listCounts[2];

private:
    bool AddTaskJob(Task* apTask);
    bool GetJobListAvailable();

    friend bool lambda_224d95ed_op_call(const struct TaskJobberLambda* self, Task* apTask);
};

struct TaskJobberLambda {
    BSTaskJobber* jobber;
};

// src: PC_PDB_2019 0x141b61340
bool lambda_224d95ed_op_call(const TaskJobberLambda* self, BSTaskJobber::Task* apTask) {
    bool added = self->jobber->AddTaskJob(apTask);
    if (!added) {
        BSTaskJobber* jobber = self->jobber;
        uint32_t idx = jobber->activeListIndex;
        if (jobber->listCounts[idx] != 0) {
            jobber->jobLists[idx]->Submit(0, false);
            jobber->activeListIndex ^= 1;
            jobber->listCounts[jobber->activeListIndex] = 0;
        }
        if (self->jobber->GetJobListAvailable()) {
            return self->jobber->AddTaskJob(apTask);
        }
    }
    return added;
}
}   // namespace f4m_141b61340

// @f4 0x141b613d0
// BSTaskJobber::`scalar deleting destructor'
namespace f4m_141b613e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e10478[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* BSTaskJobber_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142e10478;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value, 0);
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
}   // namespace f4m_141b613e0

// @f4 0x141b61470
// BSTaskJobber::Task::`scalar deleting destructor'
namespace f4m_141b61480 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVTask@BSTaskJobber@@)
class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task() {}
    };
};

// src: RTTI (slot 0 of BSTaskJobber::Task's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskJobber::Task* object, unsigned int flags)
{
    object->BSTaskJobber::Task::~Task();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b61480

// @f4 0x141b614c0
// BSTaskJobber::AddTaskJob   bstaskjobber.cpp:178
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_141b614d0 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x141b614d0
//
// BSTaskJobber::AddTaskJob queues a task on the current job list and threads it into the
// shared add-list; once the list has reached its job limit the task joins the hash bucket
// chain of the shared list instead, and the jobber refuses the task when it does not share
// its slots.

namespace BSJobs
{
class JobList;
}

void BSJobs_JobList_AddJob(BSJobs::JobList* apList, void (*apCallback)(void*), void* apData, const char* apName);

struct BSNonReentrantSpinLock
{
	volatile long iLock;
};

class BSTaskJobber
{
public:
	class Task
	{
	public:
		virtual void Unk00();

		Task* pNext;          // 0x08
		BSTaskJobber* pOwner; // 0x10
	};

	virtual void Unk01();

private:
	BSJobs::JobList* pJobListA[2];       // 0x08
	Task** pJobListAddingHeads;          // 0x18
	Task*** ppJobListAddingTails;        // 0x20
	Task* pYieldingTaskHead;             // 0x28
	Task** ppYieldingTaskTail;           // 0x30
	unsigned int uiMaxJobs;              // 0x38
	unsigned int uiWhichJoblistAdding;   // 0x3c
	unsigned int uiAddedCount[2];        // 0x40
	BSNonReentrantSpinLock kListProtect; // 0x48
	BSNonReentrantSpinLock kAddProtect;  // 0x4c
	bool bSharedSlots;                   // 0x50

	static void JobFn(void* apData);

	bool AddTaskJob(Task* apTask);
};

bool BSTaskJobber::AddTaskJob(Task* apTask)
{
	unsigned int uiJobList = uiWhichJoblistAdding;
	unsigned int uiAdded = uiAddedCount[uiJobList];
	if (uiAdded < uiMaxJobs)
	{
		BSJobs_JobList_AddJob(pJobListA[uiJobList], JobFn, apTask, 0);
		uiAddedCount[uiWhichJoblistAdding] = uiAdded + 1;
		apTask->pOwner = this;
		apTask->pNext = 0;
		if (bSharedSlots)
		{
			pJobListAddingHeads[uiAdded] = apTask;
			ppJobListAddingTails[uiAdded] = &apTask->pNext;
		}
		return true;
	}

	if (bSharedSlots)
	{
		unsigned int uiBucket = (uiMaxJobs - 1) & uiAdded;
		Task** ppTail = ppJobListAddingTails[uiBucket];
		*ppTail = apTask;
		ppJobListAddingTails[uiBucket] = &apTask->pNext;
		uiAddedCount[uiWhichJoblistAdding] = uiAdded + 1;
		apTask->pNext = 0;
		apTask->pOwner = this;
		return true;
	}
	return false;
}
}   // namespace f4m_141b614d0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x141b615b0
// BSTaskJobber::GetJobListAvailable   bstaskjobber.cpp:145
namespace f4m_141b615c0 {
extern "C" bool BSJobs_JobList_IsSubmitted(void* ptr);
extern "C" bool BSJobs_JobList_TryWait(void* ptr);

struct Cls_141b615c0 {
    void* pad0;
    void* slots[2];
    uint8_t unk18[0x24];
    uint32_t unk3c;
    uint32_t unk40[2];
};

extern "C" bool BSTaskJobber_GetJobListAvailable(Cls_141b615c0* self)
{
    uint32_t edi = self->unk3c;
    Cls_141b615c0* rbx = self;
    void** rsi = &self->pad0 + edi;
    if (BSJobs_JobList_IsSubmitted(self->slots[edi])) {
        if (!BSJobs_JobList_TryWait(rsi[1])) {
            edi ^= 1;
            if (BSJobs_JobList_IsSubmitted(rbx->slots[edi])) {
                if (!BSJobs_JobList_TryWait(rbx->slots[edi])) {
                    return false;
                }
            }
            rbx->unk40[edi] = 0;
            rbx->unk3c = edi;
        }
    }
    return true;
}
}   // namespace f4m_141b615c0

// @f4 0x141b61680
// BSTaskJobber::SubmitCurrentJobListAndSwap   bstaskjobber.cpp:164
namespace f4m_141b61690 {
uint64_t BSJobs_JobList_Submit(uint64_t, uint32_t, uint32_t);

void BSTaskJobber_SubmitCurrentJobListAndSwap(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3c);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(value1) * 4) + 0x40);
    if (value2 == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(value1) * 8) + 0x8);
    BSJobs_JobList_Submit(value3, 0, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x3c) ^ 1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + (static_cast<uint64_t>(value6) * 4) + 0x40) = 0;
    return;
}
}   // namespace f4m_141b61690
