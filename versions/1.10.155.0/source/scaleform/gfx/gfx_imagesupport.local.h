#pragma once
#include "scaleform/gfx/gfx_imagesupport.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class File; }

namespace Scaleform {

namespace GFx {

namespace `anonymous-namespace' {

struct Params {
    Params(void **, unsigned int, Scaleform::Render::ImageFormat);
    Scaleform::Render::ImageScanlineBuffer<2048> SourceScanline;  // 0x0
    Scaleform::Render::ImageScanlineBuffer<1024> AlphaScanline;  // 0x840
    Scaleform::Render::ImageScanlineBuffer<2048> ScanlineWithAlpha0;  // 0xc80
    Scaleform::Render::ImageScanlineBuffer<2048> ScanlineWithAlpha1;  // 0x14c0
    Scaleform::Render::ImageScanlineBuffer<2048> ScanlineWithAlpha2;  // 0x1d00
    Scaleform::Render::ImageScanlineBuffer<2048> * ScanlineWithAlphas[3];  // 0x2540
    Scaleform::Render::ImageScanlineBuffer<4096> FinalScanline;  // 0x2558
    Scaleform::Ptr<Scaleform::File> ZlibFile;  // 0x3598
    void ** Jin;  // 0x35a0
    unsigned int Width;  // 0x35a8
    bool Success;  // 0x35ac
};

struct ZlibDecodeParams {
    Scaleform::Render::ImageFormat Format;  // 0x0
    Scaleform::GFx::ZlibImageSource::SourceBitmapDataFormat SrcFormat;  // 0x4
    Scaleform::Render::Size<unsigned long> Size;  // 0x8
    Scaleform::Ptr<Scaleform::File> ZlibFile;  // 0x10
    unsigned int ColorTableSize;  // 0x18
};

}  // namespace `anonymous-namespace'

}  // namespace GFx

}  // namespace Scaleform
