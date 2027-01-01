#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics2012/dynamics/constraint/chain/hkpconstraintchaininstance.h"

void hkpConstraintChainInstance::addEntity(hkpEntity *apEntity) {
    if (m_chainedEntities.getSize() < 2 && !m_entities[m_chainedEntities.getSize()]) {
        m_entities[m_chainedEntities.getSize()] = apEntity;
        apEntity->addReference();
    }
    m_chainedEntities.pushBack(apEntity);
    apEntity->addReference();
}
