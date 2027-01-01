#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkclassmemberaccessor.h"
#include "havok/common/base/types/hkbasetypes.h"

hkClassMemberAccessor::hkClassMemberAccessor(void *apBuffer, const hkClassMember *apClassMember) {
    connect(apBuffer, apClassMember);
}

hkClassMemberAccessor::hkClassMemberAccessor(const hkVariant &arVariant, const char *apString) {
    connect(arVariant.m_object, *arVariant.m_class, apString);
}

hkClassMemberAccessor::hkClassMemberAccessor(void *apBuffer, const hkClass &arClass, const char *apString) {
    connect(apBuffer, arClass, apString);
}

hkBool hkClassMemberAccessor::isOk() const {
    return hkBool(m_address != 0);
}

void *hkClassMemberAccessor::asRaw() const {
    return m_address;
}

void *hkClassMemberAccessor::getAddress() const {
    return m_address;
}

const hkClassMember &hkClassMemberAccessor::getClassMember() const {
    return *m_member;
}

hkClassMemberAccessor hkClassMemberAccessor::member(const char *apString) const {
    return hkClassMemberAccessor(m_address, m_member->getStructClass(), apString);
}

hkClassAccessor hkClassMemberAccessor::object() const {
    return hkClassAccessor(m_address, &m_member->getStructClass());
}

hkClassAccessor::hkClassAccessor(void *apBuffer, const hkClass *apClass) {
    m_variant.m_object = apBuffer;
    m_variant.m_class = apClass;
}

hkClassAccessor::hkClassAccessor(hkVariant &arVariant) : m_variant(arVariant) {}
