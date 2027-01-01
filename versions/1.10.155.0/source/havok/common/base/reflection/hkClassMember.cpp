#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

extern hkClassMember::TypeProperties ClassMemberProperties[36];

const hkClassMember::TypeProperties &hkClassMember::getClassMemberTypeProperties(hkClassMember::Type aeType) {
    return ClassMemberProperties[aeType];
}

hkBool hkClassMember::isNotOwner() const {
    return hkBool((m_flags.get() & 0x200) ? true : false);
}

int hkClassMember::getArrayMemberSize() const {
    if (getArrayType() != TYPE_ENUM && getArrayType() != TYPE_FLAGS) {
        if (getArrayType() != TYPE_STRUCT)
            return ClassMemberProperties[getArrayType()].m_size;
        return getStructClass().getObjectSize();
    }
    return -1;
}

const hkClass &hkClassMember::getStructClass() const {
    return *m_class;
}

const hkClass *hkClassMember::getClass() const {
    return m_class;
}

const hkClassEnum &hkClassMember::getEnumClass() const {
    return *m_enum;
}

int hkClassMember::getCstyleArraySize() const {
    return m_cArraySize;
}

const hkClassEnum &hkClassMember::getEnumType() const {
    return *m_enum;
}

const hkVariant *hkClassMember::getAttribute(const char *apString) const {
    if (m_attributes)
        return m_attributes->getAttribute(apString);
    return 0;
}
