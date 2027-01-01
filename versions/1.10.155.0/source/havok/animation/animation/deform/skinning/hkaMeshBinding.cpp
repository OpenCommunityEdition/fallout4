#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/deform/skinning/hkameshbinding.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"

hkaMeshBinding::hkaMeshBinding() {}

hkaMeshBinding::hkaMeshBinding(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                               m_mesh(aFinishLoadedObjectFlag), m_originalSkeletonName(aFinishLoadedObjectFlag),
                               m_name(aFinishLoadedObjectFlag), m_skeleton(aFinishLoadedObjectFlag), m_mappings(aFinishLoadedObjectFlag),
                               m_boneFromSkinMeshTransforms(aFinishLoadedObjectFlag) {}

hkaMeshBinding::~hkaMeshBinding() {
}
