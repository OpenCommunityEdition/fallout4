#include "shared/tesforms/character/tesidleform.h"

namespace BSRandom { int Int(int, int); }

unsigned char TESIdleForm::GetLoops() const {
    if (data.cLoopMin != 0 && data.cLoopMax != 0) {
        if (data.cLoopMin == 255)
            return 255;
        if (data.cLoopMax > data.cLoopMin)
            return BSRandom::Int(data.cLoopMin, data.cLoopMax);
        return data.cLoopMax;
    }
    return 0;
}
