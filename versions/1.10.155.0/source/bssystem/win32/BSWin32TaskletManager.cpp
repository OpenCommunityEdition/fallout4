#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <Windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x141b6bb00
// BSWin32TaskletManager::BSWin32TaskletManager   bswin32taskletmanager.cpp:26
namespace f4m_141b6bb10 {
// Vftables of the tasklet managers, bound by their addresses in the game image.
extern "C" char DAT_142e132f8[];   // ??_7BSTaskletManager@@6B@
extern "C" char DAT_142e13358[];   // ??_7BSWin32TaskletManager@@6B@

struct BSTaskletManager
{
    void* vftable;
    unsigned char uiFlags;
    unsigned char uiFlags2;
    unsigned short pad0A;
    void* hSignalSemaphore;
    unsigned int uiPendingCallbacks;
    unsigned int uiRefCount;
};

class BSWin32TaskletManager : public BSTaskletManager
{
public:
    BSWin32TaskletManager(unsigned int auiNumThreads);

    void* hInitThreadHandle;
    unsigned int uiNumThreads;
    unsigned int uiNumThreadsCreated;
    void* hThreadHandles[6];
    unsigned long dwThreadIDs[6];
    bool bTerminated;
    unsigned char pad79[7];
    char QueueLock[0x28];
    void* pQueueHead[64];
    void** ppQueueTail[64];
    void* StartSemaphore;
    char cThreadNames[1536];

private:
    static unsigned int __stdcall ThreadProc(BSWin32TaskletManager* manager);
    static unsigned int __stdcall ThreadInitProc(BSWin32TaskletManager* manager);
};

// src: PC_PDB_2019 0x141b6bb10
BSWin32TaskletManager::BSWin32TaskletManager(unsigned int auiNumThreads)
{
    vftable = DAT_142e132f8;
    uiFlags = 0;
    uiFlags2 = 0;
    void* hSem = CreateSemaphoreA(0, 0, 1, 0);
    unsigned int* pRef = &uiRefCount;
    *pRef = 1;
    void** pSem = &hSignalSemaphore;
    *pSem = hSem;

    unsigned long dwInitThreadID;
    unsigned int* pPending = &uiPendingCallbacks;
    *pPending = 0;
    const unsigned int count = 6;
    vftable = DAT_142e13358;
    if (auiNumThreads > count)
        auiNumThreads = count;
    hInitThreadHandle = 0;
    uiNumThreadsCreated = 0;
    bTerminated = false;
    uiNumThreads = auiNumThreads;
    InitializeCriticalSection((CRITICAL_SECTION*)QueueLock);
    StartSemaphore = CreateSemaphoreA(0, 0, 0x7fffffff, 0);

    for (unsigned int index = 0; index < 64; ++index)
    {
        pQueueHead[index] = 0;
    }

    for (unsigned int index = 0; index < 6; ++index)
    {
        hThreadHandles[index] = 0;
        dwThreadIDs[index] = 0;
    }

    unsigned int index = 0;
    while (index < uiNumThreads)
    {
        hThreadHandles[index] = CreateThread(0, 0,
            (LPTHREAD_START_ROUTINE)ThreadProc, this, CREATE_SUSPENDED, &dwThreadIDs[index]);
        if (!hThreadHandles[index])
            break;
        ++uiNumThreadsCreated;
        ++index;
    }

    uiFlags = uiNumThreadsCreated > 0;
    if (uiFlags)
        hInitThreadHandle = CreateThread(0, 0,
            (LPTHREAD_START_ROUTINE)ThreadInitProc, this, 0, &dwInitThreadID);
}
}   // namespace f4m_141b6bb10

// @f4 0x141b6bc80
// BSWin32TaskletManager::~BSWin32TaskletManager   bswin32taskletmanager.cpp:74
namespace f4m_141b6bc90 {
extern "C" void* DAT_142e13358;
extern "C" void* imp_CloseHandle;
extern "C" void* imp_DeleteCriticalSection;
extern "C" void BSTaskletManager_dtor(void* self);

struct BSWin32TaskletManager_141b6bc90 {
    void* vtable;
    uint8_t unk08[0x78];
    uint8_t critSection[0x28];
    uint8_t unkA8[0x400];
    void* handle;
};

extern "C" void BSWin32TaskletManager_dtor(BSWin32TaskletManager_141b6bc90* self)
{
    self->vtable = &DAT_142e13358;
    reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle);
    reinterpret_cast<void(__stdcall*)(void*)>(imp_DeleteCriticalSection)(self->critSection);
    BSTaskletManager_dtor(self);
}
}   // namespace f4m_141b6bc90

