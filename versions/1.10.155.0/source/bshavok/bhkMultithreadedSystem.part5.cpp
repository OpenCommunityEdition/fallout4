#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141db8fe0
// bhkMultithreadedSystem::~bhkMultithreadedSystem   bhkmultithreadedsystem.cpp:284
namespace f4m_141db8ff0 {
uint64_t bhkMultithreadedSystem_QuitMTSystem();
uint64_t SettingT_InitCollection();
class DispatchInterface141db8ff0_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t Setting_dtor(uint64_t);

extern unsigned char DAT_142c4a930[];
extern uint64_t SettingT_pCollection;
extern uint64_t DAT_1459db6b0;

uint64_t bhkMultithreadedSystem_dtor(uint64_t arg1)
{
    bhkMultithreadedSystem_QuitMTSystem();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value2)));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142c4a930);
    SettingT_InitCollection();
    const uint64_t value6 = SettingT_pCollection;
    reinterpret_cast<DispatchInterface141db8ff0_36*>(value6)->Invoke(arg1 + 0x8);
    const uint64_t callResult5 = Setting_dtor(arg1 + 0x8);
    DAT_1459db6b0 = 0;
    return callResult5;
}
}   // namespace f4m_141db8ff0

// @f4 0x141db9040
// bhkMultithreadedSystem::AcquireMTResources   bhkmultithreadedsystem.cpp:297
namespace f4m_141db9050 {
struct Object;
struct Local8;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
void bhkMultithreadedSystem_InitMTSystem(Object*, void*, unsigned int);

void bhkMultithreadedSystem_AcquireMTResources(Object* apThis, unsigned char auiArg1)
{
	Local8 kLocal8;
	unsigned int r0 = (unsigned int)GetCurrentThreadId();
	kLocal8.u0 = (unsigned int)r0;
	if (!apThis->u20)
	{
	bhkMultithreadedSystem_InitMTSystem(apThis, &kLocal8, (unsigned char)((unsigned char)auiArg1));
	}
}
}   // namespace f4m_141db9050

// @f4 0x141db9700
// bhkThreadPool::ProcessTaskQueueFn   bhkmultithreadedsystem.cpp:164
namespace f4m_141db9710 {
class hkTaskQueue { public: enum WaitingMode : int; void processTasks(WaitingMode); };
struct QueueOptions { hkTaskQueue* queue; hkTaskQueue::WaitingMode mode; };

void bhkThreadPool_ProcessTaskQueueFn(const QueueOptions* options)
{
    options->queue->processTasks(options->mode);
}
}   // namespace f4m_141db9710

// @f4 0x141db9790
// bhkThreadPool::processJobQueue   bhkmultithreadedsystem.cpp:190
namespace f4m_141db97a0 {
// src: PC_PDB_2019 0x141db97a0
// bhkThreadPool::processJobQueue(hkJobQueue* apJobQueue, hkJobType)

struct hkJobQueue;
enum hkJobType { HK_JOBTYPE_DUMMY = 0 };

namespace BSJobs {
struct JobList { bool IsSubmitted() const; };
}
extern "C" {
    void BSJobs_JobList_AddJob(BSJobs::JobList*, void (*)(void*), void*, const char*);
    void BSJobs_JobList_Submit(BSJobs::JobList*, hkJobQueue*, bool);
    void BSJobs_JobList_Wait(BSJobs::JobList*);
    void bhkThreadPool_ProcessJobQueueFn_2(void*);
}

struct BSNonReentrantSpinLock { volatile long m_lock; };

struct hkThreadPool {
    void* m_vtable;                          // +0x00
    void* m_taskQueueArgs[2];                // +0x08
    BSJobs::JobList* pJobList;               // +0x20
    void* pWaitJobListEventFlag;             // +0x28
    BSNonReentrantSpinLock JobListProtect;   // +0x30
    unsigned int uiNumThreads;               // +0x34
};

struct bhkThreadPool : hkThreadPool {
    virtual void processJobQueue(hkJobQueue*, hkJobType);
};

struct LockRef { BSNonReentrantSpinLock* p; };
struct Retry { unsigned int n; };

void bhkThreadPool::processJobQueue(hkJobQueue* apJobQueue, hkJobType) {
    LockRef lock = { &JobListProtect };
    Retry retry = { 0 };
    while (_InterlockedCompareExchange(&lock.p->m_lock, 1, 0) != 0) {
        if (retry.n < 10000) { ++retry.n; Sleep(0); }
        else Sleep(1);
    }
    _mm_mfence();

    if (pJobList->IsSubmitted())
        BSJobs_JobList_Wait(pJobList);

    for (unsigned int i = 0; i < uiNumThreads; ++i)
        BSJobs_JobList_AddJob(pJobList, &bhkThreadPool_ProcessJobQueueFn_2, apJobQueue, 0);
    BSJobs_JobList_Submit(pJobList, 0, false);

    if (lock.p) { _mm_mfence(); _InterlockedExchange(&lock.p->m_lock, 0); }
}
}   // namespace f4m_141db97a0

