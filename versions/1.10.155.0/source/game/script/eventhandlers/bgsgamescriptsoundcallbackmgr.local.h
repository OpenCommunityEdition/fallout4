#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"

class BSStorage;
class BSTArrayHeapAllocator;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; class Variable; }
namespace GameScript { struct SuspendedScript; }
namespace GameScript { namespace SoundMgrInternal { class SaveSoundCallbacksFunctor; class WaitingOnSoundScripts; }}

namespace GameScript {

namespace SoundMgrInternal {

class WaitingOnSoundScripts : public BSIntrusiveRefCounted {
    WaitingOnSoundScripts(const WaitingOnSoundScripts &);
public:
    WaitingOnSoundScripts();
    void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    void ResumeAllScripts(const BSScript::Variable &akRetVal);
    bool Save(BSStorage &arkStorage) const;
    bool Load(const BSStorage &akStorage);
private:
    WaitingOnSoundScripts &operator=(const WaitingOnSoundScripts &);
    BSTArray<SuspendedScript, BSTArrayHeapAllocator> kScripts;
};

class SaveSoundCallbacksFunctor {
    SaveSoundCallbacksFunctor(const SaveSoundCallbacksFunctor &arkStorage);
public:
    SaveSoundCallbacksFunctor(BSStorage &arkStorage);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int auiSoundID, const BSTSmartPointer<WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount> &akWaiting);
private:
    SaveSoundCallbacksFunctor &operator=(const SaveSoundCallbacksFunctor &);
    bool bSuccess;
    BSStorage &rkStorage;
};

}  // namespace SoundMgrInternal

}  // namespace GameScript
