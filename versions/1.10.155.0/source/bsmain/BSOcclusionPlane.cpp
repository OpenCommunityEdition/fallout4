#include <string.h>
#include "bscore/memorymanager.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsocclusionplane.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

SettingT<INISettingCollection> fPortalFadeMultiplier("fPortalFadeMultiplier:LOD", 1000.0f);
SettingT<INISettingCollection> bFadePortals("bFadePortals:LOD", true);

}  // namespace

BSOcclusionPlane::BSOcclusionPlane() {
    kCenter = NiPoint3::ZERO;
    kHalfExtents = NiPoint2(50.0f, 50.0f);
    kRotation = NiMatrix3::IDENTITY;
    kCullResult = BSMultiBoundShape::BS_CULL_UNTESTED;
    bTwoSided = true;
    for (unsigned int i = 0; i < 4; ++i)
        pLinkedPlanes[i] = 0;
}

BSOcclusionPlane::BSOcclusionPlane(const NiPoint3 &arCenter, const NiPoint2 &arHalfExtents,
    const NiMatrix3 &arRotation) : BSOcclusionShape(arCenter, arRotation), kHalfExtents(arHalfExtents) {
    bTwoSided = true;
    kCullResult = BSMultiBoundShape::BS_CULL_UNTESTED;
    for (int i = 0; i < 4; ++i)
        pLinkedPlanes[i] = 0;
}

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

void BSOcclusionPlane::GetVertices(NiPoint3 *apPoints) {
    UpdateVertices();
    BSmemcpy(apPoints, 48, kCachedVertices, 48);
}

void BSOcclusionPlane::GetFrustumPlanes(const NiPoint3 &akViewPoint, NiFrustumPlanes &akPlanes) {
    UpdateFrustumPlanes(akViewPoint);
    akPlanes = kCachedPlanes;
}

const NiFrustumPlanes &BSOcclusionPlane::GetFrustumPlanes(const NiPoint3 &akViewPoint) {
    UpdateFrustumPlanes(akViewPoint);
    return kCachedPlanes;
}

bool BSOcclusionPlane::WithinAdjustedFrustum(const NiPoint3 &aViewPos) {
    NiPoint3 kpoints[4];
    GetAdjustedVertices(kpoints, aViewPos);
    return TestQuadVisible(kAdjustedViewPlanes, kpoints, bDisabledPlanes);
}

#ifdef BETAVERSION
unsigned int BSOcclusionPlane::GetDebugGeomLineSize() {
    return 16;
}

unsigned int BSOcclusionPlane::GetDebugGeomShapeSize() {
    return 30;
}
#endif

bool BSOcclusionPlane::ViewerOnCorrectSide(const NiPoint3 &akViewPoint) {
    bool bresult = true;
    if (!bTwoSided) {
        NiFrustumPlanes ktempplanes;
        GetFrustumPlanes(akViewPoint, ktempplanes);
        UpdateVertices();
        NiPoint3 kPoints[4];
        BSmemcpy(kPoints, 48, kCachedVertices, 48);
        NiPlane koccplane(kPoints[0], kPoints[1], kPoints[2]);
        bresult = koccplane.WhichSide(akViewPoint) == 2;
    }
    return bresult;
}

BSOcclusionPlane::BSOP_LINKTYPE BSOcclusionPlane::GetJoinedPlaneType() {
    if (!pLinkedPlanes[0] && !pLinkedPlanes[2]) {
        if (!pLinkedPlanes[1] && !pLinkedPlanes[3])
            return BSOP_LINKTYPE_NONE;
        return BSOP_LINKTYPE_PARENT;
    }
    return BSOP_LINKTYPE_CHILD;
}
