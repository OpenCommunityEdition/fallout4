#include <dxgiformat.h>
#include <xmmintrin.h>
#include "bsgraphics/win32/directxtex/directxtex.h"

namespace DirectX { bool _StoreScanline(void *, unsigned __int64, DXGI_FORMAT, const __m128 *, unsigned __int64); }

namespace DirectX {

long _ConvertFromR32G32B32A32(const Image &srcImage, const Image &destImage) {
    if (srcImage.pixels && destImage.pixels) {
        if (srcImage.width == destImage.width && srcImage.height == destImage.height) {
            unsigned char *pPixels = srcImage.pixels;
            unsigned char *pPixels2 = destImage.pixels;
            for (unsigned __int64 i = 0; i < srcImage.height; ++i) {
                if (!_StoreScanline(pPixels2, destImage.rowPitch, destImage.format, reinterpret_cast<const __m128 *>(pPixels),
                    srcImage.width))
                    return -2147467259;
                pPixels = &pPixels[srcImage.rowPitch];
                pPixels2 = &pPixels2[destImage.rowPitch];
            }
            return 0;
        }
        return -2147467259;
    }
    return -2147467261;
}

}  // namespace DirectX
