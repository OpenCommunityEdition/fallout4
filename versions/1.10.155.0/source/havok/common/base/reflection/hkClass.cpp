#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

namespace hkString { int strCmp(const char *, const char *); }
namespace hkString { int strCasecmp(const char *, const char *); }

hkClass::hkClass(const char *apString, const hkClass *apClass, int aiValue, const hkClass **apClass2, int aiValue2,
                 const hkClassEnum *apClassEnum, int aiValue3, const hkClassMember *apClassMember, int aiValue4, const void *apBuffer,
                 const hkCustomAttributes *apCustomAttributes, unsigned int auiValue, unsigned int auiValue2) : m_name(apString),
                 m_parent(apClass), m_objectSize(aiValue), m_numImplementedInterfaces(aiValue2), m_declaredEnums(apClassEnum),
                 m_numDeclaredEnums(aiValue3), m_declaredMembers(apClassMember), m_numDeclaredMembers(aiValue4), m_defaults(apBuffer),
                 m_attributes(apCustomAttributes), m_flags(auiValue), m_describedVersion(auiValue2) {}

const char *hkClass::getName() const {
    return m_name;
}

const hkClass *hkClass::getParent() const {
    return m_parent;
}

hkClass *hkClass::getParent() {
    return const_cast<hkClass *>(m_parent);
}

int hkClass::getInheritanceDepth() const {
    unsigned int uiValue = 0;
    const hkClass *pClass = this;
    for (; pClass; ++uiValue)
        pClass = pClass->m_parent;
    return uiValue;
}

const hkClass *hkClass::getInterface(int aiValue) const {
    return 0;
}

const hkClass *hkClass::getDeclaredInterface(int aiValue) const {
    return 0;
}

int hkClass::getNumDeclaredInterfaces() const {
    return m_numImplementedInterfaces;
}

const hkClassEnum *hkClass::getEnumByName(const char *apString) const {
    for (int i = 0; i < getNumEnums(); ++i) {
        const hkClassEnum &kEnum = getEnum(i);
        if (hkString::strCmp(kEnum.getName(), apString) == 0)
            return &kEnum;
    }
    return 0;
}

const hkClassEnum *hkClass::getDeclaredEnumByName(const char *apString) const {
    for (int i = 0; i < getNumDeclaredEnums(); ++i) {
        const hkClassEnum &kDeclaredEnum = getDeclaredEnum(i);
        if (hkString::strCmp(kDeclaredEnum.getName(), apString) == 0)
            return &kDeclaredEnum;
    }
    return 0;
}

const hkClassEnum &hkClass::getDeclaredEnum(int aiValue) const {
    return m_declaredEnums[aiValue];
}

int hkClass::getNumDeclaredEnums() const {
    return m_numDeclaredEnums;
}

hkClassMember &hkClass::getMember(int aiValue) {
    return *const_cast<hkClassMember *>(&const_cast<const hkClass *>(this)->getMember(aiValue));
}

int hkClass::getNumDeclaredMembers() const {
    return m_numDeclaredMembers;
}

const hkClassMember &hkClass::getDeclaredMember(int aiValue) const {
    return m_declaredMembers[aiValue];
}

const hkClassMember *hkClass::getDeclaredMemberByName(const char *apString) const {
    for (int i = 0; i < getNumDeclaredMembers(); ++i) {
        const hkClassMember &kDeclaredMember = getDeclaredMember(i);
        if (hkString::strCmp(kDeclaredMember.getName(), apString) == 0)
            return &kDeclaredMember;
    }
    return 0;
}

const hkClassMember *hkClass::getMemberByName(const char *apString) const {
    for (int i = 0; i < getNumMembers(); ++i) {
        const hkClassMember &kMember = getMember(i);
        if (hkString::strCmp(kMember.getName(), apString) == 0)
            return &kMember;
    }
    return 0;
}

int hkClass::getMemberIndexByName(const char *apString) const {
    for (int i = 0; i < getNumMembers(); ++i) {
        if (hkString::strCmp(getMember(i).getName(), apString) == 0)
            return i;
    }
    return -1;
}

int hkClass::getMemberIndexByNameCaseInsensitive(const char *apString) const {
    for (int i = 0; i < getNumMembers(); ++i) {
        if (hkString::strCasecmp(getMember(i).getName(), apString) == 0)
            return i;
    }
    return -1;
}

int hkClass::getDeclaredMemberIndexByName(const char *apString) const {
    for (int i = 0; i < getNumDeclaredMembers(); ++i) {
        if (hkString::strCmp(getDeclaredMember(i).getName(), apString) == 0)
            return i;
    }
    return -1;
}

int hkClass::getObjectSize() const {
    return m_objectSize;
}

void hkClass::setObjectSize(int aiValue) {
    m_objectSize = aiValue;
}

int hkClass::getDescribedVersion() const {
    return m_describedVersion;
}

unsigned int hkClass::hasDefault(int aiValue) const {
    const void *pValue;
    const hkClassMember *pClassMember;
    return retrieveMember(aiValue, pValue, pClassMember).m_enum == HK_SUCCESS ? 1 : 0;
}

const hkVariant *hkClass::getAttribute(const char *apString) const {
    if (m_attributes)
        return m_attributes->getAttribute(apString);
    return 0;
}

const hkFlags<hkClass::FlagValues, unsigned int> &hkClass::getFlags() const {
    return m_flags;
}

hkFlags<hkClass::FlagValues, unsigned int> &hkClass::getFlags() {
    return m_flags;
}
