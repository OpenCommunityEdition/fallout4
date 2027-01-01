#include "scaleform/render/imagefiles/png_imagefile.h"
#include "scaleform/render/imagefiles/png_imagereader.local.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { namespace PNG {

bool LibPNGInput::IsValid() const {
    return IsInitialized;
}

Size<unsigned long> LibPNGInput::GetSize() const {
    return Size<unsigned long>(Context.width, Context.height);
}

PNGFileImageSource::~PNGFileImageSource() {
    delete pOriginalInput;
}

unsigned int PNGFileImageSource::GetMipmapCount() const {
    return 1;
}

}}}  // namespace Scaleform::Render::PNG
