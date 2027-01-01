#include <dxgiformat.h>
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_resizeimage.h"

namespace Scaleform { namespace Render { namespace D3D1x {

bool IsD3DFormatRescaleCompatible(DXGI_FORMAT aeDXGI_FORMAT, ImageFormat *apImageFormat, ResizeImageType *apResizeImageType) {
    if (aeDXGI_FORMAT != DXGI_FORMAT_R8G8B8A8_UNORM) {
        if (aeDXGI_FORMAT != DXGI_FORMAT_A8_UNORM) {
            if (aeDXGI_FORMAT != DXGI_FORMAT_B8G8R8A8_UNORM)
                return false;
            *apImageFormat = Image_R8G8B8A8;
            *apResizeImageType = ResizeRgbaToRgba;
            return true;
        }
        *apImageFormat = Image_A8;
        *apResizeImageType = ResizeGray;
        return true;
    }
    *apImageFormat = Image_R8G8B8A8;
    *apResizeImageType = ResizeRgbaToRgba;
    return true;
}

}}}  // namespace Scaleform::Render::D3D1x
