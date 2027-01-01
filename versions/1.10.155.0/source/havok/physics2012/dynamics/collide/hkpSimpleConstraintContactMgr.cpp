#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/dispatch/contactmgr/hkpcontactmgrfactory.h"
#include "havok/physics2012/dynamics/collide/hkpsimpleconstraintcontactmgr.h"
#include "havok/physics2012/dynamics/constraint/contact/hkpsimplecontactconstraintdata.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/internal/solver/simpleconstraints/hkpsimpleconstraintutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

hkpConstraintInstance *hkpSimpleConstraintContactMgr::getConstraintInstance() {
    return &m_constraint;
}

const hkpConstraintInstance *hkpSimpleConstraintContactMgr::getConstraintInstance() const {
    return &m_constraint;
}

void hkpSimpleConstraintContactMgr::getAllContactPointIds(hkArray<unsigned short, hkContainerHeapAllocator> &arArray) const {
    m_contactConstraintData.m_idMgrA.getAllUsedIds(arArray);
}

void hkpSimpleConstraintContactMgr::toiCollisionResponseBeginCallback(const hkContactPoint &arContactPoint,
                                                                      hkpSimpleConstraintInfoInitInput &arSimpleConstraintInfoInitInput,
                                                                      hkpBodyVelocity &arBodyVelocity,
                                                                      hkpSimpleConstraintInfoInitInput &arSimpleConstraintInfoInitInput2,
                                                                      hkpBodyVelocity &arBodyVelocity2) {
    m_contactConstraintData.collisionResponseBeginCallback(arContactPoint, arSimpleConstraintInfoInitInput, arBodyVelocity,
        arSimpleConstraintInfoInitInput2, arBodyVelocity2);
}

void hkpSimpleConstraintContactMgr::toiCollisionResponseEndCallback(const hkContactPoint &arContactPoint, float afValue,
                                                                    hkpSimpleConstraintInfoInitInput &arSimpleConstraintInfoInitInput,
                                                                    hkpBodyVelocity &arBodyVelocity,
                                                                    hkpSimpleConstraintInfoInitInput &arSimpleConstraintInfoInitInput2,
                                                                    hkpBodyVelocity &arBodyVelocity2) {
    m_contactConstraintData.collisionResponseEndCallback(arContactPoint, afValue, arSimpleConstraintInfoInitInput, arBodyVelocity,
        arSimpleConstraintInfoInitInput2, arBodyVelocity2);
}

hkpSimpleConstraintContactMgr::Factory::Factory(hkpWorld *apWorld) : m_world(apWorld) {}
