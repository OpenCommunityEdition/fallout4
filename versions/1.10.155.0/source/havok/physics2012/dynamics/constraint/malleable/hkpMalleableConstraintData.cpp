#include "havok/source/physics2012/dynamics/constraint/malleable/hkpmalleableconstraintdata.h"

hkpMalleableConstraintData::~hkpMalleableConstraintData() {}

void hkpMalleableConstraintData::setStrength(float afValue) {
    m_strength = afValue;
}

float hkpMalleableConstraintData::getStrength() const {
    return m_strength;
}

int hkpMalleableConstraintData::getType() const {
    return 13;
}
