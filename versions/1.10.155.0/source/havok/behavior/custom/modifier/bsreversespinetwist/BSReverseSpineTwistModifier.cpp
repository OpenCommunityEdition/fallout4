#include "havok/behavior/custom/modifier/bsreversespinetwist/bsreversespinetwistmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void BSReverseSpineTwistModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput,
                                                   float afValue) {
    modify(arHkbContext, arHkbGeneratorOutput);
}

BSSpringState::BSSpringState() : m_SpringConstant(10.0f), m_IN_ValueToSmooth(0.0f), m_Current(0.0f), m_Equilibrium(0.0f),
                             m_Velocity(0.0f) {}

BSSpringState::BSSpringState(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) {}
