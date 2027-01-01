#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"
#include "havok/physics/physics/dynamics/constraint/breakable/hknpbreakableconstraintdata.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"

namespace hkpConstraintDataUtils { hkpConstraintData *deepClone(const hkpConstraintData *); }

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

hkpWrappedConstraintData *hknpBreakableConstraintData::deepClone() const {
    hkpConstraintData *data = hkpConstraintDataUtils::deepClone(getWrappedConstraintData());
    hknpBreakableConstraintData *clone = new hknpBreakableConstraintData(data);
    data->removeReference();
    clone->setBreakingThreshold(getBreakingThreshold());
    return clone;
}
