#include "bsaudio/bssoundhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/misc/bgsanimaudiostatemanager.local.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

extern BSFixedString PlayTagC;
extern BSFixedString PlayAtTagC;
extern BSFixedString StopTagC;
extern BSFixedString ReleaseTagC;
extern BSFixedString ReleaseAllTagC;

namespace {

AnimSoundEntry::AnimSoundEntry(const BGSSoundDescriptorForm *apSound, float aMaxDistSq, const BSFixedString &arNodeName, bool aActive,
                               bool aIsLoop) : NodeName(arNodeName), pSound(apSound), MaxDistSq(aMaxDistSq), Active(aActive),
                               IsLoop(aIsLoop) {}

}  // namespace

namespace BGSAnimSoundStateManager {

const BSFixedString &QPlayTag() {
    return PlayTagC;
}

const BSFixedString &QPlayAtTag() {
    return PlayAtTagC;
}

const BSFixedString &QStopTag() {
    return StopTagC;
}

const BSFixedString &QReleaseTag() {
    return ReleaseTagC;
}

const BSFixedString &QReleaseAllTag() {
    return ReleaseAllTagC;
}

}  // namespace BGSAnimSoundStateManager
