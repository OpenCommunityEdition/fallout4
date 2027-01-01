#include <windows.h>
#include "bssystem/bsfixedstring.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/bgsanimationsequencer.local.h"

namespace {

void ClearFunctor::operator()(const BSFixedString &arFixedString, const BGSActionData *apActionData) {
    delete apActionData;
}

}  // namespace

BGSActionData *BGSAnimationSequencer::Do_TriggerNextAnim(const BSFixedString &arEvent) {
    return RemoveSequence(arEvent);
}

bool BGSAnimationSequencer::NoAnimationEvent(const BSFixedString &arEvent) {
    return _strnicmp(arEvent.QString(), "NA_", 3) == 0;
}
