#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"

extern const hkClass hkbConditionClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hkbConditionClass(
    "hkbCondition",
    &hkReferencedObjectClass,
    sizeof(hkbCondition),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbCondition::staticClass() {
    return hkbConditionClass;
}
