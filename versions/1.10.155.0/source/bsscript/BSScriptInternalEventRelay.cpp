#include "bscore/bscoretypes.h"
#include "bsscript/bsscriptinternaleventrelay.h"
#include "bsscript/bsscriptinternaleventrelay.local.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptutilities.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"

namespace BSScript { namespace Internal { namespace {

SaveTargetFunctor::SaveTargetFunctor(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) : rkStorage(arkStorage),
                                     kSaveLoadInterface(akSaveLoadInterface), bSuccess(true) {}

}}}  // namespace BSScript::Internal

BSContainer::ForEachResult BSScript::Internal::EventRelay::PreSaveRelayFunctor::operator()(const BSFixedString &asEventName,
    const BSTSmartPointer<BSScript::Internal::EventRelay::TargetList> &) {
    rkSaveLoadInterface.GetWritableStringTable().AddToStringTable(asEventName);
    return BSContainer::Continue;
}
