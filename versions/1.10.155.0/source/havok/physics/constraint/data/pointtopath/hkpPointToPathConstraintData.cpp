#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"

void hkpPointToPathConstraintData::calcPivot(const hkTransformf &arTransformf, hkVector4f &arVector4f) const {
    arVector4f.setTransformedPos(arTransformf, m_transform_OS_KS[0].getTranslation());
}
