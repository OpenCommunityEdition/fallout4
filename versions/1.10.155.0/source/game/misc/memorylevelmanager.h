#pragma once
#include "bscore/bstsingleton.h"

class MemoryLevelManager;

class MemoryLevelManager : public BSTSingletonImplicit<MemoryLevelManager> {
public:
    struct MEM_FREE_DATA {
        bool bLockedRenderer;
        bool bPausedIOManager;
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
    void BeginMemoryFree(MemoryLevelManager::MEM_FREE_DATA &aFreeData, bool abLockRenderer, bool abPauseIOManager) const;
    void EndMemoryFree(const MemoryLevelManager::MEM_FREE_DATA &aFreeData) const;
    const unsigned int uiLowMemoryLevelLoading;
    const unsigned int uiLowMemoryLevelIdle;
    const unsigned int uiLowMemoryLevelIdleCritical;
    const unsigned int uiLowMemoryBufferSize;
    bool SubOptimal;
    bool CloseToLow;
    bool bBackgroundThreadOOM;
};
