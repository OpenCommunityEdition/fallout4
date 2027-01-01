#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"

extern hkClass hknpShapeTagCodecClass;

const hkClass &hknpShapeTagCodec::staticClass() {
    return hknpShapeTagCodecClass;
}
