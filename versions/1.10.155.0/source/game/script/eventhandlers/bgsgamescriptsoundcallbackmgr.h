#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSSoundHandle;
class BSStorage;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; }
namespace GameScript { class SoundCallbackMgr; }
namespace GameScript { namespace SoundMgrInternal { class WaitingOnSoundScripts; }}

namespace GameScript {

class SoundCallbackMgr : public BSTSingletonSDM<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~SoundCallbackMgr();
    SoundCallbackMgr();
    bool WaitForSoundFinished(BSSoundHandle & arHandle, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    bool SaveGame(BSStorage & arkStorage) const;
    bool LoadGame(const BSStorage & akStorage);
    void DropAllRunningData();
private:
    void HandleSoundCompletion(unsigned int auiSoundHandleID, bool abSucceeded);
    static void SoundCompletionCallback(void * apContext, bool abSucceeded);
    BSSpinLock kWaitingOnSoundFinishedLock;  // 0xc
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnSoundFinished;  // 0x18
};

}  // namespace GameScript
