#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"
#include "havok/physics/physics/dynamics/constraint/bridge/hknpbridgeconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

hknpMalleableConstraintData::hknpMalleableConstraintData(hkpConstraintData *apConstraintData, bool abValue) :
                                                         hkpWrappedConstraintData(apConstraintData), m_wantsRuntime(abValue),
                                                         m_strength(0.01f) {
    m_atom.init(this, abValue);
}

hknpMalleableConstraintData::~hknpMalleableConstraintData() {}

void hknpMalleableConstraintData::getRuntimeInfo(hkBool aBool, hkpConstraintData::RuntimeInfo &arRuntimeInfo) const {
    m_constraintData->getRuntimeInfo(aBool, arRuntimeInfo);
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