// @f4 0x141b6bcc0
// BSWin32TaskletManager::ShutdownAllTasks   bswin32taskletmanager.cpp:86
namespace f4m_141b6bcd0 {
struct ThreadGroup
{
    void* field00;
    char field08;
    bool active;
    unsigned short field0a;
    unsigned int field0c;
    void* field10;
    void* field18;
    HANDLE event;
    unsigned int field28;
    unsigned int count;
    HANDLE threads[9];
    bool stop;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1a0;
    void* field1a8;
    void* field1b0;
    void* field1b8;
    void* field1c0;
    void* field1c8;
    void* field1d0;
    void* field1d8;
    void* field1e0;
    void* field1e8;
    void* field1f0;
    void* field1f8;
    void* field200;
    void* field208;
    void* field210;
    void* field218;
    void* field220;
    void* field228;
    void* field230;
    void* field238;
    void* field240;
    void* field248;
    void* field250;
    void* field258;
    void* field260;
    void* field268;
    void* field270;
    void* field278;
    void* field280;
    void* field288;
    void* field290;
    void* field298;
    void* field2a0;
    void* field2a8;
    void* field2b0;
    void* field2b8;
    void* field2c0;
    void* field2c8;
    void* field2d0;
    void* field2d8;
    void* field2e0;
    void* field2e8;
    void* field2f0;
    void* field2f8;
    void* field300;
    void* field308;
    void* field310;
    void* field318;
    void* field320;
    void* field328;
    void* field330;
    void* field338;
    void* field340;
    void* field348;
    void* field350;
    void* field358;
    void* field360;
    void* field368;
    void* field370;
    void* field378;
    void* field380;
    void* field388;
    void* field390;
    void* field398;
    void* field3a0;
    void* field3a8;
    void* field3b0;
    void* field3b8;
    void* field3c0;
    void* field3c8;
    void* field3d0;
    void* field3d8;
    void* field3e0;
    void* field3e8;
    void* field3f0;
    void* field3f8;
    void* field400;
    void* field408;
    void* field410;
    void* field418;
    void* field420;
    void* field428;
    void* field430;
    void* field438;
    void* field440;
    void* field448;
    void* field450;
    void* field458;
    void* field460;
    void* field468;
    void* field470;
    void* field478;
    void* field480;
    void* field488;
    void* field490;
    void* field498;
    void* field4a0;
    HANDLE semaphore;
    void BSWin32TaskletManager_ShutdownAllTasks();
};
void ThreadGroup::BSWin32TaskletManager_ShutdownAllTasks()
{
    stop=true;
    if(active)
    {
        for(unsigned int i=0;i<count;++i)
            ReleaseSemaphore(semaphore,1,0);
        WaitForMultipleObjects(count,threads,TRUE,INFINITE);
    }
    for(unsigned int i=0;i<count;++i)
        CloseHandle(threads[i]);
    CloseHandle(event);
}
}   // namespace f4m_141b6bcd0

// @f4 0x141b6bd60
// BSWin32TaskletManager::QWin32Instance   bswin32taskletmanager.cpp:425
namespace f4m_141b6bd70 {
void BSTaskletManager_QInstance();

void BSWin32TaskletManager_QWin32Instance(void)
{
    BSTaskletManager_QInstance();
    return;
}
}   // namespace f4m_141b6bd70

// @f4 0x141b6bd70
// BSWin32TaskletManager::ProcessTasklet   bswin32taskletmanager.cpp:307
namespace f4m_141b6bd80 {
class BSWin32TaskletGroupData;

class BSWin32TaskletData {
public:
    virtual ~BSWin32TaskletData();
    virtual bool ReadyToRun();
    virtual void Run();
    virtual void Release();

    bool bRequeue;
    BSWin32TaskletGroupData* pGroupData;
    bool bCheckReady;
    volatile long lState;
    BSWin32TaskletData* pNext;
};

class BSWin32TaskletGroupData {
public:
    uint8_t pad00[0x42];
    bool bCancelled;

private:
    void SignalTaskCompletion();

