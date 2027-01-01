#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedenum.h"

extern hkClass hkxEnumClass;
extern hkClass hkxEnumItemClass;
extern hkClass hkxSparselyAnimatedEnumClass;

const hkClass &hkxEnum::Item::staticClass() {
    return hkxEnumItemClass;
}

const hkClass &hkxEnum::staticClass() {
    return hkxEnumClass;
}

const hkClass &hkxSparselyAnimatedEnum::staticClass() {
    return hkxSparselyAnimatedEnumClass;
}
