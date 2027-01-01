#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace GFx { class ZlibSupportBase; }}
namespace Scaleform { namespace Render { class Image; class ImageData; class ImageUpdateSync; class Palette; struct ImageCreateArgs; template <class T> class Size; }}

namespace Scaleform {

namespace GFx {

class ZlibImageSource : public Scaleform::Render::FileImageSource {
public:
    enum SourceBitmapDataFormat {
        ColorMappedRGB,
        RGB16,
        RGB24,
        ColorMappedRGBA,
        RGBA,
    };
    ZlibImageSource(Scaleform::GFx::ZlibSupportBase *, Scaleform::File *, const Scaleform::Render::Size<unsigned long> &, Scaleform::GFx::ZlibImageSource::SourceBitmapDataFormat, Scaleform::Render::ImageFormat, unsigned short, unsigned __int64);
    virtual ~ZlibImageSource();
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual Scaleform::Render::Image * CreateCompatibleImage(const Scaleform::Render::ImageCreateArgs &);
    virtual unsigned int GetMipmapCount() const { return 1; }
protected:
    Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> Zlib;  // 0x38
    unsigned short ColorTableSize;  // 0x40
    Scaleform::GFx::ZlibImageSource::SourceBitmapDataFormat BitmapFormatId;  // 0x44
};

class MemoryBufferZlibImage : public Scaleform::Render::MemoryBufferImage {
public:
    MemoryBufferZlibImage(Scaleform::GFx::ZlibSupportBase *, Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, Scaleform::GFx::ZlibImageSource::SourceBitmapDataFormat, unsigned short, unsigned int, Scaleform::Render::ImageUpdateSync *, Scaleform::File *, __int64, unsigned __int64);
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
protected:
    Scaleform::Ptr<Scaleform::GFx::ZlibSupportBase> Zlib;  // 0x58
    unsigned short ColorTableSize;  // 0x60
    Scaleform::GFx::ZlibImageSource::SourceBitmapDataFormat BitmapFormatId;  // 0x64
};

}  // namespace GFx

}  // namespace Scaleform
