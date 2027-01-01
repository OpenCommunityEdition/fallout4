#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"

extern hkClass hclClothDataClass;

const hkClass &hclClothData::staticClass() {
    return hclClothDataClass;
}
