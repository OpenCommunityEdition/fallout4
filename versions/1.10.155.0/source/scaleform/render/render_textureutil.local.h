#pragma once
#include "scaleform/render/render_image.h"

namespace Scaleform { namespace Render { class Palette; }}

namespace Scaleform {

namespace Render {

struct ScanlineConvert {
    Scaleform::Render::ImageFormat Source;  // 0x0
    Scaleform::Render::ImageFormat Dest;  // 0x4
    void (*CopyFunc)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *);  // 0x8
};

}  // namespace Render

}  // namespace Scaleform
