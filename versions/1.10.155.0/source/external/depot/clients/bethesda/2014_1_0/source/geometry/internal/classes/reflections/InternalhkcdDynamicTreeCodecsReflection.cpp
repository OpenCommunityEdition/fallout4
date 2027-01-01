#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"

extern hkClass hkcdDynamicTreeCodecRawUlongClass;
extern hkClass hkcdDynamicTreeCodecRawUintClass;
extern hkClass hkcdDynamicTreeCodec32Class;
extern hkClass hkcdDynamicTreeCodec18Class;
extern hkClass hkcdDynamicTreeCodecInt16Class;
extern hkClass hkcdDynamicTreeCodecInt16IntAabbClass;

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
