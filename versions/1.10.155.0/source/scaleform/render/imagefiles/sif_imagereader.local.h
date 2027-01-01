#pragma once
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/imagefiles/sif_imagefile.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace Render { class Palette; }}

namespace Scaleform {

namespace Render {

namespace SIF {

class SIFFileImageSource : public Scaleform::Render::FileImageSource {
public:
    SIFFileImageSource(Scaleform::File *, Scaleform::Render::ImageFormat);
    virtual ~SIFFileImageSource();
    bool ReadHeader();
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual unsigned int GetMipmapCount() const;
private:
    Scaleform::Render::ImageData Data;  // 0x38
    Scaleform::Render::SIF::SIFHeaderInfo HeaderInfo;  // 0x78
};

}  // namespace SIF

}  // namespace Render

}  // namespace Scaleform
