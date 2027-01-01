#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"

hkResult hkDebugDisplayHandler::updateGeometries(const hkTransformf *apTransformf, const unsigned __int64 *apValue, int aiValue,
                                                 int aiValue2) {
    for (int i = 0; i < aiValue; ++i) {
        if (updateGeometry(apTransformf[i], apValue[i], aiValue2).m_enum == HK_FAILURE)
            return hkResult(HK_FAILURE);
    }
    return hkResult(HK_SUCCESS);
}

void hkDebugDisplayHandler::displayFrame(const hkTransformf &arTransformf, float afValue, int aiValue, int aiValue2) {
    hkQsTransformf kQsTransformf;
    kQsTransformf.setFromTransform(arTransformf);
    displayFrame(kQsTransformf, afValue, aiValue, aiValue2);
}