    friend class BSWin32TaskletManager;
};

class BSWin32TaskletManager {
public:
    uint8_t pad00[0x78];
    bool bTerminated;
    uint8_t pad79[0x07];
    CRITICAL_SECTION QueueLock;
    BSWin32TaskletData* pQueueHead[64];
    BSWin32TaskletData** ppQueueTail[64];
    HANDLE StartSemaphore;

    void ProcessTasklet(BSWin32TaskletGroupData* apGroupData, bool abBlocking);

private:
    bool QueueTaskData(BSWin32TaskletData& arTaskData);
};

// src: PC_PDB_2019 0x141b6bd80
void BSWin32TaskletManager::ProcessTasklet(BSWin32TaskletGroupData* apGroupData, bool abBlocking) {
    BSWin32TaskletData* pTask = NULL;
    BSWin32TaskletGroupData* pTaskGroup = NULL;

    bool bContinue = true;
    if (abBlocking) {
        WaitForSingleObject(StartSemaphore, INFINITE);
        bContinue = !bTerminated;
    } else {
        if (WaitForSingleObject(StartSemaphore, 0) == WAIT_TIMEOUT || bTerminated) {
            return;
        }
    }

    if (!bContinue) {
        return;
    }

    EnterCriticalSection(&QueueLock);
    for (unsigned int i = 0; i < 64; ++i) {
        BSWin32TaskletData*& rpHead = pQueueHead[i];
        pTask = rpHead;
        if (pTask) {
            rpHead = pTask->pNext;
            pTaskGroup = pTask->pGroupData;
            break;
        }
    }
    LeaveCriticalSection(&QueueLock);

    if (pTask && pTaskGroup) {
        if (apGroupData && apGroupData != pTaskGroup) {
            pTask->bRequeue = true;
        } else if (!pTaskGroup->bCancelled) {
            if (!pTask->bCheckReady || pTask->ReadyToRun()) {
                pTask->bCheckReady = false;
                pTask->Run();
            }
        }

        if (pTask->bRequeue && !pTaskGroup->bCancelled) {
            QueueTaskData(*pTask);
        } else {
            pTask->Release();
            pTask->pGroupData = NULL;
            _mm_mfence();
            _InterlockedExchange(&pTask->lState, 0);
            pTaskGroup->SignalTaskCompletion();
        }
    }
}
}   // namespace f4m_141b6bd80

// @f4 0x141b6beb0
// BSWin32TaskletManager::IsTaskletThread   bswin32taskletmanager.cpp:409
namespace f4m_141b6bec0 {
// Reasoned: whether the value is one of the six at 0x60.
struct FUN_141b6bec0_Object
{
    bool BSWin32TaskletManager_IsTaskletThread(int32_t value) const;

    uint8_t unk00[0x60];
    int32_t values[6]; // 0x60
};

bool FUN_141b6bec0_Object::BSWin32TaskletManager_IsTaskletThread(int32_t value) const
{
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (values[i] == value)
            return true;
    }
    return false;
}
}   // namespace f4m_141b6bec0

// @f4 0x141b6bee0
// BSWin32TaskletManager::CreateTaskGroupData   bswin32taskletmanager.cpp:117
namespace f4m_141b6bef0 {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSWin32TaskletManager;
class BSWin32Tasklet;
BSWin32Tasklet* BSWin32TaskletGroupData_ctor(void* memory);  // the tasklet's constructor; returns it

// src: RTTI (slot 4 of BSWin32TaskletManager's vtable); the function's name is not known. Makes a new 0x50-byte
// tasklet on the engine heap, stores it in the result and says whether that worked.
bool BSWin32TaskletManager_CreateTaskGroupData(BSWin32TaskletManager* manager, BSWin32Tasklet** result)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false);
    BSWin32Tasklet* tasklet = memory ? BSWin32TaskletGroupData_ctor(memory) : 0;
    *result = tasklet;
    return tasklet != 0;
}
}   // namespace f4m_141b6bef0

