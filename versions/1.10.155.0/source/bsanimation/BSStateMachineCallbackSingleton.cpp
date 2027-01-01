#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bsstatemachinecallbacksingleton.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

namespace BShkbAnimationGraphHelpers { BShkbAnimationGraph *GetGraphFromContext(const hkbContext &); }

BSStateMachineCallbackSingleton::~BSStateMachineCallbackSingleton() {}

void BSStateMachineCallbackSingleton::OnActivateImpl(const hkbContext &arContextC, const hkbStateMachine &arStateMachineC) {
    if ((arStateMachineC.m_userData & hkbNode::FLAG_GENERATORS_ONLY) > 0) {
        BShkbAnimationGraph *pGraphFromContext = BShkbAnimationGraphHelpers::GetGraphFromContext(arContextC);
        if (pGraphFromContext)
            pGraphFromContext->PushSpeedContour(arContextC, arStateMachineC);
    }
}

void BSStateMachineCallbackSingleton::OnDeactivateImpl(const hkbContext &arContextC, const hkbStateMachine &arStateMachineC) {
    if ((arStateMachineC.m_userData & hkbNode::FLAG_GENERATORS_ONLY) > 0) {
        BShkbAnimationGraph *pGraphFromContext = BShkbAnimationGraphHelpers::GetGraphFromContext(arContextC);
        if (pGraphFromContext)
            pGraphFromContext->PopSpeedContour(arContextC, arStateMachineC);
    }
}
