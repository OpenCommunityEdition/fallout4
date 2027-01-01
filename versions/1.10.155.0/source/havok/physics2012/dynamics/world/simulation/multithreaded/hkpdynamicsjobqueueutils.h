#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisioninput.h"

class hkpMultiThreadedSimulation;
class hkpWorld;
struct hkpWorldDynamicsStepInfo;

struct hkpMtThreadStructure {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMtThreadStructure);
    hkpMtThreadStructure();
    hkpWorld *m_world;
    hkpConstraintQueryIn m_constraintQueryIn;
    hkpProcessCollisionInput m_collisionInput;
    hkPadSpu<hkpMultiThreadedSimulation *> m_simulation;
    hkPadSpu<hkpWorldDynamicsStepInfo *> m_dynamicsStepInfo;
    hkPadSpu<float> m_tolerance;
    hkPadSpu<void *> m_weldingTable;
};
