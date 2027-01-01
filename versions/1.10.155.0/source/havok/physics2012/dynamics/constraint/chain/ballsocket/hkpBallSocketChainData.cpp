#include "havok/physics2012/dynamics/constraint/chain/ballsocket/hkpballsocketchaindata.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryout.h"
#include "havok/source/physics2012/dynamics/constraint/chain/ballsocket/hkpballsocketchaindata.h"

hkpBallSocketChainData::~hkpBallSocketChainData() {
}

int hkpBallSocketChainData::getType() const {
    return 101;
}

void hkpBallSocketChainData::useStabilizedCode(bool abValue) {
    m_useStabilizedCode = abValue;
}

void hkpBallSocketChainData::buildJacobian(const hkpConstraintQueryIn &arConstraintQueryIn, hkpConstraintQueryOut &arConstraintQueryOut) {
    if (!m_useStabilizedCode)
        buildJacobian_Unstabilized(arConstraintQueryIn, arConstraintQueryOut);
    else
        buildJacobian_Stabilized(arConstraintQueryIn, arConstraintQueryOut);
}
