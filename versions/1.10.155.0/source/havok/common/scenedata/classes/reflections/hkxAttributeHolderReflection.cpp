#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxattributeholder.h"

extern hkClass hkxAttributeHolderClass;

const hkClass &hkxAttributeHolder::staticClass() {
    return hkxAttributeHolderClass;
}
