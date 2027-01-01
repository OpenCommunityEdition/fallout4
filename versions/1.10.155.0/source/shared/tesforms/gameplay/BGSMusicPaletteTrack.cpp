#include "shared/tesforms/gameplay/bgsmusicpalettetrack.h"
#include "shared/tesforms/gameplay/bgsmusicpalettetrack.local.h"

namespace {

InitTrackFunctor::InitTrackFunctor(TESForm *apOwner) : pOwner(apOwner) {}

FinishFunctor::FinishFunctor(bool abImmediate, float afFadeTime) : bImmediate(abImmediate), fFadeTime(afFadeTime) {}

BSContainer::ForEachResult NullTrackTester::operator()(BSIMusicTrack *&apTrack, bool &arbShouldRemove) const {
    arbShouldRemove = apTrack == nullptr;
    return BSContainer::Continue;
}

}  // namespace
