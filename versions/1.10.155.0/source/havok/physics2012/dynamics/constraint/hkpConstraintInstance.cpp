#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/world/util/hkpworldconstraintutil.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics2012/dynamics/collide/hkpresponsemodifier.h"

void hkpConstraintInstance::entityAddedCallback(hkpEntity *apEntity) {}

void hkpConstraintInstance::entityDeletedCallback(hkpEntity *apEntity) {}

void hkpConstraintInstance::enable() {
    hkpResponseModifier::enableConstraint(this, *m_owner);
}

void hkpConstraintInstance::disable() {
    hkpResponseModifier::disableConstraint(this, *m_owner);
}

hkBool hkpConstraintInstance::isEnabled() {
    return hkBool(!hkpWorldConstraintUtil::findModifier(this, hkpConstraintAtom::TYPE_MODIFIER_IGNORE_CONSTRAINT));
}
