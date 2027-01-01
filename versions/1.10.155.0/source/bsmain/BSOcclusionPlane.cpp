#include "bsmain/bsocclusionplane.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

SettingT<INISettingCollection> fPortalFadeMultiplier("fPortalFadeMultiplier:LOD", 1000.0f);
SettingT<INISettingCollection> bFadePortals("bFadePortals:LOD", true);

}  // namespace

bool BSOcclusionPlane::GetIsPlane() {
    return true;
}

bool BSOcclusionPlane::GetIsBox() {
    return false;
}

void BSOcclusionPlane::CopyMembers(BSOcclusionPlane *pDest, NiCloningProcess &arProcess) {
    BSOcclusionShape::CopyMembers(pDest, arProcess);
    NiPoint2 kHalfExtents2 = kHalfExtents;
    pDest->bDirtyVertices = true;
    pDest->kHalfExtents = kHalfExtents2;
}

const NiFrustumPlanes &BSOcclusionPlane::GetFrustumPlanes(const NiPoint3 &akViewPoint) {
    UpdateFrustumPlanes(akViewPoint);
    return kCachedPlanes;
}

#ifdef BETAVERSION
unsigned int BSOcclusionPlane::GetDebugGeomLineSize() {
    return 16;
}

unsigned int BSOcclusionPlane::GetDebugGeomShapeSize() {
    return 30;
}
#endif

BSOcclusionPlane::BSOP_LINKTYPE BSOcclusionPlane::GetJoinedPlaneType() {
    if (!pLinkedPlanes[0] && !pLinkedPlanes[2]) {
        if (!pLinkedPlanes[1] && !pLinkedPlanes[3])
            return BSOP_LINKTYPE_NONE;
        return BSOP_LINKTYPE_PARENT;
    }
    return BSOP_LINKTYPE_CHILD;
}
