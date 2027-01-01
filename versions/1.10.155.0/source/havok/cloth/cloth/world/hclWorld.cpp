#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/world/hclworld.h"

bool clothInstanceTimeIsMore(hclClothInstance *apHclClothInstance, hclClothInstance *apHclClothInstance2) {
    return apHclClothInstance2->m_stateTiming < apHclClothInstance->m_stateTiming;
}

void hclWorld::setOnTheFlyNotificationsEnabled(hkBool aBool) {
    m_onTheFlyNotifications = aBool;
}

hkBool hclWorld::getOnTheFlyNotificationsEnabled() const {
    return hkBool(m_onTheFlyNotifications);
}

void hclWorld::_checkForRaceConditions() const {}

void hclWorld::useLockedCache(bool abValue) {
    m_useLockedCache = abValue;
}
