#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"

extern hkClass hkcdStaticTreeDynamicStorage4Class;
extern hkClass hkcdStaticTreeDynamicStorage5Class;
extern hkClass hkcdStaticTreeDynamicStorage6Class;
extern hkClass hkcdStaticTreeDynamicStorage32Class;

namespace hkcdStaticTree {

const hkClass &DynamicStorage32::staticClass() {
    return hkcdStaticTreeDynamicStorage32Class;
}

const hkClass &DynamicStorage4::staticClass() {
    return hkcdStaticTreeDynamicStorage4Class;
}

const hkClass &DynamicStorage5::staticClass() {
    return hkcdStaticTreeDynamicStorage5Class;
}

const hkClass &DynamicStorage6::staticClass() {
    return hkcdStaticTreeDynamicStorage6Class;
}

}  // namespace hkcdStaticTree