// @f4 0x141db9860
// bhkThreadPool::processTaskQueue   bhkmultithreadedsystem.cpp:208
namespace f4m_141db9870 {
extern unsigned char bhkThreadPool_ProcessTaskQueueFn_2[];
extern void (*imp_Sleep)(int);
void BSJobs_JobList_AddJob(__int64, __int64, __int64, int);
void BSJobs_JobList_Submit(__int64, int, int);
void BSJobs_JobList_Wait(__int64);
__int64 BSJobs_JobList_IsSubmitted(__int64);

struct SpLk46 { volatile long l; void Lock() throw() { unsigned int n = 0; while (_InterlockedCompareExchange(&l, 1, 0) != 0) { if (n < 10000) { ++n; imp_Sleep(0); } else { imp_Sleep(1); } } _mm_mfence(); } void Unlock() throw() { _mm_mfence(); _InterlockedExchange(&l, 0); } }; void bhkThreadPool_processTaskQueue(__int64 a0, __int64 a1, int a2)
{
    unsigned int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    struct { __int64 rz_v; } v1012;
    unsigned int v1013;
    ;
    unsigned int v1015;
    ;
    ;
    __int64 v1031;
    __int64 v1036;
    __int64 v1045;
    struct { unsigned int rz_v; } v1058;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    unsigned int v1062;
    __int64 v1076;
    unsigned int v1077;
    unsigned int v1078;
    int v1092;
    ;
    ;
    ;
    __int64 t26;
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (unsigned int)((unsigned int)(a2));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)((__int64)(a0));
    v1012.rz_v = (__int64)((__int64)(a0) + (__int64)48);
    v1013 = (unsigned int)((unsigned int)0);
    
    v1015 = (unsigned int)((int)1);
    
    ((SpLk46*)(v1012.rz_v))->Lock();
    
        
            
                
                
            
                
            
            
            
            
            
        
    
    
    v1031 = (__int64)(*(__int64*)((char*)(v1011) + 32));
    v1036 = (__int64)BSJobs_JobList_IsSubmitted((__int64)(v1031));
    if ((unsigned char)(v1036) != (unsigned char)0) {
        v1045 = (__int64)(*(__int64*)((char*)(v1011) + 32));
        BSJobs_JobList_Wait((__int64)(v1045));
    }
    v1058.rz_v = (unsigned int)(v1008);
    *(__int64*)((char*)(v1011) + 16) = (__int64)(v1010);
    *(int*)((char*)(v1011) + 24) = (int)(v1009);
    if ((unsigned int)*(int*)((char*)(v1011) + 52) > v1058.rz_v) {
        do {
            v1059 = (__int64)(*(__int64*)((char*)(v1011) + 32));
            v1060 = (__int64)(v1011 + (__int64)16);
            v1061 = (__int64)((__int64)bhkThreadPool_ProcessTaskQueueFn_2);
            v1062 = (unsigned int)((unsigned int)0);
            BSJobs_JobList_AddJob((__int64)(v1059), (__int64)(v1061), (__int64)(v1060), (int)((int)(v1062)));
            v1058.rz_v = (unsigned int)(v1058.rz_v + (unsigned int)1);
        } while (v1058.rz_v < (unsigned int)*(int*)((char*)(v1011) + 52));
    }
    v1076 = (__int64)(*(__int64*)((char*)(v1011) + 32));
    v1077 = (unsigned int)((unsigned int)0);
    v1078 = (unsigned int)((unsigned int)0);
    BSJobs_JobList_Submit((__int64)(v1076), (int)((int)(v1078)), (int)((int)(v1077)));
    if (v1012.rz_v != (__int64)0) {
        _mm_mfence();
        t26 = (__int64)((__int64)&*(int*)((char*)(v1012.rz_v)));
        v1092 = (int)_InterlockedExchange((long*)(t26), (long)((int)(v1008)));
    }
    return;
}
}   // namespace f4m_141db9870

// @f4 0x141db9960
// bhkThreadPool::waitForCompletion   bhkmultithreadedsystem.cpp:229
namespace f4m_141db9970 {
class bhkThreadPool;

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

// src: RTTI (slot 7 of bhkThreadPool's vtable); the function's name is not known. Waits without a time limit on the
// pool's event (the handle its +0x28 record holds).
unsigned long bhkThreadPool_waitForCompletion(bhkThreadPool* object)
{
    void** event = *reinterpret_cast<void***>(reinterpret_cast<char*>(object) + 0x28);
    return WaitForSingleObjectEx(*event, 0xFFFFFFFF, 0);
}
}   // namespace f4m_141db9970
