#pragma once
#include "bscore/bstsingleton.h"

class MemoryLevelManager;

class MemoryLevelManager : public BSTSingletonImplicit<MemoryLevelManager> {
public:
    struct MEM_FREE_DATA {
        bool bLockedRenderer;  // 0x0
        bool bPausedIOManager;  // 0x1
    };
protected:
    MemoryLevelManager(const MemoryLevelManager &);
public:
    MemoryLevelManager();
    void CheckMemoryLevel(bool abInIdle);
    bool QCloseToLow() const { return CloseToLow; }
    bool QSubOptimal() const { return SubOptimal; }
    void FreeReleasedObjects() const;

    template <class Functor>
    void OnMemoryFree(Functor &arFunctor) {
        MEM_FREE_DATA freeData;
        BeginMemoryFree(freeData, false, true);
        arFunctor();
        FreeReleasedObjects();
        EndMemoryFree(freeData);
    }

protected:
    MemoryLevelManager & operator=(const MemoryLevelManager &);
    bool HasMemoryToFree(bool abInIdle) const;
    void BeginMemoryFree(MemoryLevelManager::MEM_FREE_DATA & aFreeData, bool abLockRenderer, bool abPauseIOManager) const;
    void EndMemoryFree(const MemoryLevelManager::MEM_FREE_DATA & aFreeData) const;
    const unsigned int uiLowMemoryLevelLoading;  // 0x0
    const unsigned int uiLowMemoryLevelIdle;  // 0x4
    const unsigned int uiLowMemoryLevelIdleCritical;  // 0x8
    const unsigned int uiLowMemoryBufferSize;  // 0xc
    bool SubOptimal;  // 0x10
    bool CloseToLow;  // 0x11
    bool bBackgroundThreadOOM;  // 0x12
};
