#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/fileio/tes.h"
#include "shared/misc/localmap.h"
#include "shared/misc/localmap.local.h"
#include "shared/tesforms/world/tesworldspace.h"

extern SettingT<INISettingCollection> fMapLocalHeight_G;
extern TES *tes;

SettingT<INISettingCollection> fMapLocalHeight_G("fMapLocalHeight:MapMenu", 15000.0f);
SettingT<INISettingCollection> bCullLocalMap("bCullLocalMap:MapMenu", true);
SettingT<INISettingCollection> uiCompanionLocalMapMaxCells("uiCompanionLocalMapMaxCells:MapMenu", 5u);

namespace {

const float fLocalCameraFarPlane = fMapLocalHeight_G.Float();

ScopedCull::~ScopedCull() {
    spObject->SetAppCulled(bOriginalState);
    spObject = 0;
}

}  // namespace

void LocalMapCamera::DefaultState::SetInitialPosition(const NiPoint3 &arInitialPos) {
    InitialPosition = arInitialPos;
}

const NiPoint3 &LocalMapCamera::DefaultState::QInitialPosition() {
    return InitialPosition;
}

void LocalMapCamera::DefaultState::SetMinFrustum(float afWidth, float afHeight) {
    fMinFrustumHalfWidth = afWidth * 0.5f;
    fMinFrustumHalfHeight = afHeight * 0.5f;
}

void LocalMapCamera::DefaultState::SetZoom(float afZoom) {
    fZoom = afZoom;
}

void LocalMapCamera::DefaultState::SetTranslation(const NiPoint3 &arTranslation) {
    Translation = arTranslation;
}

void LocalMapCamera::DefaultState::Begin() {
    Translation = NiPoint3::ZERO;
    fZoom = 0.5f;
}

LocalMapCamera::~LocalMapCamera() {}

void LocalMapCamera::Reset() {
    spCurrentState->Begin();
}

void LocalMapCamera::SetExtents(const NiPoint3 &arMaxExtent, const NiPoint3 &arMinExtent) {
    MaxExtent = arMaxExtent;
    MinExtent = arMinExtent;
    MaxExtent.z = fMapLocalHeight_G.Float() + MaxExtent.z;
}

namespace {

AccumulateSceneFunctor::AccumulateSceneFunctor(LocalMapRenderer &arRenderer) : Renderer(arRenderer), bAccumulateLand(true) {
    if (tes->GetWorldSpace() && tes->GetWorldSpace()->GetFixedWorld())
        bAccumulateLand = false;
    else
        bAccumulateLand = true;
}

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
