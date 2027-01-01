#include <xmmintrin.h>
#include "havok/animation/animation/rig/hkaposematchingutility.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkaPoseMatchingUtility::hkaPoseMatchingUtility(short asValue, short asValue2, short asValue3, const hkVector4f &arVector4f) {
    m_rootBoneIdx = asValue;
    m_otherBoneIdx = asValue2;
    m_anotherBoneIdx = asValue3;
    m_rotationAxis = arVector4f;
}
