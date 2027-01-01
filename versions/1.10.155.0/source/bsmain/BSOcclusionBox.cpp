#include "bsmain/bsocclusionbox.h"
#include "bsmain/bsocclusionshape.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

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

bool BSOcclusionBox::WithinFrustumFullTest(const NiCamera &aCamera, const NiFrustumPlanes &aPlanes) {
    return WithinFrustum(aCamera, aPlanes);
}
