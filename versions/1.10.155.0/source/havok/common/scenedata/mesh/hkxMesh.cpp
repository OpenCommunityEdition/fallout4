#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"

hkxMesh::hkxMesh(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                 m_sections(aFinishLoadedObjectFlag), m_userChannelInfos(aFinishLoadedObjectFlag) {}

hkxMesh::~hkxMesh() {
}

void hkxMesh::collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &arArray) const {
    for (int i = 0; i < m_sections.getSize(); ++i)
        m_sections[i]->collectVertexPositions(arArray);
}

void hkxMesh::appendGeometry(hkGeometry &geometryInOut, hkArray<hkxMaterial *, hkContainerHeapAllocator> *materialsInOut) const {
    int materialIndex = -1;
    for (int i = 0; i < m_sections.getSize(); ++i) {
        int vertexBase = geometryInOut.m_vertices.getSize();
        if (materialsInOut) {
            hkxMaterial *material = m_sections[i]->m_material.val();
            materialIndex = materialsInOut->indexOf(material);
            if (materialIndex == -1) {
                materialIndex = materialsInOut->getSize();
                materialsInOut->pushBack(material);
            }
        }
        hkGeometry sectionGeometry;
        m_sections[i]->appendGeometry(sectionGeometry, materialIndex);
        for (int j = 0; j < sectionGeometry.m_triangles.getSize(); ++j) {
            sectionGeometry.m_triangles[j].m_a += vertexBase;
            sectionGeometry.m_triangles[j].m_b += vertexBase;
            sectionGeometry.m_triangles[j].m_c += vertexBase;
        }
        geometryInOut.m_vertices.insertAt(vertexBase, sectionGeometry.m_vertices.begin(), sectionGeometry.m_vertices.getSize());
        geometryInOut.m_triangles.insertAt(geometryInOut.m_triangles.getSize(), sectionGeometry.m_triangles.begin(),
            sectionGeometry.m_triangles.getSize());
    }
}
