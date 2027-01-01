#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothpose.h"

extern hkClass hclSimClothPoseClass;

const hkClass &hclSimClothPose::staticClass() {
    return hclSimClothPoseClass;
}
