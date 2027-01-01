#include <string.h>
#include <windows.h>
#include "bscore/bsstring.h"
#include "bscore/win32/bsstring_win32.h"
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

bool BGSAnimationSequencer::AnimNameFromEndEvent(const BSFixedString &arEvent, BSFixedString &arAnimEvent) {
    const char *pevent = arEvent.QString();
    unsigned __int64 uilen = BSstrlen(pevent);
    if (uilen > 4 && !BSstricmp(&pevent[uilen - 4], "_End")) {
        char animName[260];
        BSstrncpy(animName, pevent, uilen - 4);
        arAnimEvent = BSFixedString(animName);
        return true;
    }
    return false;
}

bool BGSAnimationSequencer::NoAnimationEvent(const BSFixedString &arEvent) {
    return _strnicmp(arEvent.QString(), "NA_", 3) == 0;
}
