#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectspg.h"

BSTempEffectSPG::BSTempEffectSPG() : BSTempEffect(0, 0.0f), pSPGData(0), fTotalFadeTime(0.0f), fFadeTime(0.0f), bFadeIn(false) {}

void BSTempEffectSPG::Detach() {
    if (spGeometry && spGeometry->GetParent())
        spGeometry->GetParent()->DetachChild(spGeometry);
}
