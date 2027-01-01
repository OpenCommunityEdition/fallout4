#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/util/hkvariantdatautil.h"

int hkVariantDataUtil::calcElementSize(hkClassMember::Type aeType, const hkClass *apClass) {
    if (aeType == hkClassMember::TYPE_STRUCT)
        return apClass->getObjectSize();
    return hkClassMember::getClassMemberTypeProperties(aeType).m_size;
}

void hkVariantDataUtil::setInt(hkClassMember::Type aeType, hkClassMember::Type aeType2, void *apBuffer, __int64 aiValue) {
    if (aeType != hkClassMember::TYPE_ENUM && aeType != hkClassMember::TYPE_FLAGS)
        setInt(aeType, apBuffer, aiValue);
    else
        setInt(aeType2, apBuffer, aiValue);
}

unsigned __int64 hkVariantDataUtil::calcBasicElementSize(hkClassMember::Type aeType, const hkClass *apClass) {
    if (aeType != hkClassMember::TYPE_STRUCT)
        return hkClassMember::getClassMemberTypeProperties(aeType).m_size;
    return apClass->getObjectSize();
}
