#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/serialize/hkcontentpredicate.h"

hkContentPredicate::hkContentPredicate(hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short> aEnum, const char *apString,
                                       bool (*apValue)(hkVariant)) : m_id(aEnum), m_predicateName(apString), m_predicate(apValue),
                                       m_next(m_head) {
    m_head = this;
}
