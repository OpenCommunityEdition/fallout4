#include "scaleform/render/render_image.h"

namespace Scaleform { namespace Render {

void ImageData::SetPixelARGB(unsigned int auiValue, unsigned int auiValue2, unsigned long aiValue) {
    if (auiValue < pPlanes->Width && auiValue2 < pPlanes->Height)
        SetPixelInScanline(&pPlanes->pData[pPlanes->Pitch * auiValue2], auiValue, aiValue);
}

}}  // namespace Scaleform::Render
