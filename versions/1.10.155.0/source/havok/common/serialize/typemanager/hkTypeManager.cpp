#include "havok/common/serialize/typemanager/hktypemanager.h"

hkTypeManager::Type *hkTypeManager::makeArray(hkTypeManager::SubType aeSubType) {
    if (!m_builtInTypes[aeSubType])
        return 0;
    return makeArray(m_builtInTypes[aeSubType]);
}
