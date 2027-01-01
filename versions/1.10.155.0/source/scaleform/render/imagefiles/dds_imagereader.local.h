#pragma once
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace Render { class ImageData; class Palette; }}

namespace Scaleform {

namespace Render {

namespace DDS {

enum DDSFlags {
    DDSF_CAPS = 1,
    DDSF_HEIGHT,
    DDSF_WIDTH = 4,
    DDSF_PITCH = 8,
    DDSF_BACKBUFFERCOUNT = 32,
    DDSF_ZBUFFERBITDEPTH = 64,
    DDSF_ALPHABITDEPTH = 128,
    DDSF_LPSURFACE = 0x800,
    DDSF_PIXELFORMAT = 0x1000,
    DDSF_CKDESTOVERLAY = 0x2000,
    DDSF_CKDESTBLT = 0x4000,
    DDSF_CKSRCOVERLAY = 0x8000,
    DDSF_CKSRCBLT = 0x10000,
    DDSF_MIPMAPCOUNT = 0x20000,
    DDSF_REFRESHRATE = 0x40000,
    DDSF_LINEARSIZE = 0x80000,
    DDSF_TEXTURESTAGE = 0x100000,
    DDSF_FVF = 0x200000,
    DDSF_SRCVBHANDLE = 0x400000,
    DDSF_DEPTH = 0x800000,
};

enum DDSPixelFormat {
    DDSPF_ALPHAPIXELS = 1,
    DDSPF_ALPHA,
    DDSPF_FOURCC = 4,
    DDSPF_PALETTEINDEXED4 = 8,
    DDSPF_PALETTEINDEXEDTO8 = 16,
    DDSPF_PALETTEINDEXED8 = 32,
    DDSPF_RGB = 64,
    DDSPF_COMPRESSED = 128,
};

struct DDSDescr {
    DDSDescr();
    static unsigned char CalcShiftByMask(unsigned long);
    void CalcShifts();
    unsigned long RGBBitCount;  // 0x0
    unsigned long RBitMask;  // 0x4
    unsigned long GBitMask;  // 0x8
    unsigned long BBitMask;  // 0xc
    unsigned long ABitMask;  // 0x10
    bool HasAlpha;  // 0x14
    unsigned char ShiftR;  // 0x15
    unsigned char ShiftG;  // 0x16
    unsigned char ShiftB;  // 0x17
    unsigned char ShiftA;  // 0x18
};

struct DDSHeaderInfo {
    DDSHeaderInfo();
    unsigned long Width;  // 0x0
    unsigned long Height;  // 0x4
    unsigned long Pitch;  // 0x8
    Scaleform::Render::ImageFormat Format;  // 0xc
    unsigned long MipmapCount;  // 0x10
    Scaleform::Render::DDS::DDSDescr DDSFmt;  // 0x14
    bool OppositeEndian;  // 0x30
};

class DDSFileImageSource : public Scaleform::Render::FileImageSource {
public:
    DDSFileImageSource(Scaleform::File *, Scaleform::Render::ImageFormat);
    virtual ~DDSFileImageSource();
    bool ReadHeader();
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual unsigned int GetMipmapCount() const;
private:
    unsigned char ImageDesc;  // 0x38
    Scaleform::Render::DDS::DDSHeaderInfo HeaderInfo;  // 0x3c
};

}  // namespace DDS

}  // namespace Render

}  // namespace Scaleform
