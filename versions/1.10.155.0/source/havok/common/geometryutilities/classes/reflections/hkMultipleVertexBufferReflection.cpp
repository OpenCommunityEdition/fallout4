#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/multiplevertexbuffer/hkmultiplevertexbuffer.h"

extern hkClass hkMultipleVertexBufferClass;
extern hkClass hkMultipleVertexBufferVertexBufferInfoClass;
extern hkClass hkMultipleVertexBufferElementInfoClass;
extern hkClass hkMultipleVertexBufferLockedElementClass;

const hkClass &hkMultipleVertexBuffer::VertexBufferInfo::staticClass() {
    return hkMultipleVertexBufferVertexBufferInfoClass;
}

const hkClass &hkMultipleVertexBuffer::ElementInfo::staticClass() {
    return hkMultipleVertexBufferElementInfoClass;
}

const hkClass &hkMultipleVertexBuffer::LockedElement::staticClass() {
    return hkMultipleVertexBufferLockedElementClass;
}

const hkClass &hkMultipleVertexBuffer::staticClass() {
    return hkMultipleVertexBufferClass;
}
