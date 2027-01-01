#include "havok/cloth/setup/constraint/standardlink/hclstandardlinksetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclStandardLinkSetupObject::~hclStandardLinkSetupObject() {
}

hclConstraintSetType hclStandardLinkSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_STANDARD_LINK;
}
