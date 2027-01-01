#include <xmmintrin.h>
#include "bshavok/hknpuniquebodyidhitcollector.h"
#include "havok/common/base/math/vector/hkvector4f.h"

void hknpClosestUniqueBodyIdHitCollector::SetCenter(const hkVector4f &arCenter) {
    Center = arCenter;
}
