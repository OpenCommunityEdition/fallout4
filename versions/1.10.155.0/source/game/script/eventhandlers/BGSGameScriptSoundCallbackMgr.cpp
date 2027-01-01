#include "bscore/bstarray.h"
#include "bssystem/bsstorage.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.local.h"

namespace GameScript { bool SaveSuspendedScriptArray(BSStorage &, const BSTArray<SuspendedScript, BSTArrayHeapAllocator> &); }
namespace GameScript { bool LoadSuspendedScriptArray(const BSStorage &, BSTArray<SuspendedScript, BSTArrayHeapAllocator> &); }

namespace GameScript { namespace SoundMgrInternal {

bool WaitingOnSoundScripts::Save(BSStorage &arkStorage) const {
    return SaveSuspendedScriptArray(arkStorage, kScripts);
}

bool WaitingOnSoundScripts::Load(const BSStorage &akStorage) {
    return LoadSuspendedScriptArray(akStorage, kScripts);
}

SaveSoundCallbacksFunctor::SaveSoundCallbacksFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveSoundCallbacksFunctor::QSuccess() const {
    return bSuccess;
}

}}  // namespace GameScript::SoundMgrInternal
