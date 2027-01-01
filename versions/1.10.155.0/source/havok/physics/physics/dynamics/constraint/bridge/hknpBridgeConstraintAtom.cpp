#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"
#include "havok/physics/physics/dynamics/constraint/bridge/hknpbridgeconstraintatom.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryout.h"

void hknpSolverBuildJacobianFromAtomsNotContact(const hkpConstraintAtom *, int, const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
namespace hkpConstraintDataUtils { hkpConstraintData *deepClone(const hkpConstraintData *); }

hknpMalleableConstraintData::hknpMalleableConstraintData(hkpConstraintData *apConstraintData, bool abValue) :
                                                         hkpWrappedConstraintData(apConstraintData), m_wantsRuntime(abValue),
                                                         m_strength(0.01f) {
    m_atom.init(this, abValue);
}

hknpMalleableConstraintData::~hknpMalleableConstraintData() {}

void hknpMalleableConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    m_constraintData->getRuntimeInfo(aBool, arRuntimeInfo);
}

void hknpMalleableConstraintData::buildJacobian(const hkpConstraintQueryIn &in, hkpConstraintQueryOut &out) {
    hkpConstraintQueryIn kHkpConstraintQueryIn = in;
    kHkpConstraintQueryIn.m_virtMassFactor.ref() *= m_strength;
    hkpConstraintData::ConstraintInfo info;
    m_constraintData->getConstraintInfo(info);
    hknpSolverBuildJacobianFromAtomsNotContact(info.m_atoms, info.m_sizeOfAllAtoms, kHkpConstraintQueryIn, out);
}

void hknpMalleableConstraintData::setStrength(float afValue) {
    m_strength = afValue;
}

float hknpMalleableConstraintData::getStrength() const {
    return m_strength;
}

hkBool hknpMalleableConstraintData::isValid() const {
    return m_constraintData->isValid();
}

int hknpMalleableConstraintData::getType() const {
    return 13;
}

hkpWrappedConstraintData *hknpMalleableConstraintData::deepClone() const {
    hkpConstraintData *clonedData = hkpConstraintDataUtils::deepClone(getWrappedConstraintData());
    hknpMalleableConstraintData *clone = new hknpMalleableConstraintData(clonedData, m_wantsRuntime);
    clonedData->removeReference();
    clone->setStrength(getStrength());
    return clone;
}
