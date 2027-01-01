#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"

hkxMesh::hkxMesh(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                 m_sections(aFinishLoadedObjectFlag), m_userChannelInfos(aFinishLoadedObjectFlag) {}

void hkxMesh::collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &arArray) const {
    for (int i = 0; i < m_sections.getSize(); ++i)
        m_sections[i]->collectVertexPositions(arArray);
}
