#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/types/color/hkcolor.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/physics/constraint/data/deformablefixed/hkpdeformablefixedconstraintdata.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"
#include "havok/physics/constraint/visualize/drawer/hkpdeformablefixedconstraintdrawer.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

void hkpDeformableFixedConstraintDrawer::drawConstraint(const hkpDeformableFixedConstraintData *apDeformableFixedConstraintData,
                                                        const hkTransformf &arTransformf, const hkTransformf &arTransformf2,
                                                        hkDebugDisplayHandler *apDebugDisplayHandler, int aiValue, int aiValue2) {
    m_primitiveDrawer.setDisplayHandler(apDebugDisplayHandler);
    updateCommonParameters(arTransformf, arTransformf2);
    m_bodyBWPivot.setTransformedPos(arTransformf2, apDeformableFixedConstraintData->m_atoms.m_transforms.m_transformB.getTranslation());
    m_bodyAWPivot.setTransformedPos(arTransformf, apDeformableFixedConstraintData->m_atoms.m_transforms.m_transformA.getTranslation());
    drawPivots(aiValue, aiValue2);
    drawBodyFrames(aiValue, aiValue2);
    apDebugDisplayHandler->displayLine(m_bodyAWPivot, m_bodyBWPivot, hkColor::RED, aiValue, aiValue2);
}
