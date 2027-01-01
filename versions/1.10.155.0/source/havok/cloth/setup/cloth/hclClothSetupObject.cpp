#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/simcloth/hclsimclothsetupobject.h"
#include "havok/cloth/setup/state/hclclothstatesetupobject.h"
#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/setup/cloth/hclclothsetupobject.h"
#include "havok/source/cloth/setup/operator/hcloperatorsetupobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclClothSetupObject::hclClothSetupObject(const char *apString) : m_name(apString) {}

void hclClothSetupObject::addClothStateSetupObject(const hclClothStateSetupObject *apHclClothStateSetupObject) {
    apHclClothStateSetupObject->addReference();
    m_clothStateSetupObjects.pushBack(apHclClothStateSetupObject);
}

void hclClothSetupObject::addBufferSetupObject(const hclBufferSetupObject *apHclBufferSetupObject) {
    apHclBufferSetupObject->addReference();
    m_bufferSetupObjects.pushBack(apHclBufferSetupObject);
}

void hclClothSetupObject::addSimClothSetupObject(const hclSimClothSetupObject *apHclSimClothSetupObject) {
    apHclSimClothSetupObject->addReference();
    m_simClothSetupObjects.pushBack(apHclSimClothSetupObject);
}

void hclClothSetupObject::addTransformSetSetupObject(const hclTransformSetSetupObject *apHclTransformSetSetupObject) {
    apHclTransformSetSetupObject->addReference();
    m_transformSetSetupObjects.pushBack(apHclTransformSetSetupObject);
}

void hclClothSetupObject::addOperatorSetupObject(const hclOperatorSetupObject *apHclOperatorSetupObject) {
    apHclOperatorSetupObject->addReference();
    m_operatorSetupObjects.pushBack(apHclOperatorSetupObject);
}
