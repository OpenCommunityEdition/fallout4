#include "scaleform/gfx/gfx_fontcompactor.h"

namespace Scaleform { namespace GFx {

void FontCompactor::extendBounds(int *apValue, int *apValue2, int *apValue3, int *apValue4, int aiValue, int aiValue2) {
    if (aiValue < *apValue)
        *apValue = aiValue;
    if (aiValue2 < *apValue2)
        *apValue2 = aiValue2;
    if (aiValue > *apValue3)
        *apValue3 = aiValue;
    if (aiValue2 > *apValue4)
        *apValue4 = aiValue2;
}

}}  // namespace Scaleform::GFx
