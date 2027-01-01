#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"

extern hkClass hkcdDynamicTreeDefaultTreePtrStorageClass;
extern hkClass hkcdDynamicTreeDefaultTree48StorageClass;
extern hkClass hkcdDynamicTreeDefaultTree32StorageClass;
extern hkClass hkcdDynamicTreeDefaultTreeInt16StorageClass;

namespace hkcdDynamicTree {

const hkClass &DefaultTree32Storage::staticClass() {
    return hkcdDynamicTreeDefaultTree32StorageClass;
}

const hkClass &DefaultTree48Storage::staticClass() {
    return hkcdDynamicTreeDefaultTree48StorageClass;
}

const hkClass &DefaultTreeInt16Storage::staticClass() {
    return hkcdDynamicTreeDefaultTreeInt16StorageClass;
}

const hkClass &DefaultTreePtrStorage::staticClass() {
    return hkcdDynamicTreeDefaultTreePtrStorageClass;
}

}  // namespace hkcdDynamicTree
