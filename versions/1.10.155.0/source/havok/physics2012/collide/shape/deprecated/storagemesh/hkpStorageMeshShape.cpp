#include "havok/physics2012/collide/shape/deprecated/mesh/hkpmeshshape.h"
#include "havok/physics2012/collide/shape/deprecated/storagemesh/hkpstoragemeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpStorageMeshShape::SubpartStorage::SubpartStorage(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                    hkReferencedObject(aFinishLoadedObjectFlag), m_vertices(aFinishLoadedObjectFlag),
                                                    m_indices16(aFinishLoadedObjectFlag), m_indices32(aFinishLoadedObjectFlag),
                                                    m_materialIndices(aFinishLoadedObjectFlag), m_materials(aFinishLoadedObjectFlag),
                                                    m_materialIndices16(aFinishLoadedObjectFlag) {}

hkpStorageMeshShape::hkpStorageMeshShape(float afValue, int aiValue) : hkpMeshShape(afValue, aiValue) {}
