#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"

extern hkClass hkcdStaticTreeDefaultTreeStorage5Class;
extern hkClass hkcdStaticTreeDefaultTreeStorage6Class;
extern hkClass hkcdStaticTreeDefaultTreeStorage32Class;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class;
extern const hkClass hkcdStaticTreeDefaultTreeStorage4Class;
extern const hkClass hkcdStaticTreeDynamicStorage32Class;
extern const hkClass hkAabbClass;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class;
extern const hkClass hkcdStaticTreeDynamicStorage4Class;
extern const hkClass hkcdStaticTreeDynamicStorage5Class;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class;
extern const hkClass hkcdStaticTreeDynamicStorage6Class;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class;

namespace hkcdStaticTree {

const hkClass &DefaultTreeStorage32::staticClass() {
    return hkcdStaticTreeDefaultTreeStorage32Class;
}

}  // namespace hkcdStaticTree

const hkClass hkcdStaticTreeDefaultTreeStorage4Class("hkcdStaticTreeDefaultTreeStorage4",
    &hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class, sizeof(hkcdStaticTree::DefaultTreeStorage4), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

namespace hkcdStaticTree {

const hkClass &DefaultTreeStorage5::staticClass() {
    return hkcdStaticTreeDefaultTreeStorage5Class;
}

const hkClass &DefaultTreeStorage6::staticClass() {
    return hkcdStaticTreeDefaultTreeStorage6Class;
}

}  // namespace hkcdStaticTree

const hkInternalClassMember hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32_typenameClass_Members[] = {
    { "domain", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32",
    &hkcdStaticTreeDynamicStorage32Class, sizeof(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage32>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32_typenameClass_Members), 1, 0, 0, 0, 0);

const hkInternalClassMember hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4_typenameClass_Members[] = {
    { "domain", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4",
    &hkcdStaticTreeDynamicStorage4Class, sizeof(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4_typenameClass_Members), 1, 0, 0, 0, 0);

const hkInternalClassMember hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5_typenameClass_Members[] = {
    { "domain", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5",
    &hkcdStaticTreeDynamicStorage5Class, sizeof(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5_typenameClass_Members), 1, 0, 0, 0, 0);

const hkInternalClassMember hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6_typenameClass_Members[] = {
    { "domain", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6",
    &hkcdStaticTreeDynamicStorage6Class, sizeof(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6_typenameClass_Members), 1, 0, 0, 0, 0);
