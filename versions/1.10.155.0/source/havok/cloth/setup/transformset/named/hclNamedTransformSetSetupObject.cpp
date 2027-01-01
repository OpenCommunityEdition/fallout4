#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/cloth/setup/execution/hclclothsetupexecution.h"
#include "havok/source/cloth/setup/transformset/named/hclnamedtransformsetsetupobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclNamedTransformSetSetupObject::hclNamedTransformSetSetupObject() : m_name(0), m_skelName(0) {
    m_transformSet = 0;
}

hclNamedTransformSetSetupObject::~hclNamedTransformSetSetupObject() {
    if (m_transformSet)
        m_transformSet->removeReference();
}

void hclNamedTransformSetSetupObject::setName(const char *apString) {
    m_name = apString;
}

void hclNamedTransformSetSetupObject::setSkeletonName(const char *apString) {
    m_skelName = apString;
}

void hclNamedTransformSetSetupObject::setWrappedTransformSetSetupObject(const hclTransformSetSetupObject *apHclTransformSetSetupObject) {
    if (apHclTransformSetSetupObject)
        apHclTransformSetSetupObject->addReference();
    if (m_transformSet)
        m_transformSet->removeReference();
    m_transformSet = apHclTransformSetSetupObject;
}

const hclTransformSetSetupObject *hclNamedTransformSetSetupObject::getWrappedTransformSetSetupObject() const {
    return m_transformSet;
}

void hclNamedTransformSetSetupObject::getSetupTransforms(hkArray<hkMatrix4f, hkContainerHeapAllocator> &arArray) const {
    if (m_transformSet)
        m_transformSet->getSetupTransforms(arArray);
}

unsigned int hclNamedTransformSetSetupObject::getNumberOfTransforms() const {
    if (m_transformSet)
        return m_transformSet->getNumberOfTransforms();
    return 0;
}

const char *hclNamedTransformSetSetupObject::getTransformName(unsigned int auiValue) const {
    if (m_transformSet)
        return m_transformSet->getTransformName(auiValue);
    return 0;
}

hclTransformSetDefinition *hclNamedTransformSetSetupObject::_createTransformSetDefinition(const hclClothSetupExecution &arHclClothSetupExecution) const {
    if (m_transformSet)
        return m_transformSet->_createTransformSetDefinition(arHclClothSetupExecution);
    return 0;
}

int hclNamedTransformSetSetupObject::getTransformParentIndex(unsigned int auiValue) const {
    if (m_transformSet)
        return m_transformSet->getTransformParentIndex(auiValue);
    return 0;
}
