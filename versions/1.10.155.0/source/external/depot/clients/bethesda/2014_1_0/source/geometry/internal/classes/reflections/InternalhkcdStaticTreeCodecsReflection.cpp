#include "havok/common/base/reflection/hkclass.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"

extern hkClass hkcdStaticTreeCodec3AxisClass;
extern hkClass hkcdStaticTreeCodec3Axis4Class;
extern hkClass hkcdStaticTreeCodec3Axis5Class;
extern hkClass hkcdStaticTreeCodec3Axis6Class;
extern hkClass hkcdStaticTreeCodecRawClass;

namespace hkcdStaticTree {

const hkClass &Codec3Axis::staticClass() {
    return hkcdStaticTreeCodec3AxisClass;
}

const hkClass &Codec3Axis4::staticClass() {
    return hkcdStaticTreeCodec3Axis4Class;
}

const hkClass &Codec3Axis5::staticClass() {
    return hkcdStaticTreeCodec3Axis5Class;
}

const hkClass &Codec3Axis6::staticClass() {
    return hkcdStaticTreeCodec3Axis6Class;
}

const hkClass &CodecRaw::staticClass() {
    return hkcdStaticTreeCodecRawClass;
}

}  // namespace hkcdStaticTree
