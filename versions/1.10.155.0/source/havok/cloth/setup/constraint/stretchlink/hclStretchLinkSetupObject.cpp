#include "havok/cloth/setup/constraint/stretchlink/hclstretchlinksetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclStretchLinkSetupObject::~hclStretchLinkSetupObject() {
}

hclConstraintSetType hclStretchLinkSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_STRETCH_LINK;
}
