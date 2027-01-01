#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/png_imagefile.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/render_image.h"

struct png_info_def;
struct png_struct_def;
namespace Scaleform { class File; }
namespace Scaleform { namespace Render { class Image; class ImageData; class ImageUpdateSync; class Palette; struct ImageCreateArgs; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace PNG { class Input; }}}

namespace Scaleform {

namespace Render {

namespace PNG {

struct PngContext {
    png_struct_def * png_ptr;  // 0x0
    png_info_def * info_ptr;  // 0x8
    unsigned int width;  // 0x10
    unsigned int height;  // 0x14
    int bitDepth;  // 0x18
    int colorType;  // 0x1c
    int interlaceType;  // 0x20
    unsigned int ulRowBytes;  // 0x24
    char errorMessage[100];  // 0x28
    char filePath[256];  // 0x8c
};

class LibPNGInput : public Scaleform::Render::PNG::Input {
public:
    LibPNGInput(Scaleform::File *);
private:
    LibPNGInput();
public:
    virtual int ReadData(void **);
    virtual int ReadScanline(unsigned char *);
    bool IsValid() const;
    bool StartImage();
    virtual Scaleform::Render::Size<unsigned long> GetSize() const;
    virtual bool Decode(Scaleform::Render::ImageFormat, Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *);
    virtual ~LibPNGInput();
private:
    Scaleform::Render::PNG::PngContext Context;  // 0x8
    Scaleform::Ptr<Scaleform::File> pFile;  // 0x198
public:
    bool IsInitialized;  // 0x1a0
};

class MemoryBufferImage : public Scaleform::Render::MemoryBufferImage {
public:
    MemoryBufferImage(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageUpdateSync *, Scaleform::File *, __int64, unsigned __int64);
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
};

class PNGFileImageSource : public Scaleform::Render::FileImageSource {
public:
    PNGFileImageSource(Scaleform::File *, Scaleform::Render::ImageFormat);
    virtual ~PNGFileImageSource();
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual Scaleform::Render::Image * CreateCompatibleImage(const Scaleform::Render::ImageCreateArgs &);
    bool ReadHeader();
    virtual unsigned int GetMipmapCount() const;
private:
    Scaleform::Render::ImageFormat SourceFormat;  // 0x38
    Scaleform::Render::PNG::Input * pOriginalInput;  // 0x40
};

}  // namespace PNG

}  // namespace Render

}  // namespace Scaleform
