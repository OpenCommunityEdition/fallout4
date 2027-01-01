#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclClothData::hclClothData(const char *apString) : m_name(apString) {}

hclClothData::Platform hclClothData::getThisPlatform() {
    return HCL_PLATFORM_X64;
}

void hclClothData::addAction(const hclAction *apHclAction) {
    apHclAction->addReference();
    m_actions.pushBack(apHclAction);
}
