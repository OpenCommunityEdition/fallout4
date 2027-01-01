#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"

extern hkClass hkcdStaticTreeDynamicStorage5Class;
extern hkClass hkcdStaticTreeDynamicStorage6Class;
extern hkClass hkcdStaticTreeDynamicStorage32Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class;
extern const hkClass hkcdStaticTreeDynamicStorage4Class;
extern const hkClass hkcdStaticTreeCodec3Axis4Class;
extern const hkClass hkcdStaticTreeCodec3Axis5Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class;
extern const hkClass hkcdStaticTreeCodec3Axis6Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class;
extern const hkClass hkcdStaticTreeCodecRawClass;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass;

namespace hkcdStaticTree {

const hkClass &DynamicStorage32::staticClass() {
    return hkcdStaticTreeDynamicStorage32Class;
}

}  // namespace hkcdStaticTree

const hkClass hkcdStaticTreeDynamicStorage4Class("hkcdStaticTreeDynamicStorage4",
    &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class, sizeof(hkcdStaticTree::DynamicStorage4), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

namespace hkcdStaticTree {

const hkClass &DynamicStorage5::staticClass() {
    return hkcdStaticTreeDynamicStorage5Class;
}

const hkClass &DynamicStorage6::staticClass() {
    return hkcdStaticTreeDynamicStorage6Class;
}

}  // namespace hkcdStaticTree

const hkInternalClassMember hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_typenameClass_Members[] = {
    { "nodes", &hkcdStaticTreeCodec3Axis4Class, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 0,
        0 },
};

const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class("hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4", 0,
    sizeof(hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_typenameClass_Members), 1, 0, 0, 0, 0);

const hkInternalClassMember hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_typenameClass_Members[] = {
    { "nodes", &hkcdStaticTreeCodec3Axis5Class, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 0,
        0 },
};

const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class("hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5", 0,
    sizeof(hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_typenameClass_Members), 1, 0, 0, 0, 0);

const hkInternalClassMember hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_typenameClass_Members[] = {
    { "nodes", &hkcdStaticTreeCodec3Axis6Class, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 0,
        0 },
};

const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class("hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6", 0,
    sizeof(hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_typenameClass_Members), 1, 0, 0, 0, 0);

const hkInternalClassMember hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_typenameClass_Members[] = {
    { "nodes", &hkcdStaticTreeCodecRawClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 0, 0 },
};

const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass("hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw", 0,
    sizeof(hkcdStaticTree::DynamicStorage<hkcdStaticTree::CodecRaw>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_typenameClass_Members), 1, 0, 0, 0, 0);
