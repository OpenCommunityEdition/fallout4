#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/visualize/shape/hkdisplaymesh.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

extern hkClass hkMeshBodyClass;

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

void hkForwardingDisplayGeometryBuilder::buildDisplayGeometries(const hkReferencedObject *apReferencedObject,
                                                                hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &arArray) {
    if (hkMeshBodyClass.isSuperClass(*hkSingleton<hkBuiltinTypeRegistry>::s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(apReferencedObject)))
        arArray.pushBack(new hkDisplayMesh((hkMeshBody *)apReferencedObject));
}
