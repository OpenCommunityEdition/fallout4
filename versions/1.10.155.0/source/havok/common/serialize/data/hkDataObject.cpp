#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkDataClass::getAllDeclaredMemberInfo(hkArrayBase<hkDataClass_MemberInfo> &arArrayBase) const {
    int iNumDeclaredMembers = m_impl->getNumDeclaredMembers();
    for (int i = 0; i < iNumDeclaredMembers; ++i)
        m_impl->getDeclaredMemberInfo(i, arArrayBase[i]);
}

hkTypeManager::Type *hkDataObject_Value::getType() const {
    hkDataClass_MemberInfo kDataClass_MemberInfo;
    m_impl->getMemberInfo(m_handle, kDataClass_MemberInfo);
    return kDataClass_MemberInfo.m_type;
}

void hkDataWorld::renameClass(hkDataClass &arDataClass, const char *apString) {}

void hkDataWorld::removeClass(hkDataClass &arDataClass) {}

void hkDataWorld::setClassVersion(hkDataClass &arDataClass, int aiValue) {}

void hkDataWorld::setClassParent(hkDataClass &arDataClass, hkDataClass &arDataClass2) {}

void hkDataWorld::renameClassMember(hkDataClass &arDataClass, const char *apString, const char *apString2) {}

void hkDataWorld::removeClassMember(hkDataClass &arDataClass, const char *apString) {}

void hkDataWorld::findObjectsByBaseClass(const char *apString, hkArray<hkDataObjectImpl *, hkContainerTempAllocator> &arArray) const {}

void hkDataWorld::findObjectsByExactClass(const char *apString, hkArray<hkDataObjectImpl *, hkContainerTempAllocator> &arArray) const {}

void hkDataWorld::castObject(hkDataObject &arDataObject, const hkDataClass &arDataClass) {}

void hkDataWorld::setClassMemberDefault(hkDataClass &arDataClass, const char *apString, const void *apBuffer) {}

hkDataClassImpl *hkDataWorld::copyClassFromWorld(const char *apString, const hkDataWorld &arDataWorld) {
    return 0;
}

void hkDataWorld::addClassMember(hkDataClass &arDataClass, const char *apString, hkTypeManager::Type *apType, const void *apBuffer) {}
