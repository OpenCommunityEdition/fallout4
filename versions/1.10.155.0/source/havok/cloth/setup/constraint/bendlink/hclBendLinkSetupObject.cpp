#include "havok/cloth/setup/constraint/bendlink/hclbendlinksetupobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

hclBendLinkSetupObject::~hclBendLinkSetupObject() {
}

hclConstraintSetType hclBendLinkSetupObject::getConstraintSetType() const {
    return HCL_CONSTRAINTSET_BEND_LINK;
}
