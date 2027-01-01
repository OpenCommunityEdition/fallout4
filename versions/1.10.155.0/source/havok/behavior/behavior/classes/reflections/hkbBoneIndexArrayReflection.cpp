#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"

extern hkClass hkbBoneIndexArrayClass;

const hkClass &hkbBoneIndexArray::staticClass() {
    return hkbBoneIndexArrayClass;
}
