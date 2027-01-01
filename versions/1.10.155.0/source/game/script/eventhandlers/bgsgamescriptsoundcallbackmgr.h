#pragma once
#include "bssystem/bstsmartpointer.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSSoundHandle;
class BSStorage;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
class SoundCallbackMgr;
}

namespace GameScript {
namespace SoundMgrInternal {
class WaitingOnSoundScripts;
}}

namespace GameScript {

class SoundCallbackMgr : public BSTSingletonSDM<SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~SoundCallbackMgr();
    SoundCallbackMgr();
    bool WaitForSoundFinished(BSSoundHandle &arHandle, unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    bool SaveGame(BSStorage &arkStorage) const;
    bool LoadGame(const BSStorage &akStorage);
    void DropAllRunningData();
private:
    void HandleSoundCompletion(unsigned int auiSoundHandleID, bool abSucceeded);
    static void SoundCompletionCallback(void *apContext, bool abSucceeded);
    mutable BSSpinLock kWaitingOnSoundFinishedLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts>, BSTDefaultScatterTable> kWaitingOnSoundFinished;
};

}  // namespace GameScript
