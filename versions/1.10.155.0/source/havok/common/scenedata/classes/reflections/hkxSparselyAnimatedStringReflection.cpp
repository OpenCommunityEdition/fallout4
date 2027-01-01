#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedstring.h"

extern hkClass hkxSparselyAnimatedStringClass;

const hkClass &hkxSparselyAnimatedString::staticClass() {
    return hkxSparselyAnimatedStringClass;
}
