#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"

hknpModifierManager::~hknpModifierManager() {}

void hknpModifierManager::setCollisionFilter(hknpCollisionFilter *apHknpCollisionFilter) {
    m_collisionFilter = apHknpCollisionFilter;
}

void hknpModifierManager::checkConsistency() {}
