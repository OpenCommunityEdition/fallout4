#include "bscore/bsspinlock.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/misc/bgsacousticspacelistener.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

ASpaceRefData::ASpaceRefData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : hRef(ahRef), CountdownFrames(255) {}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ASpaceRefData::QRef() const {
    return hRef;
}

bool ASpaceRefData::QCountingDown() const {
    return (CountdownFrames != 255) ? true : false;
}

void ASpaceRefData::StartCountdown() {
    CountdownFrames = 10;
}

void ASpaceRefData::CancelCountdown() {
    CountdownFrames = 255;
}

bool ASpaceRefData::operator==(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOtherRef) const {
    return hRef == ahOtherRef;
}

BSSpinLock SpaceDataLock;
BSTSmallArray<ASpaceRefData, 8> SpaceStack;

}  // namespace
