#include "bsscript/bsscriptinternaleventrelay.local.h"
#include "bssystem/bsstorage.h"

namespace BSScript { namespace Internal { namespace {

SaveTargetFunctor::SaveTargetFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) : rkStorage(arkStorage),
                                     kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}

}}}  // namespace BSScript::Internal
