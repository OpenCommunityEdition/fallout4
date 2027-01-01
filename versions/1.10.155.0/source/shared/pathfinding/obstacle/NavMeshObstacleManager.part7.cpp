#include "f4_common.h"
#include <new>
#include <stdlib.h>

// @f4 0x140757fd0
// NavMeshObstacleManager::ForceUpdateAllObstacles   navmeshobstaclemanager.cpp:1457
namespace f4m_140757fe0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

// Counts the turns of a wait loop: yields the time slice for the first 10000 turns, then sleeps 1 ms per turn
struct BSSpinCount {
    BSSpinCount() : uiCount(0) {}
    void Yield()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock DAT_145a06010;

class BSPathManager;

extern uint32_t DAT_1458cd0c8;
extern BSPathManager DAT_1458cd0a8;
void QInstance_2_destroy_instance();

class BSPathManager {
public:
    BSPathManager();

    // Q14: the function-local static "instance" written out by hand, because the shared symbol map has no names for
    // it or its guard yet
    static BSPathManager* QInstance()
    {
        if (!(DAT_1458cd0c8 & 1)) {
            DAT_1458cd0c8 |= 1;
            new (&DAT_1458cd0a8) BSPathManager;
            atexit(QInstance_2_destroy_instance);
        }
        return &DAT_1458cd0a8;
    }

    void Pause();
    void Resume();

    void* pImpl;
    __int64 iStartTime;
    __int64 iTimeLimit;
    bool bUnk18;
    bool bUnk19;
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

class NavMeshObstacleManager {
public:
    enum OBSTACLE_MANAGER_BACKGROUND_STATE {
        kIdle
    };

    void ForceUpdateAllObstacles();

private:
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessAllObstacles();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    uint32_t GetBackgroundTaskCount();
    uint32_t GetProcessedTaskCount();

    // Blocks until the background tasks have all been processed
    __forceinline void WaitForTasks()
    {
        BSSpinCount spin;
        while (GetProcessedTaskCount() != GetBackgroundTaskCount())
            spin.Yield();
    }

    // Queues the pending tasks, waits for them and swaps in their results
    __forceinline void FlushTasks()
    {
        QueueTasks();
        uint32_t uiProcessed = GetProcessedTaskCount();
        BSSpinCount spin;
        while (uiProcessed != GetBackgroundTaskCount()) {
            spin.Yield();
            uiProcessed = GetProcessedTaskCount();
        }
        SwapNavmeshes();
        DeleteCurrentTasks();
    }

    Unk200 unk000;
    Unk40 unk200;
    Unk40 unk240;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    OBSTACLE_MANAGER_BACKGROUND_STATE eState;
    bool bRequestedPathManagerPause;
    float fTimeToNextSwap;
};

// src: PC_PDB_2019 0x140757fe0
void NavMeshObstacleManager::ForceUpdateAllObstacles()
{
    MemoryContextScope scope(0x4b);
    BSAutoWriteLock lock(DAT_145a06010);
    WaitForTasks();
    BSPathManager::QInstance()->Pause();
    SwapNavmeshes();
    DeleteCurrentTasks();
    FlushTasks();
    ProcessRemovedReferences();
    ProcessNewReferences();
    ProcessAllObstacles();
    ProcessMovingReferences();
    ProcessOpenDoors();
    ProcessClosedDoors();
    ProcessRemovedDoors();
    FlushTasks();
    if (bRequestedPathManagerPause) {
        BSPathManager::QInstance()->Resume();
        bRequestedPathManagerPause = false;
    }
    eState = kIdle;
    fTimeToNextSwap = 0.5f;
    BSPathManager::QInstance()->Resume();
}
}   // namespace f4m_140757fe0
