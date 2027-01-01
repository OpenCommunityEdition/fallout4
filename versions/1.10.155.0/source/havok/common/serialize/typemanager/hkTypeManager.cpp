#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

int hkTypeManager::Type::getTupleSize() const {
    if (m_subType == hkTypeManager::SUB_TYPE_TUPLE)
        return m_extra.m_size;
    return -1;
}

const char *hkTypeManager::Type::getTypeName() const {
    if (m_subType == hkTypeManager::SUB_TYPE_CLASS)
        return m_extra.m_name;
    return 0;
}

unsigned int hkTypeManager::Type::calcHash() const {
    unsigned int ui_calcHash = _calcHash(this);
    return ui_calcHash == 0xFFFFFFFF ? 0x7AF1F32A : ui_calcHash;
}

void hkTypeManager::Type::asText(hkOstream &arOstream) const {
    asText(this, arOstream);
}

hkBool hkTypeManager::Type::isEqual(const hkTypeManager::Type *apType) const {
    if (apType == this)
        return hkBool(true);
    return _isEqual(this, apType);
}

hkTypeManager::Type *hkTypeManager::replaceParent(hkTypeManager::Type *apType, hkTypeManager::Type *apType2) {
    if (apType->getParent() == apType2)
        return apType;
    switch (apType->getSubType()) {
    case SUB_TYPE_TUPLE:
        return makeTuple(apType2, apType->getTupleSize());
    case SUB_TYPE_ARRAY:
        return makeArray(apType2);
    case SUB_TYPE_POINTER:
        return makePointer(apType2);
    }
    return 0;
}

hkTypeManager::Type *hkTypeManager::makeArray(hkTypeManager::SubType aeSubType) {
    if (!m_builtInTypes[aeSubType])
        return 0;
    return makeArray(m_builtInTypes[aeSubType]);
}

hkTypeManager::Type *hkTypeManager::getClassPointer(const char *apString) {
    return makePointer(addClass(apString));
}
