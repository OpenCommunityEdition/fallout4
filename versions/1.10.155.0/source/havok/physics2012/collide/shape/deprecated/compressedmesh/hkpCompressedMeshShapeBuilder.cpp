#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics2012/collide/shape/deprecated/compressedmesh/hkpcompressedmeshshape.h"
#include "havok/source/physics2012/collide/shape/deprecated/compressedmesh/hkpcompressedmeshshapebuilder.h"

void hkpCompressedMeshShapeBuilder::addMaterial(hkpCompressedMeshShape::Chunk &arChunk, int aiValue) {
    if (m_mesh->m_materialType.val() == 4)
        m_mesh->m_materials.pushBack(aiValue);
    else if (m_mesh->m_materialType.val() == 3)
        m_mesh->m_materials16.pushBack(static_cast<unsigned short>(aiValue));
    else if (m_mesh->m_materialType.val() == 2)
        m_mesh->m_materials8.pushBack(static_cast<unsigned char>(aiValue));
    else if (arChunk.m_materialInfo == 0xFFFFFFFF && m_mesh->m_materialType.val() == 1)
        arChunk.m_materialInfo = aiValue;
}

void hkpCompressedMeshShapeBuilder::snapGeometry(hkGeometry &arGeometry, float afValue) {
    for (int i = 0; i < arGeometry.m_vertices.getSize(); ++i)
        snapToGrid(arGeometry.m_vertices[i], afValue);
}
