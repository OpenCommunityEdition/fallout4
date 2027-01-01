#include "havok/cloth/setup/state/hclclothstatesetupobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/setup/operator/hcloperatorsetupobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclClothStateSetupObject::hclClothStateSetupObject(const char *apString) : m_name(apString) {}

hclClothStateSetupObject::hclClothStateSetupObject() : m_name(0) {}

void hclClothStateSetupObject::addOperatorSetupObject(const hclOperatorSetupObject *apHclOperatorSetupObject) {
    apHclOperatorSetupObject->addReference();
    m_operatorSetupObjects.pushBack(apHclOperatorSetupObject);
}
