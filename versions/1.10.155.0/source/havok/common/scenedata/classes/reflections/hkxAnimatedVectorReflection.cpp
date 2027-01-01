#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxanimatedvector.h"

extern hkClass hkxAnimatedVectorClass;

const hkClass &hkxAnimatedVector::staticClass() {
    return hkxAnimatedVectorClass;
}
