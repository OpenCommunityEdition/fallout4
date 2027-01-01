#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxanimatedmatrix.h"

extern hkClass hkxAnimatedMatrixClass;

const hkClass &hkxAnimatedMatrix::staticClass() {
    return hkxAnimatedMatrixClass;
}
