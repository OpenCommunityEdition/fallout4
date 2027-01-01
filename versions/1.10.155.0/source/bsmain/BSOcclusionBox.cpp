#include <string.h>
#include "bscore/memorymanager.h"
#include "bsmain/bsocclusionbox.h"
#include "bsmain/bsocclusionshape.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bDisableOcclusionShapesContainingCamera("bDisableOcclusionShapesContainingCamera:Display", true);
#endif

BSOcclusionBox::BSOcclusionBox() : kHalfExtents(50.0f, 50.0f, 50.0f) {
    pMBShape = 0;
    uiHullLength = 0;
    for (unsigned int i = 0; i < 6; ++i)
        iSecondaryFacePlanes[i] = -1;
}

BSOcclusionBox::BSOcclusionBox(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtents,
    const NiMatrix3 &arRotation) : BSOcclusionShape(arCenter, arRotation), kHalfExtents(arHalfExtents) {
    pMBShape = 0;
    uiHullLength = 0;
    for (int i = 0; i < 6; ++i)
        iSecondaryFacePlanes[i] = -1;
}

bool BSOcclusionBox::GetIsPlane() {
    return false;
}

bool BSOcclusionBox::GetIsBox() {
    return true;
}

void BSOcclusionBox::CopyMembers(BSOcclusionBox *pDest, NiCloningProcess &arProcess) {
    BSOcclusionShape::CopyMembers(pDest, arProcess);
    pDest->kHalfExtents.x = kHalfExtents.x;
    pDest->kHalfExtents.y = kHalfExtents.y;
    pDest->kHalfExtents.z = kHalfExtents.z;
    pDest->bDirtyVertices = true;
}

void BSOcclusionBox::GetVertices(NiPoint3 *apPoints) {
    UpdateVertices();
    BSmemcpy(apPoints, 128, kCachedVertices, 128);
}

bool BSOcclusionBox::WithinFrustumFullTest(const NiCamera &aCamera, const NiFrustumPlanes &aPlanes) {
    return WithinFrustum(aCamera, aPlanes);
}

#ifdef BETAVERSION
unsigned int BSOcclusionBox::GetDebugGeomLineSize() {
    return 24;
}

unsigned int BSOcclusionBox::GetDebugGeomShapeSize() {
    return 36;
}
#endif
