#include "bsaudio/bsmultisound.h"
#include "bsaudio/bsmultisound.local.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"

namespace {

AttenIndexPair::AttenIndexPair() {
    uiIndex = 0;
    fVolume = 0.0f;
}

}  // namespace

unsigned int BSMultisound::QMasterID() const {
    return ComponentA[uiMasterIndex].Hndl.GetID();
}
