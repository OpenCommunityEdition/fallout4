#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"

extern hkClass hkcdStaticTreeDefaultTreeStorage4Class;
extern hkClass hkcdStaticTreeDefaultTreeStorage5Class;
extern hkClass hkcdStaticTreeDefaultTreeStorage6Class;
extern hkClass hkcdStaticTreeDefaultTreeStorage32Class;

namespace hkcdStaticTree {

const hkClass &DefaultTreeStorage32::staticClass() {
    return hkcdStaticTreeDefaultTreeStorage32Class;
}

const hkClass &DefaultTreeStorage4::staticClass() {
    return hkcdStaticTreeDefaultTreeStorage4Class;
}

const hkClass &DefaultTreeStorage5::staticClass() {
    return hkcdStaticTreeDefaultTreeStorage5Class;
}

const hkClass &DefaultTreeStorage6::staticClass() {
    return hkcdStaticTreeDefaultTreeStorage6Class;
}

}  // namespace hkcdStaticTree
