#include "havok/physics2012/dynamics/constraint/malleable/hkpmalleableconstraintdata.h"
#include "havok/source/physics2012/dynamics/constraint/malleable/hkpmalleableconstraintdata.h"

hkpMalleableConstraintData::~hkpMalleableConstraintData() {
}



float hkpMalleableConstraintData::getStrength() const {
    return m_strength;
}

int hkpMalleableConstraintData::getType() const {
    return 13;
}
