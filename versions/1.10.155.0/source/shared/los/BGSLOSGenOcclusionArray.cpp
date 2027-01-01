#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bsmain/bsgeometryconstructor.h"
#include "shared/los/bgslosgenocclusionarray.h"

BGSLOSGenOcclusionArray::~BGSLOSGenOcclusionArray() {
    ClearOcclusionArray();
    ClearVoxelData();
    Dimensions.x = BSTPoint3<int, BSTPointDefaultOps<int> >::ZERO.x;
    Dimensions.y = BSTPoint3<int, BSTPointDefaultOps<int> >::ZERO.y;
    Dimensions.z = BSTPoint3<int, BSTPointDefaultOps<int> >::ZERO.z;
}

void BGSLOSGenOcclusionArray::Clear() {
    ClearOcclusionArray();
    ClearVoxelData();
    Dimensions.x = BSTPoint3<int, BSTPointDefaultOps<int> >::ZERO.x;
    Dimensions.y = BSTPoint3<int, BSTPointDefaultOps<int> >::ZERO.y;
    Dimensions.z = BSTPoint3<int, BSTPointDefaultOps<int> >::ZERO.z;
}

void BGSLOSGenOcclusionArray::SetVoxelFilledPartial(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint) {
    if ((pVoxelArray[arPoint.x][arPoint.y][arPoint.z] & 0x40) != 0)
        pVoxelArray[arPoint.x][arPoint.y][arPoint.z] = (pVoxelArray[arPoint.x][arPoint.y][arPoint.z] & 0x3F) | 0x80;
    else
        pVoxelArray[arPoint.x][arPoint.y][arPoint.z] |= 0x40;
}

void BGSLOSGenOcclusionArray::SetVoxelFilledFull(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint) {
    pVoxelArray[arPoint.x][arPoint.y][arPoint.z] = (pVoxelArray[arPoint.x][arPoint.y][arPoint.z] & 0x3F) | 0x80;
}

void BGSLOSGenOcclusionArray::CreateDebugGeometry(BSGeometryConstructor &arConstructor) const {
    if (bDrawOcclusionDebugGeometry) {
        if (pOcclusionArray)
            CreateOcclusionDebugGeometry(arConstructor);
        else if (pVoxelArray)
            CreateVoxelDebugGeometry(arConstructor);
    }
}
