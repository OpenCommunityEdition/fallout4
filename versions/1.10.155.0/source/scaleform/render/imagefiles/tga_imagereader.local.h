#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { class File; class MemoryHeap; }
namespace Scaleform { namespace Render { class ImageData; class Palette; }}

namespace Scaleform {

namespace Render {

namespace TGA {

class TGAFileImageSource : public Scaleform::Render::FileImageSource {
public:
    TGAFileImageSource(Scaleform::File *, Scaleform::Render::ImageFormat);
    bool ReadHeader(Scaleform::MemoryHeap *);
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual unsigned int GetMipmapCount() const;
private:
    Scaleform::Render::ImageFormat SourceFormat;  // 0x38
    unsigned char ImageDesc;  // 0x3c
    Scaleform::Ptr<Scaleform::Render::Palette> pColorMap;  // 0x40
};

}  // namespace TGA

}  // namespace Render

}  // namespace Scaleform
