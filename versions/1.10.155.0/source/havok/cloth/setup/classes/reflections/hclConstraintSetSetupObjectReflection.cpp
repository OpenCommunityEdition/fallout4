#include "havok/cloth/setup/constraint/hclconstraintsetsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"

extern const hkClass hclConstraintSetSetupObjectClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hclConstraintSetSetupObjectClass(
    "hclConstraintSetSetupObject",
    &hkReferencedObjectClass,
    sizeof(hclConstraintSetSetupObject),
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

const hkClass &hclConstraintSetSetupObject::staticClass() {
    return hclConstraintSetSetupObjectClass;
}