// @f4 0x141b6bf50
// BSWin32TaskletManager::OpenTaskGroupData   bswin32taskletmanager.cpp:129
namespace f4m_141b6bf60 {
struct Tasklet_141b6bf60 {
    void* unk00;
    unsigned char unk08, unk09, unk0a, unk0b;
    unsigned int unk0c;
    HANDLE event;
    CRITICAL_SECTION lock;
    unsigned char active, unk41, unk42, unk43;
    unsigned int unk44;
    unsigned int unk48, unk4c;
};
struct BSWin32TaskletManager {
    char BSWin32TaskletManager_OpenTaskGroupData(Tasklet_141b6bf60* task);
};
char BSWin32TaskletManager::BSWin32TaskletManager_OpenTaskGroupData(Tasklet_141b6bf60* task)
{
    unsigned char result;
    EnterCriticalSection(&task->lock);
    if (!task->active) {
        WaitForSingleObject(task->event, 0);
        result = 1;
        task->active = result;
        task->unk08 = 0;
        task->unk41 = 1;
        task->unk42 = 0;
        task->unk48 = 0;
        task->unk4c = 0;
    } else {
        result = 0;
    }
    LeaveCriticalSection(&task->lock);
    return (char)result;
}
}   // namespace f4m_141b6bf60

// @f4 0x141b6bfc0
// BSWin32TaskletManager::AttachTaskData   bswin32taskletmanager.cpp:202
namespace f4m_141b6bfd0 {
extern void* imp_EnterCriticalSection;
extern void* imp_LeaveCriticalSection;

class BSTaskletData;

class BSTaskletGroupData
{
public:
    virtual void vf0();
    uint8_t pad08[0x38];
    bool bComplete;
    uint8_t pad42[6];
    uint32_t uiPendingCount;
};

class BSWin32TaskletData
{
public:
    virtual void vf0();
    bool bYielding;
    uint8_t pad09[7];
    BSTaskletGroupData* pGroupData;
    uint32_t uiAttached;
};

class BSTaskletManager
{
public:
    virtual ~BSTaskletManager();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual bool AttachTaskData(BSTaskletGroupData* apGroupData, BSTaskletData* apTaskData, bool abLastTask);
};

class BSWin32TaskletManager : public BSTaskletManager
{
public:
    virtual bool AttachTaskData(BSTaskletGroupData* apGroupData, BSTaskletData* apTaskData, bool abLastTask);
    bool QueueTaskData(BSWin32TaskletData& apTaskData);
};

bool BSWin32TaskletManager_QueueTaskData(BSWin32TaskletManager* manager, BSWin32TaskletData& taskData);

// src: PC_PDB_2019 0x141b6bfd0
bool BSWin32TaskletManager::AttachTaskData(BSTaskletGroupData* apGroupData, BSTaskletData* apTaskData, bool abLastTask)
{
    bool result = false;
    ((void(__stdcall*)(void*))imp_EnterCriticalSection)((uint8_t*)apGroupData + 0x18);
    long expected = 0;
    long desired = 1;
    bool exchanged = _InterlockedCompareExchange((long*)((uint8_t*)apTaskData + 0x1c), desired, expected) == expected;
    if (exchanged)
    {
        _mm_mfence();
        if (*((uint8_t*)apGroupData + 0x40) != 0 && *((uint8_t*)apGroupData + 0x41) != 0 &&
            *(void**)((uint8_t*)apTaskData + 0x10) == nullptr)
        {
            *(void**)((uint8_t*)apTaskData + 0x10) = apGroupData;
            *((uint8_t*)apTaskData + 8) = 0;
            if (abLastTask)
                *((uint8_t*)apGroupData + 0x41) = 0;
            result = BSWin32TaskletManager_QueueTaskData(this, *(BSWin32TaskletData*)apTaskData);
            ++*(uint32_t*)((uint8_t*)apGroupData + 0x48);
        }
        else
        {
            result = false;
            _mm_mfence();
            _InterlockedExchange((long*)((uint8_t*)apTaskData + 0x1c), 0);
        }
    }
    else
    {
        result = false;
    }
    ((void(__stdcall*)(void*))imp_LeaveCriticalSection)((uint8_t*)apGroupData + 0x18);
    return result;
}
}   // namespace f4m_141b6bfd0

// @f4 0x141b6c080
// BSWin32TaskletManager::CloseTaskGroupData   bswin32taskletmanager.cpp:246
namespace f4m_141b6c090 {
extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* cs);
    __declspec(dllimport) void LeaveCriticalSection(void* cs);
}

// The Win32 critical section embedded in a tasklet.
struct Win32CriticalSection {
    void* DebugInfo;
    int32_t LockCount;
    int32_t RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uintptr_t SpinCount;
};

