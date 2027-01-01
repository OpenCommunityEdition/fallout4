#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedbool.h"

extern hkClass hkxSparselyAnimatedBoolClass;

const hkClass &hkxSparselyAnimatedBool::staticClass() {
    return hkxSparselyAnimatedBoolClass;
}
