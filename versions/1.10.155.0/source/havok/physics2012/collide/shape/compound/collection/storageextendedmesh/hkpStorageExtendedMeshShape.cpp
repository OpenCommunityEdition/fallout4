#include "havok/physics2012/collide/shape/compound/collection/extendedmeshshape/hkpextendedmeshshape.h"
#include "havok/physics2012/collide/shape/compound/collection/storageextendedmesh/hkpstorageextendedmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpStorageExtendedMeshShape::MeshSubpartStorage::MeshSubpartStorage(hkFinishLoadedObjectFlag flag) :
    hkReferencedObject(flag),
    m_vertices(flag),
    m_indices8(flag),
    m_indices16(flag),
    m_indices32(flag),
    m_materialIndices(flag),
    m_materials(flag),
    m_namedMaterials(flag),
    m_materialIndices16(flag) {
}

hkpStorageExtendedMeshShape::ShapeSubpartStorage::ShapeSubpartStorage(hkFinishLoadedObjectFlag flag) :
    hkReferencedObject(flag),
    m_materialIndices(flag),
    m_materials(flag),
    m_materialIndices16(flag) {
}

hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(float afValue, int aiValue) : hkpExtendedMeshShape(afValue, aiValue) {}