// src: RTTI (BSWin32TaskletManager, virtual slot 7)
struct BSWin32TaskletManager {
    void* vtablePtr;                    // 0x00
    uint64_t taskletData;               // 0x08
    uint64_t managerState;              // 0x10
    Win32CriticalSection lock;          // 0x18
    bool pendingFlag;                   // 0x40
    bool activeFlag;                    // 0x41

    bool BSWin32TaskletManager_CloseTaskGroupData(BSWin32TaskletManager* tasklet);
};

bool BSWin32TaskletManager::BSWin32TaskletManager_CloseTaskGroupData(BSWin32TaskletManager* tasklet)
{
    EnterCriticalSection(&tasklet->lock);
    bool consumed;
    if (tasklet->pendingFlag) {
        tasklet->activeFlag = false;
        consumed = true;
    } else {
        consumed = false;
    }
    LeaveCriticalSection(&tasklet->lock);
    return consumed;
}
}   // namespace f4m_141b6c090

// @f4 0x141b6c0d0
// BSWin32TaskletManager::DestroyTaskGroupData   bswin32taskletmanager.cpp:265
namespace f4m_141b6c0e0 {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void BSWin32TaskletManager_DestroyTaskGroupData(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::BSWin32TaskletManager_DestroyTaskGroupData(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace f4m_141b6c0e0

// @f4 0x141b6c0f0
// BSWin32TaskletManager::QueueTaskData   bswin32taskletmanager.cpp:159
namespace f4m_141b6c100 {
// src: FNV BSConsoleFileCache priority-bucket insertion; target uses semaphore without extra counter increment.
struct Inner{unsigned field0;unsigned field4;unsigned field8;unsigned fieldc;unsigned field10;unsigned field14;unsigned field18;unsigned field1c;unsigned field20;unsigned field24;unsigned field28;unsigned field2c;unsigned field30;unsigned field34;unsigned field38;unsigned field3c;unsigned field40;unsigned priority;};
struct Item{void* field0;unsigned char state;Inner* inner;void* field18;Item* next;};
struct Queue{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;CRITICAL_SECTION lock;Item* heads[64];Item** tails[64];HANDLE semaphore;bool BSWin32TaskletManager_QueueTaskData(Item*);};
bool Queue::BSWin32TaskletManager_QueueTaskData(Item* item){Inner* initial=item->inner;bool result;if(initial){EnterCriticalSection(&lock);Inner* inner=item->inner;unsigned index=inner->priority;if(index>=64)index=63;if(!heads[index])tails[index]=&heads[index];*tails[index]=item;tails[index]=&item->next;item->next=0;item->state=0;LeaveCriticalSection(&lock);ReleaseSemaphore(semaphore,1,0);result=true;}else result=false;return result;}
}   // namespace f4m_141b6c100

// @f4 0x141b6c1c0
// BSWin32TaskletManager::ProcessQueue   bswin32taskletmanager.cpp:396
namespace f4m_141b6c1d0 {
class BSWin32TaskletData;
struct BSTaskletGroupData;

class BSWin32TaskletManager
{
public:
    uint8_t unk00[0x78];
    uint8_t bTerminated;
    uint8_t unk79[7];
    uint8_t QueueLock[0x28];
    BSWin32TaskletData* pQueueHead[0x40];
    uint8_t unk2a8[0x200];
    void* StartSemaphore;

    void ProcessQueue();

private:
    bool QueueTaskData(BSWin32TaskletData& taskData);
};

struct BSTaskletGroupData
{
    uint8_t unk00[0x10];
    void* semaphore;
    uint8_t lock[0x28];
    uint8_t unk40;
    uint8_t flag41;
    uint8_t flag42;
    uint8_t unk43[0x5];
    uint32_t limit48;
    uint32_t count4c;
};

class BSWin32TaskletData
{
public:
    virtual void unk00();
    virtual bool unk08();
    virtual void unk10();
    virtual void unk18();

    uint8_t m08;
    uint8_t pad09[7];
    BSTaskletGroupData* m10;
    uint8_t m18;
    uint8_t pad19[3];
    int32_t m1c;
    BSWin32TaskletData* m20;
};

// src: PC_PDB_2019 0x141b6c1d0
void BSWin32TaskletManager::ProcessQueue()
{
    if (bTerminated)
        return;

    uint8_t zero = 0;
    BSTaskletGroupData* nullGroup = 0;

    while (true)
    {
        BSTaskletGroupData* group = nullGroup;

        WaitForSingleObject(StartSemaphore, INFINITE);

        uint8_t proceed = (bTerminated == 0);
        if (proceed)
        {
            EnterCriticalSection((CRITICAL_SECTION*)&QueueLock);

            uint32_t index = static_cast<uint32_t>(zero);
            BSWin32TaskletData** slot = pQueueHead;
            BSWin32TaskletData* node;
            for (; index < 0x40; ++index, ++slot)
            {
                node = *slot;
                if (node)
                {
                    *slot = node->m20;
                    group = node->m10;
                    break;
                }
            }

            LeaveCriticalSection((CRITICAL_SECTION*)&QueueLock);

            if (node && group && proceed)
            {
                if (group->flag42 == zero)
                {
                    if (node->m18 == zero || node->unk08())
                    {
                        node->m18 = zero;
                        node->unk10();
                    }
                }

                if (node->m08 == zero || group->flag42 != zero)
                {
                    node->unk18();
                    node->m10 = 0;
                    _mm_mfence();
                    _InterlockedExchange((long*)&node->m1c, (long)zero);
                    EnterCriticalSection((CRITICAL_SECTION*)&group->lock);
                    ++group->count4c;
                    uint32_t count = group->count4c;
                    bool signal = (group->flag41 == zero && count == group->limit48);
                    LeaveCriticalSection((CRITICAL_SECTION*)&group->lock);
                    if (signal)
                        ReleaseSemaphore(group->semaphore, 1, 0);
                }
                else
                {
                    QueueTaskData(*node);
                }
            }
        }

        Sleep(1);
        if (bTerminated == zero)
            continue;
        break;
    }
}
}   // namespace f4m_141b6c1d0

// @f4 0x141b6c340
// BSWin32TaskletManager::ResumeTaskletThreads   bswin32taskletmanager.cpp:289
namespace f4m_141b6c350 {
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* thread);

struct Manager_141b6c350 {
    char unk00[0x2c];
    unsigned int count;   // 2c
    void* threads[1];     // 30
};

// src: Windows import (ResumeThread); resumes every worker thread. Name unknown.
void BSWin32TaskletManager_ResumeTaskletThreads(Manager_141b6c350* manager)
{
    for (unsigned int i = 0; i < manager->count; ++i) {
        ResumeThread(manager->threads[i]);
    }
}
}   // namespace f4m_141b6c350

// @f4 0x141b6c380
// BSWin32TaskletManager::ThreadInitProc   bswin32taskletmanager.cpp:273
namespace f4m_141b6c390 {
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long);

struct ThreadStarter_141b6c390 {
    char pad0[0x10];
    void* startEvent;           // 0x10
    volatile long pending;      // 0x18
    char pad1[0x2c - 0x1c];
    uint32_t count;             // 0x2c
    void* threads[1];           // 0x30
};

void BSWin32TaskletManager_ThreadInitProc(ThreadStarter_141b6c390* self)
{
    if (WaitForSingleObject(self->startEvent, 0xffffffff) == 0)
        _InterlockedDecrement(&self->pending);
    for (uint32_t i = 0; i < self->count; ++i)
        ResumeThread(self->threads[i]);
    ExitThread(0);
}
}   // namespace f4m_141b6c390

// @f4 0x141b6c3e0
// BSWin32TaskletManager::ThreadProc   bswin32taskletmanager.cpp:280
namespace f4m_141b6c3f0 {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(unsigned long exitCode);

void BSTaskletManager_OnStartup(void* worker);
void BSWin32TaskletManager_ProcessQueue(void* worker);
void BSTaskletManager_OnExit(void* worker);

// src: Windows import (ExitThread); the worker thread body: start, run, finish, then exit with 0. Name unknown.
void BSWin32TaskletManager_ThreadProc(void* worker)
{
    BSTaskletManager_OnStartup(worker);
    BSWin32TaskletManager_ProcessQueue(worker);
    BSTaskletManager_OnExit(worker);
    ExitThread(0);
}
}   // namespace f4m_141b6c3f0

// @f4 0x141b6c410
// BSCountedSemaphore::BSCountedSemaphore   bssemaphore_win32.inl:75
namespace f4m_141b6c420 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* lpSemaphoreAttributes, long lInitialCount,
                                                                long lMaximumCount, const char* lpName);

