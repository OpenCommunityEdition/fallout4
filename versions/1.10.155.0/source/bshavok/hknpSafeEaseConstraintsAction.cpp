#include "bshavok/bhkworld.h"
#include "bshavok/hknpsafeeaseconstraintsaction.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldsignals.h"

hknpSafeEaseConstraintsAction::~hknpSafeEaseConstraintsAction() {
    pWorld->m_signals.m_constraintDestroyed.unsubscribeAll(this);
}
