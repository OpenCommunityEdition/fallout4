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
    WaitingOnSoundScripts(const GameScript::SoundMgrInternal::WaitingOnSoundScripts &);
public:
    WaitingOnSoundScripts();
    void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void ResumeAllScripts(const BSScript::Variable & akRetVal);
    bool Save(BSStorage & arkStorage) const;
    bool Load(const BSStorage & akStorage);
private:
    GameScript::SoundMgrInternal::WaitingOnSoundScripts & operator=(const GameScript::SoundMgrInternal::WaitingOnSoundScripts &);
    BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator> kScripts;  // 0x8
};

class SaveSoundCallbacksFunctor {
    SaveSoundCallbacksFunctor(const GameScript::SoundMgrInternal::SaveSoundCallbacksFunctor & arkStorage);
public:
    SaveSoundCallbacksFunctor(BSStorage & arkStorage);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(unsigned int auiSoundID, const BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount> & akWaiting);
private:
    GameScript::SoundMgrInternal::SaveSoundCallbacksFunctor & operator=(const GameScript::SoundMgrInternal::SaveSoundCallbacksFunctor &);
    bool bSuccess;  // 0x0
    BSStorage & rkStorage;  // 0x8
};

}  // namespace SoundMgrInternal

}  // namespace GameScript
