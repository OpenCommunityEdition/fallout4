#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"

extern hkClass hkcdDynamicTreeDynamicStoragePtrClass;
extern hkClass hkcdDynamicTreeDynamicStorage32Class;
extern hkClass hkcdDynamicTreeDynamicStorage16Class;
extern hkClass hkcdDynamicTreeDynamicStorageInt16Class;
extern const hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class;
extern const hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class;
extern const hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass;
extern const hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass;
extern const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass;
extern const hkClass hkcdDynamicTreeAnisotropicMetricClass;
extern const hkClass hkcdDynamicTreeCodec32Class;
extern const hkClass hkcdDynamicTreeCodecInt16Class;
extern const hkClass hkcdDynamicTreeCodecRawUintClass;
extern const hkClass hkcdDynamicTreeCodecRawUlongClass;

const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32Class("hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodec32",
    &hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class,
    sizeof(hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16Class("hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecInt16", &hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class, sizeof(hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUintClass("hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUint", &hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass, sizeof(hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
const hkClass hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlongClass("hkcdDynamicTreeDefaultDynamicStoragehkcdDynamicTreeCodecRawUlong", &hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass, sizeof(hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

const hkInternalClassMember hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32_typenameClass_Members[] = {
    { "nodes", &hkcdDynamicTreeCodec32Class, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 0, 0 },
    { "firstFree", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32Class("hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32", &hkcdDynamicTreeAnisotropicMetricClass, sizeof(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::Codec32>), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodec32_typenameClass_Members), 2, 0, 0, 0, 0);

const hkInternalClassMember hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16_typenameClass_Members[] = {
    { "nodes", &hkcdDynamicTreeCodecInt16Class, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE, 0,
        0 },
    { "firstFree", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16Class("hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16", &hkcdDynamicTreeAnisotropicMetricClass, sizeof(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecInt16>), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecInt16_typenameClass_Members), 2, 0, 0, 0, 0);

const hkInternalClassMember hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint_typenameClass_Members[] = {
    { "nodes", &hkcdDynamicTreeCodecRawUintClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE,
        0, 0 },
    { "firstFree", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUintClass("hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint", &hkcdDynamicTreeAnisotropicMetricClass, sizeof(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUint_typenameClass_Members), 2, 0, 0, 0, 0);

const hkInternalClassMember hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_typenameClass_Members[] = {
    { "nodes", &hkcdDynamicTreeCodecRawUlongClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, hkClassMember::FLAGS_NONE,
        0, 0 },
    { "firstFree", 0, 0, hkClassMember::TYPE_ULONG, hkClassMember::TYPE_VOID, 0, hkClassMember::FLAGS_NONE, 16, 0 },
};

const hkClass hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlongClass("hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong", &hkcdDynamicTreeAnisotropicMetricClass, sizeof(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUlong>), 0, 0, 0, 0, reinterpret_cast<const hkClassMember *>(hkcdDynamicTreeDynamicStorage0hkcdDynamicTreeAnisotropicMetrichkcdDynamicTreeCodecRawUlong_typenameClass_Members), 2, 0, 0, 0, 0);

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
