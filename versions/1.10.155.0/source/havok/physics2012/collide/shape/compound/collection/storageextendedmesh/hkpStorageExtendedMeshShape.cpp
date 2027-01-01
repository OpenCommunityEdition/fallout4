#include "havok/physics2012/collide/shape/compound/collection/extendedmeshshape/hkpextendedmeshshape.h"
#include "havok/physics2012/collide/shape/compound/collection/storageextendedmesh/hkpstorageextendedmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkpStorageExtendedMeshShape::ShapeSubpartStorage::ShapeSubpartStorage(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                                      hkReferencedObject(aFinishLoadedObjectFlag),
                                                                      m_materialIndices(aFinishLoadedObjectFlag),
                                                                      m_materials(aFinishLoadedObjectFlag),
                                                                      m_materialIndices16(aFinishLoadedObjectFlag) {}

hkpStorageExtendedMeshShape::hkpStorageExtendedMeshShape(float afValue, int aiValue) : hkpExtendedMeshShape(afValue, aiValue) {}
