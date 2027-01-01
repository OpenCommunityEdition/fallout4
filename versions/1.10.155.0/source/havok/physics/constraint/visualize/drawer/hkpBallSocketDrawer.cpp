#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/types/color/hkcolor.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/physics/constraint/visualize/drawer/hkpballsocketdrawer.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/ballandsocket/hkpballandsocketconstraintdata.h"

void hkpBallSocketDrawer::drawConstraint(const hkpBallAndSocketConstraintData *apBallAndSocketConstraintData,
                                         const hkTransformf &arTransformf, const hkTransformf &arTransformf2,
                                         hkDebugDisplayHandler *apDebugDisplayHandler, int aiValue, int aiValue2) {
    m_primitiveDrawer.setDisplayHandler(apDebugDisplayHandler);
    updateCommonParameters(arTransformf, arTransformf2);
    m_bodyBWPivot.setTransformedPos(arTransformf2, apBallAndSocketConstraintData->m_atoms.m_pivots.m_translationB);
    m_bodyAWPivot.setTransformedPos(arTransformf, apBallAndSocketConstraintData->m_atoms.m_pivots.m_translationA);
    drawPivots(aiValue, aiValue2);
    drawBodyFrames(aiValue, aiValue2);
    apDebugDisplayHandler->displayLine(m_bodyAWPivot, m_bodyBWPivot, hkColor::RED, aiValue, aiValue2);
}
