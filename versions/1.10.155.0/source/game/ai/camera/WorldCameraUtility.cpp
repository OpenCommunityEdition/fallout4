#include <windows.h>
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace WorldCameraUtility {

void AdjustPointToRectangle(const tagRECT &arRect, const NiPoint3 &arPoint, NiPoint3 &arAdjustment) {
    arAdjustment = NiPoint3::ZERO;
    if (arPoint.x < static_cast<float>(arRect.left))
        arAdjustment.x = static_cast<float>(arRect.left) - arPoint.x;
    else if (arPoint.x > static_cast<float>(arRect.right))
        arAdjustment.x = static_cast<float>(arRect.right) - arPoint.x;
    if (arPoint.y <= static_cast<float>(arRect.top)) {
        if (arPoint.y < static_cast<float>(arRect.bottom))
            arAdjustment.y = static_cast<float>(arRect.bottom) - arPoint.y;
    } else {
        arAdjustment.y = static_cast<float>(arRect.top) - arPoint.y;
    }
}

}  // namespace WorldCameraUtility
