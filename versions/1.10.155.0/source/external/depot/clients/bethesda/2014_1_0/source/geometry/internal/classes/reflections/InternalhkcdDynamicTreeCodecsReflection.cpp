#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"

extern hkClass hkcdDynamicTreeCodecRawUlongClass;
extern hkClass hkcdDynamicTreeCodecRawUintClass;
extern hkClass hkcdDynamicTreeCodec32Class;
extern hkClass hkcdDynamicTreeCodec18Class;
extern hkClass hkcdDynamicTreeCodecInt16Class;
extern hkClass hkcdDynamicTreeCodecInt16IntAabbClass;
extern const hkClass hkcdDynamicTreeCodecRawunsignedintClass;
extern const hkClass hkcdDynamicTreeCodecRawunsignedlongClass;

namespace hkcdDynamicTree {

const hkClass &Codec18::staticClass() {
    return hkcdDynamicTreeCodec18Class;
}

const hkClass &Codec32::staticClass() {
    return hkcdDynamicTreeCodec32Class;
}

const hkClass &CodecInt16::IntAabb::staticClass() {
    return hkcdDynamicTreeCodecInt16IntAabbClass;
}

const hkClass &CodecInt16::staticClass() {
    return hkcdDynamicTreeCodecInt16Class;
}

const hkClass &CodecRawUint::staticClass() {
    return hkcdDynamicTreeCodecRawUintClass;
}

const hkClass &CodecRawUlong::staticClass() {
    return hkcdDynamicTreeCodecRawUlongClass;
}

}  // namespace hkcdDynamicTree

const hkClass hkcdDynamicTreeCodecRawunsignedintClass("hkcdDynamicTreeCodecRawunsignedint", 0,
    sizeof(hkcdDynamicTree::CodecRaw<unsigned int>), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdDynamicTree::CodecRaw<unsigned int>::Members), 3, 0, 0, 0, 0);

const hkClass hkcdDynamicTreeCodecRawunsignedlongClass("hkcdDynamicTreeCodecRawunsignedlong", 0, 64, 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hkcdDynamicTree::CodecRaw<unsigned __int64>::Members), 3, 0, 0, 0, 0);
