#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

extern hkClass hkRootLevelContainerClass;
extern hkClass hkRootLevelContainerNamedVariantClass;

const hkClass &hkRootLevelContainer::NamedVariant::staticClass() {
    return hkRootLevelContainerNamedVariantClass;
}

const hkClass &hkRootLevelContainer::staticClass() {
    return hkRootLevelContainerClass;
}
