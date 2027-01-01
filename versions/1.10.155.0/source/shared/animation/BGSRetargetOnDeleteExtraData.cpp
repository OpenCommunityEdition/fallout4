#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/bgsretargetondeleteextradata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

const BSFixedString BGSRetargetOnDeleteExtraData::RetargetExtraName("BGSRetargetOnDeleteExtra");

BGSRetargetOnDeleteExtraData::BGSRetargetOnDeleteExtraData(const BSPointerHandle<TESObjectREFR,
                                                           BSUntypedPointerHandle<21, 5> > &arhObjectToRetarget) :
                                                           hObjectToRetarget(arhObjectToRetarget), bShouldRetarget(true) {}

bool BGSRetargetOnDeleteExtraData::IsStreamable() const {
    return false;
}

bool BGSRetargetOnDeleteExtraData::IsCloneable() const {
    return false;
}

void BGSRetargetOnDeleteExtraData::SkipRetarget() {
    bShouldRetarget = false;
}
