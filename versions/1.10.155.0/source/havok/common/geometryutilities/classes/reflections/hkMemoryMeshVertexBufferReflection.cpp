#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshvertexbuffer.h"

extern hkClass hkMemoryMeshVertexBufferClass;

const hkClass &hkMemoryMeshVertexBuffer::staticClass() {
    return hkMemoryMeshVertexBufferClass;
}
