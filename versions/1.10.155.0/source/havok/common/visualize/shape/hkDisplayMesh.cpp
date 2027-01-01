#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/visualize/shape/hkdisplaymesh.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkMeshBody *hkDisplayMesh::getMesh() const {
    return m_mesh;
}

void hkDisplayMesh::buildGeometry() {}

void hkDisplayMesh::getWireframeGeometry(hkArrayBase<hkVector4f> &arArrayBase, hkMemoryAllocator &arMemoryAllocator) {}

int hkDisplayMesh::getSeriaizedMeshDataSize() const {
    return m_meshAsTagfile.getSize();
}

const char *hkDisplayMesh::getSeriaizedMeshData() const {
    return &m_meshAsTagfile[0];
}
