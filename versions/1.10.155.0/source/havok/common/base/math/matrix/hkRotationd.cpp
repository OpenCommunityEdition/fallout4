#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"

void hkRotationd::setAxisAngle(const hkVector4d &axis, const hkSimdDouble64 &angle) {
    hkQuaterniond kQuaterniond;
    kQuaterniond.setAxisAngle(axis, angle);
    set(kQuaterniond);
}
