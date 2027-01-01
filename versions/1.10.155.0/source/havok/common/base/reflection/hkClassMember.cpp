#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

static hkClassMember::TypeProperties ClassMemberProperties[36];
extern hkClassMember::TypeProperties ClassMemberProperties[36];

const hkClassMember::TypeProperties &hkClassMember::getClassMemberTypeProperties(hkClassMember::Type aeType) {
    return ClassMemberProperties[aeType];
}

int hkClassMember::getSizeInBytes() const {
    int nbytes = -1;
    Type type = getType();
    switch (type) {
    case TYPE_BOOL:
    case TYPE_CHAR:
    case TYPE_INT8:
    case TYPE_UINT8:
    case TYPE_INT16:
    case TYPE_UINT16:
    case TYPE_INT32:
    case TYPE_UINT32:
    case TYPE_INT64:
    case TYPE_UINT64:
    case TYPE_REAL:
    case TYPE_VECTOR4:
    case TYPE_QUATERNION:
    case TYPE_MATRIX3:
    case TYPE_ROTATION:
    case TYPE_QSTRANSFORM:
    case TYPE_MATRIX4:
    case TYPE_TRANSFORM:
    case TYPE_POINTER:
    case TYPE_FUNCTIONPOINTER:
    case TYPE_ARRAY:
    case TYPE_SIMPLEARRAY:
    case TYPE_HOMOGENEOUSARRAY:
    case TYPE_VARIANT:
    case TYPE_CSTRING:
    case TYPE_ULONG:
    case TYPE_HALF:
    case TYPE_STRINGPTR:
    case TYPE_RELARRAY: {
        int nelem = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = ClassMemberProperties[type].m_size * nelem;
        break;
    }
    case TYPE_ENUM:
    case TYPE_FLAGS: {
        int iValue = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = ClassMemberProperties[getSubType()].m_size * iValue;
        break;
    }
    case TYPE_STRUCT: {
        int otherNelem = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = getStructClass().getObjectSize() * otherNelem;
        break;
    }
    default:
        break;
    }
    return nbytes;
}

hkBool hkClassMember::isNotOwner() const {
    return hkBool((m_flags.get() & 0x200) ? true : false);
}

hkClassMember::Type hkClassMember::getArrayType() const {
    return static_cast<Type>(m_subtype.val());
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