class BSSemaphoreBase
{
public:
    explicit BSSemaphoreBase(void* pHandle) : m_pHandle(pHandle)
    {
    }

    void* m_pHandle;                                        // +0x00
};

class BSCountedSemaphore : public BSSemaphoreBase
{
public:
    BSCountedSemaphore(int aiCount, int aiMaxCount);

    volatile int iCount;                                    // +0x08
    int iMaxCount;                                          // +0x0C
};

// src: PC_PDB_2019 0x141b6c420
BSCountedSemaphore::BSCountedSemaphore(int aiCount, int aiMaxCount)
    : BSSemaphoreBase(CreateSemaphoreA(0, aiCount, aiMaxCount, 0))
    , iCount(aiCount)
    , iMaxCount(aiMaxCount)
{
}
}   // namespace f4m_141b6c420

// @f4 0x141b6c450
// BSTaskletManager::BSTaskletManager   bstaskletmanager.h:88
namespace f4m_141b6c460 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void*, long, long, const char*);

class BSTaskletManager {
public:
    void* vtable;
    bool bAvailable;
    bool bSignaled;
    uint8_t pada[0x6];
    void* InstanceSema;
    int32_t unk_18;
    int32_t unk_1c;
};

extern unsigned char DAT_142e132f8[];

BSTaskletManager* BSTaskletManager_ctor(BSTaskletManager* apThis)
{
    apThis->vtable = DAT_142e132f8;
    apThis->bAvailable = false;
    apThis->bSignaled = false;
    void* sema = CreateSemaphoreA(nullptr, 0, 1, nullptr);
    apThis->unk_1c = 1;
    apThis->InstanceSema = sema;
    (&apThis->unk_18)[0] = 0;
    return apThis;
}
}   // namespace f4m_141b6c460

