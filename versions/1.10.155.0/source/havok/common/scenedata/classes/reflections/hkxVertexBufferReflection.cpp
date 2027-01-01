#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"

extern hkClass hkxVertexBufferClass;
extern hkClass hkxVertexBufferVertexDataClass;

const hkClass &hkxVertexBuffer::VertexData::staticClass() {
    return hkxVertexBufferVertexDataClass;
}

const hkClass &hkxVertexBuffer::staticClass() {
    return hkxVertexBufferClass;
}
