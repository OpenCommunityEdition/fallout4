#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"
#include "havok/physics/physics/dynamics/constraint/breakable/hknpbreakableconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

hknpBreakableConstraintData::hknpBreakableConstraintData(hkpConstraintData *apConstraintData) : hkpWrappedConstraintData(apConstraintData),
                                                         m_threshold(10.0f) {}

hknpBreakableConstraintData::hknpBreakableConstraintData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                         hkpWrappedConstraintData(aFinishLoadedObjectFlag) {}

float hknpBreakableConstraintData::getBreakingThreshold() const {
    return m_threshold;
}

void hknpBreakableConstraintData::setBreakingThreshold(float afValue) {
    m_threshold = afValue;
}

int hknpBreakableConstraintData::getType() const {
    return 12;
}