// @f4 0x141b6c4b0
// BSTaskletManager::`scalar deleting destructor'
namespace f4m_141b6c4c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSTaskletManager;

void BSTaskletManager_dtor(BSTaskletManager* object);  // BSTaskletManager's destructor

// src: RTTI (slot 0 of BSTaskletManager's vtable, .?AVBSTaskletManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskletManager* object, unsigned int flags)
{
    BSTaskletManager_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6c4c0

// @f4 0x141b6c510
// BSWin32TaskletManager::`scalar deleting destructor'
namespace f4m_141b6c520 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x78];
    unsigned char m80; // +0x80
    uint8_t pad81[0x427];
    void* m4a8; // +0x4a8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e13358[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTaskletManager_dtor(void*);

void* BSWin32TaskletManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e13358;
    CloseHandle(apArg1->m4a8);
    DeleteCriticalSection(&apArg1->m80);
    BSTaskletManager_dtor(apArg1);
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
}   // namespace f4m_141b6c520

// @f4 0x141b6c5c0
// BSWin32TaskletGroupData::SignalTaskCompletion   bswin32taskletgroupdata.h:63
namespace f4m_141b6c5d0 {
// src: FNV BSConsoleFileCache CompleteTask; target semaphore signaling after lock release.
struct Completion{void* field0;void* field8;HANDLE semaphore;CRITICAL_SECTION lock;unsigned char field40;bool pending;unsigned short field42;unsigned field44;unsigned count,completed;void BSWin32TaskletGroupData_SignalTaskCompletion();};
void Completion::BSWin32TaskletGroupData_SignalTaskCompletion(){EnterCriticalSection(&lock);++completed;bool done=!pending && completed==count;LeaveCriticalSection(&lock);if(done)ReleaseSemaphore(semaphore,1,0);}
}   // namespace f4m_141b6c5d0

// @f4 0x141b6c630
// BSCountedSemaphore::Wait   bssemaphore_win32.inl:111
namespace f4m_141b6c640 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Semaphore_141b6c640 {
    void* handle;             // 00
    volatile long count;      // 08
};

// src: Windows import (WaitForSingleObject, INFINITE); takes one unit of the semaphore and counts it. Name unknown.
void BSCountedSemaphore_Wait(Semaphore_141b6c640* semaphore)
{
    if (WaitForSingleObject(semaphore->handle, 0xffffffff) == 0) {
        _InterlockedDecrement(&semaphore->count);
    }
}
}   // namespace f4m_141b6c640
