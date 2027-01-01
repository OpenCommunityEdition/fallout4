#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/mesh/hkxindexbuffer.h"

extern hkClass hkxIndexBufferClass;

const hkClass &hkxIndexBuffer::staticClass() {
    return hkxIndexBufferClass;
}
