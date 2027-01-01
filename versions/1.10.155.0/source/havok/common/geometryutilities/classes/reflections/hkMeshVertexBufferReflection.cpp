#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"

extern hkClass hkVertexFormatClass;
extern hkClass hkVertexFormatElementClass;
extern hkClass hkMeshVertexBufferClass;

const hkClass &hkMeshVertexBuffer::staticClass() {
    return hkMeshVertexBufferClass;
}

const hkClass &hkVertexFormat::Element::staticClass() {
    return hkVertexFormatElementClass;
}

const hkClass &hkVertexFormat::staticClass() {
    return hkVertexFormatClass;
}
