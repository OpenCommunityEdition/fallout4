#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"
#include "shared/havok/cellhfcollision.local.h"

namespace {

hknpBSHeightFieldShape::hknpBSHeightFieldShape(const hknpHeightFieldShapeCinfo &cinfo, const float *apfHeightData,
                                               const unsigned short *apShapeTagData, float afOffset) : hknpHeightFieldShape(cinfo) {
    fOffset = afOffset;
    pfHeightData = apfHeightData;
    pShapeTags = apShapeTagData;
    m_xRes = cinfo.m_xRes;
    invZRes = cinfo.m_zRes - 1;
    buildMinMaxTree();
}

hknpBSHeightFieldShape::~hknpBSHeightFieldShape() {}

int hknpBSHeightFieldShape::calcSize() const {
    return 272;
}

}  // namespace
