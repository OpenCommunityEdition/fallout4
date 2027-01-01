#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedint.h"

extern hkClass hkxSparselyAnimatedIntClass;

const hkClass &hkxSparselyAnimatedInt::staticClass() {
    return hkxSparselyAnimatedIntClass;
}
