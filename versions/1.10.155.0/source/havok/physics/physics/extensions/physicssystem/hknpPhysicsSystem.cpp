#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

void hknpPhysicsSystemData::checkConsistency() const {}

void hknpPhysicsSystemData::removeMaterial(hknpMaterialId materialId) {
    if (materialId.value() == 65535)
        return;
    int id = materialId.value();
    hknpMaterialId lastId(static_cast<int>(static_cast<unsigned short>(m_materials.getSize() - 1)));
    for (int i = m_bodyCinfos.getSize() - 1; i >= 0; --i) {
        if (m_bodyCinfos[i].m_materialId == lastId)
            m_bodyCinfos[i].m_materialId = materialId;
    }
    m_materials.removeAt(id);
}
