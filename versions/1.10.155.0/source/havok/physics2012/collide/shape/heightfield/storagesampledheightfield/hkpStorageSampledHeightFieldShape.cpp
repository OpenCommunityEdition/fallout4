#include "havok/physics2012/collide/shape/heightfield/storagesampledheightfield/hkpstoragesampledheightfieldshape.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

int hkpStorageSampledHeightFieldShape::calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &arCalcSizeForSpuInput, int aiValue) const {
    return aiValue < 176 ? -1 : 176;
}
