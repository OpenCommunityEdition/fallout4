#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"

hknpModifierManager::ModifierEntries::ModifierEntries() {
    m_allEnablingFlags = 0;
    m_numModifiers = 0;
    m_entries[0].m_enablingFlags.clear();
    m_entries[1].m_enablingFlags.clear();
    m_entries[2].m_enablingFlags.clear();
    m_entries[3].m_enablingFlags.clear();
    m_entries[4].m_enablingFlags.clear();
    m_entries[5].m_enablingFlags.clear();
    m_entries[6].m_enablingFlags.clear();
    m_entries[7].m_enablingFlags.clear();
}

hknpModifierManager::~hknpModifierManager() {}

void hknpModifierManager::setCollisionFilter(hknpCollisionFilter *apHknpCollisionFilter) {
    m_collisionFilter = apHknpCollisionFilter;
}

void hknpModifierManager::checkConsistency() {}
