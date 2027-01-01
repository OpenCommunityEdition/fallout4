#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"
#include "havok/source/physics2012/dynamics/constraint/constraintkit/hkpconstraintconstructionkit.h"
#include "havok/source/physics2012/dynamics/constraint/constraintkit/hkpconstraintmodifier.h"
#include "havok/source/physics2012/dynamics/constraint/constraintkit/hkpgenericconstraintscheme.h"

void hkpConstraintConstructionKit::constrainLinearDof(int aiValue) {
    m_scheme->m_commands.pushBack(6);
    m_scheme->m_commands.pushBack(aiValue);
    hkpGenericConstraintDataScheme *pScheme = m_scheme;
    pScheme->m_info.m_sizeOfSchemas += 48;
    ++pScheme->m_info.m_numSolverResults;
    ++pScheme->m_info.m_numSolverElemTemps;
}

void hkpConstraintConstructionKit::constrainAllLinearDof() {
    m_scheme->m_commands.pushBack(7);
    hkpGenericConstraintDataScheme *pScheme = m_scheme;
    pScheme->m_info.m_sizeOfSchemas += 144;
    pScheme->m_info.m_numSolverResults += 3;
    pScheme->m_info.m_numSolverElemTemps += 3;
}

void hkpConstraintConstructionKit::setAngularBasisABodyFrame() {
    m_scheme->m_commands.pushBack(10);
    m_angularBasisSpecifiedA = true;
}

void hkpConstraintConstructionKit::setAngularBasisBBodyFrame() {
    m_scheme->m_commands.pushBack(11);
    m_angularBasisSpecifiedB = true;
}

void hkpConstraintConstructionKit::constrainToAngularDof(int aiValue) {
    m_scheme->m_commands.pushBack(12);
    m_scheme->m_commands.pushBack(aiValue);
    hkpGenericConstraintDataScheme *pScheme = m_scheme;
    pScheme->m_info.m_sizeOfSchemas += 96;
    pScheme->m_info.m_numSolverResults += 2;
    pScheme->m_info.m_numSolverElemTemps += 2;
}

void hkpConstraintConstructionKit::constrainAllAngularDof() {
    m_scheme->m_commands.pushBack(13);
    hkpGenericConstraintDataScheme *pScheme = m_scheme;
    pScheme->m_info.m_sizeOfSchemas += 144;
    pScheme->m_info.m_numSolverResults += 3;
    pScheme->m_info.m_numSolverElemTemps += 3;
}

void hkpConstraintConstructionKit::restoreStrength() {
    --m_stiffnessReference;
    m_scheme->m_commands.pushBack(23);
}

void hkpConstraintConstructionKit::addConstraintModifierCallback(hkpConstraintModifier *apConstraintModifier, int aiValue) {
    m_scheme->m_commands.pushBack(24);
    m_scheme->m_modifiers.pushBack(apConstraintModifier);
    m_scheme->m_commands.pushBack(aiValue);
}

void hkpConstraintConstructionKit::end() {
    m_scheme->m_commands.pushBack(0);
}
