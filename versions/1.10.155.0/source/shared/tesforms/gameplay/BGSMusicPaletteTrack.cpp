#include "bscore/bscoretypes.h"
#include "bsmusic/bsimusictrack.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsmusicpalettetrack.local.h"

namespace {

InitTrackFunctor::InitTrackFunctor(TESForm *apOwner) : pOwner(apOwner) {}

FinishFunctor::FinishFunctor(bool abImmediate, float afFadeTime) {
    fFadeTime = afFadeTime;
    bImmediate = abImmediate;
}

BSContainer::ForEachResult NullTrackTester::operator()(BSIMusicTrack *&apTrack, bool &arbShouldRemove) const {
    arbShouldRemove = !apTrack;
    return BSContainer::Continue;
}

}  // namespace
