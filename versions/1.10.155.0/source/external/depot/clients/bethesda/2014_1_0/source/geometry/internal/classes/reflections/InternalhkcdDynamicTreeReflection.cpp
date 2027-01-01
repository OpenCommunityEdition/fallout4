#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"

extern hkClass hkcdDynamicTreeDefaultTree48StorageClass;
extern hkClass hkcdDynamicTreeDefaultTree32StorageClass;
extern hkClass hkcdDynamicTreeDefaultTreeInt16StorageClass;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass;
extern const hkClass hkcdDynamicTreeDefaultTreePtrStorageClass;
extern const hkClass hkcdDynamicTreeDynamicStorage16Class;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class;
extern const hkClass hkcdDynamicTreeDynamicStorage32Class;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class;
extern const hkClass hkcdDynamicTreeDynamicStorageInt16Class;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class;
extern const hkClass hkcdDynamicTreeDynamicStoragePtrClass;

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

}  // namespace hkcdDynamicTree

const hkClass hkcdDynamicTreeDefaultTreePtrStorageClass("hkcdDynamicTreeDefaultTreePtrStorage",
    &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass, sizeof(hkcdDynamicTree::DefaultTreePtrStorage), 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0);

const hkInternalClassMember hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16_typenameClass_Members[] = {
    { "numLeaves", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 24, 0 },
    { "path", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 28, 0 },
    { "root", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 32, 0 },
};

const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class("hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16",
    &hkcdDynamicTreeDynamicStorage16Class, sizeof(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16_typenameClass_Members), 3, 0, 0, 0, 0);

const hkInternalClassMember hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32_typenameClass_Members[] = {
    { "numLeaves", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 24, 0 },
    { "path", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 28, 0 },
    { "root", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 32, 0 },
};

const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class("hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32",
    &hkcdDynamicTreeDynamicStorage32Class, sizeof(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32_typenameClass_Members), 3, 0, 0, 0, 0);

const hkInternalClassMember hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16_typenameClass_Members[] = {
    { "numLeaves", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 24, 0 },
    { "path", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 28, 0 },
    { "root", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 32, 0 },
};

const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class("hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16",
    &hkcdDynamicTreeDynamicStorageInt16Class, sizeof(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorageInt16>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16_typenameClass_Members), 3, 0, 0, 0, 0);

const hkInternalClassMember hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr_typenameClass_Members[] = {
    { "numLeaves", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 24, 0 },
    { "path", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 28, 0 },
    { "root", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 32, 0 },
};

const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass("hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr",
    &hkcdDynamicTreeDynamicStoragePtrClass, sizeof(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr_typenameClass_Members), 3, 0, 0, 0, 0);
