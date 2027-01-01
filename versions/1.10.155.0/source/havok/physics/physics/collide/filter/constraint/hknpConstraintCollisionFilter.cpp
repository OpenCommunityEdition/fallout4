#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/filter/constraint/hknpconstraintcollisionfilter.h"
#include "havok/physics/physics/collide/filter/pair/hknppaircollisionfilter.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldsignals.h"

hknpConstraintCollisionFilter::hknpConstraintCollisionFilter(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                             hknpPairCollisionFilter(aFinishLoadedObjectFlag) {}

hknpConstraintCollisionFilter::~hknpConstraintCollisionFilter() {
    unsubscribeFromWorld();
}

void hknpConstraintCollisionFilter::unsubscribeFromWorld() {
    if (m_subscribedWorld) {
        m_subscribedWorld->m_signals.m_constraintEnabled.unsubscribeAll(this);
        m_subscribedWorld->m_signals.m_constraintDisabled.unsubscribeAll(this);
        m_subscribedWorld = 0;
    }
}
