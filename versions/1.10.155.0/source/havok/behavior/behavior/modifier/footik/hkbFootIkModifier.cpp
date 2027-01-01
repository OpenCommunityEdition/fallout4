#include "havok/behavior/behavior/modifier/footik/hkbfootikmodifier.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/animation/animation/ik/footplacement/hkafootplacementiksolver.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbNode *hkbFootIkModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbFootIkModifier(*this);
}

void hkbFootIkModifier::deactivate(const hkbContext &context) {
    for (int i = 0; i < m_internalLegData.getSize(); ++i) {
        delete m_internalLegData[i].m_footIkSolver;
        m_internalLegData[i].m_footIkSolver = 0;
        m_internalLegData[i].m_groundPosition.setZero();
    }
    m_isSetUp = false;
    m_prevIsFootIkEnabled = 0.0f;
}
