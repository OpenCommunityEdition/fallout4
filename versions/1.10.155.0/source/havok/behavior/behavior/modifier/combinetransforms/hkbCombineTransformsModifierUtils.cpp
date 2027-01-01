#include "havok/behavior/behavior/modifier/combinetransforms/hkbcombinetransformsmodifierutils.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

void hkbCombineTransformsModifierUtils::multiply(const hkVector4f &ta, const hkQuaternionf &qa, const hkVector4f &tb,
    const hkQuaternionf &qb, hkVector4f &tOut, hkQuaternionf &qOut) {
    hkVector4f rotated;
    rotated.setRotatedDir(qa, tb);
    tOut.setAdd(ta, *reinterpret_cast<const hkSimdFloat32 *>(&rotated));
    qOut.setMul(qa, qb);
}
