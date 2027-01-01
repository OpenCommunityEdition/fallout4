#include "scaleform/render/imagefiles/tga_imagereader.local.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { namespace Render { namespace TGA {

TGAFileImageSource::TGAFileImageSource(File *apFile, ImageFormat aeImageFormat) : FileImageSource(apFile, aeImageFormat, 0),
                                       SourceFormat(Image_None), ImageDesc(0) {
    pColorMap = 0;
}

unsigned int TGAFileImageSource::GetMipmapCount() const {
    return 1;
}

}}}  // namespace Scaleform::Render::TGA
