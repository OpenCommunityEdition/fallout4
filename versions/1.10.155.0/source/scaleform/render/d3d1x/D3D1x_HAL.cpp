#include "scaleform/render/d3d1x/d3d1x_hal.h"
#include "scaleform/render/render_hal.h"

namespace Scaleform { namespace Render { namespace D3D1x {

bool HAL::IsRasterModeSupported(HAL::RasterModeType aeRasterModeType) const {
    return aeRasterModeType != HAL::RasterMode_Point;
}

}}}  // namespace Scaleform::Render::D3D1x
