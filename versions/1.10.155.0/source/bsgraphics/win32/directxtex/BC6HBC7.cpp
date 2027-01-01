#include "bsgraphics/win32/directxtex/bc.h"

namespace DirectX {

int D3DX_BC6H::FinishUnquantize(int comp, bool bSigned) {
    if (bSigned) {
        if (comp < 0)
            return -(comp * -31 >> 5);
        return comp * 31 >> 5;
    }
    return comp * 31 >> 6;
}

}  // namespace DirectX
