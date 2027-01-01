#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/los/bgslosgenhavok.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { bool IsObjectDynamic(TESObjectREFR *); }

BGSLOSGenHavok::BGSLOSGenHavok() : pWorld(0) {}

BGSLOSGenHavok::~BGSLOSGenHavok() {
    pWorld = 0;
}

void BGSLOSGenHavok::Clear() {
    pWorld = 0;
}

namespace {

BSContainer::ForEachResult RemoveDynamicObjectsFunctor(NiPointer<TESObjectREFR> &aspRef) {
    if (aspRef && IsObjectDynamic(aspRef))
        aspRef->DetachHavok(0);
    return BSContainer::Continue;
}

BSContainer::ForEachResult RestoreDynamicObjectsFunctor(NiPointer<TESObjectREFR> &aspRef) {
    if (aspRef && IsObjectDynamic(aspRef)) {
        aspRef->RestoreRagDollData(0);
        aspRef->InitHavok();
    }
    return BSContainer::Continue;
}

}  // namespace
