#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/types/hkbasetypes.h"

const hkVariant *hkClassEnum::getAttribute(const char *apString) const {
    if (m_attributes)
        return m_attributes->getAttribute(apString);
    return 0;
}
