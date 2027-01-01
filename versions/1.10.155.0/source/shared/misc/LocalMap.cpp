#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/localmap.h"
#include "shared/misc/localmap.local.h"

SettingT<INISettingCollection> fMapLocalHeight_G("fMapLocalHeight:MapMenu", 15000.0f);
SettingT<INISettingCollection> bCullLocalMap("bCullLocalMap:MapMenu", true);
SettingT<INISettingCollection> uiCompanionLocalMapMaxCells("uiCompanionLocalMapMaxCells:MapMenu", 5u);

const NiPoint3 &LocalMapCamera::DefaultState::QInitialPosition() {
    return InitialPosition;
}

namespace {

unsigned short IndexOf(unsigned short aX, unsigned short aY, unsigned short aSampleDensity) {
    return aX + aSampleDensity * aY;
}

}  // namespace

BuildOverlayFunctor::BuildOverlayFunctor(NiNode *apParent, unsigned short asSampleDensity) : pparent(apParent), ussampleDensity(asSampleDensity) {}
