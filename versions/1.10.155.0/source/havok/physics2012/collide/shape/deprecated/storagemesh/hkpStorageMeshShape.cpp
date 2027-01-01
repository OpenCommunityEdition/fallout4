#include "havok/physics2012/collide/shape/deprecated/mesh/hkpmeshshape.h"
#include "havok/physics2012/collide/shape/deprecated/storagemesh/hkpstoragemeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpStorageMeshShape::SubpartStorage::SubpartStorage(hkFinishLoadedObjectFlag flag) :
    hkReferencedObject(flag),
    m_vertices(flag),
    m_indices16(flag),
    m_indices32(flag),
    m_materialIndices(flag),
    m_materials(flag),
    m_materialIndices16(flag) {
}

hkpStorageMeshShape::hkpStorageMeshShape(float afValue, int aiValue) : hkpMeshShape(afValue, aiValue) {}
