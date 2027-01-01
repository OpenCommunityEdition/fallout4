#include "bsdevices/bsinputevent.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/misc/localmap.h"
#include "shared/misc/localmap.local.h"

SettingT<INISettingCollection> fMapLocalHeight_G("fMapLocalHeight:MapMenu", 15000.0f);
SettingT<INISettingCollection> bCullLocalMap("bCullLocalMap:MapMenu", true);
SettingT<INISettingCollection> uiCompanionLocalMapMaxCells("uiCompanionLocalMapMaxCells:MapMenu", 5u);

LocalMapCamera::DefaultState::DefaultState(TESCamera &arCamera, unsigned int auiID) : TESCameraState(arCamera, auiID),
                                           InitialPosition(NiPoint3::ZERO), Translation(NiPoint3::ZERO), fZoom(1.0f),
                                           fMinFrustumHalfWidth(0.0f), fMinFrustumHalfHeight(0.0f) {}

const NiPoint3 &LocalMapCamera::DefaultState::QInitialPosition() {
    return InitialPosition;
}

namespace {

unsigned short IndexOf(unsigned short aX, unsigned short aY, unsigned short aSampleDensity) {
    return aX + aSampleDensity * aY;
}

}  // namespace

BuildOverlayFunctor::BuildOverlayFunctor(NiNode *apParent, unsigned short asSampleDensity) : pparent(apParent),
                                         ussampleDensity(asSampleDensity) {}

void BuildOverlayFunctor::SetExtents(const NiPoint3 &aMin, const NiPoint3 &aMax) {
    minExtent = aMin;
    maxExtent = aMax;
}
