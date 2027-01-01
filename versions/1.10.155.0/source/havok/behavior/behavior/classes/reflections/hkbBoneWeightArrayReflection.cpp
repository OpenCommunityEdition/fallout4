#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbBoneWeightArrayClass;

const hkClass &hkbBoneWeightArray::staticClass() {
    return hkbBoneWeightArrayClass;
}
