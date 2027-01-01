#include "havok/source/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryout.h"

void hkBridgeConstraintAtom_callData(hkpConstraintData *, const hkpConstraintQueryIn &, hkpConstraintQueryOut &);

void hkBridgeConstraintAtom_callData(hkpConstraintData *apConstraintData, const hkpConstraintQueryIn &arConstraintQueryIn,
                                     hkpConstraintQueryOut &arConstraintQueryOut) {
    apConstraintData->buildJacobian(arConstraintQueryIn, arConstraintQueryOut);
}

void hkpBridgeConstraintAtom::init(hkpConstraintData *apConstraintData) {
    m_constraintData = apConstraintData;
    m_buildJacobianFunc = hkBridgeConstraintAtom_callData;
}
