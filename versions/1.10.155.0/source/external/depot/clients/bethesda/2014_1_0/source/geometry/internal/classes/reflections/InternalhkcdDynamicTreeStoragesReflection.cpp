#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"

extern hkClass hkcdDynamicTreeDynamicStoragePtrClass;
extern hkClass hkcdDynamicTreeDynamicStorage32Class;
extern hkClass hkcdDynamicTreeDynamicStorage16Class;
extern hkClass hkcdDynamicTreeDynamicStorageInt16Class;

namespace hkcdDynamicTree {

const hkClass &DynamicStorage16::staticClass() {
    return hkcdDynamicTreeDynamicStorage16Class;
}

const hkClass &DynamicStorage32::staticClass() {
    return hkcdDynamicTreeDynamicStorage32Class;
}

const hkClass &DynamicStorageInt16::staticClass() {
    return hkcdDynamicTreeDynamicStorageInt16Class;
}

const hkClass &DynamicStoragePtr::staticClass() {
    return hkcdDynamicTreeDynamicStoragePtrClass;
}

}  // namespace hkcdDynamicTree
