#include "scaleform/gfx/gfx_imagesupport.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

Scaleform::GFx::ZlibImageSource::ZlibImageSource(Scaleform::GFx::ZlibSupportBase *auiArg1, Scaleform::File *auiArg2,
    const Scaleform::Render::Size<unsigned long> &apArg3, Scaleform::GFx::ZlibImageSource::SourceBitmapDataFormat auiArg4,
    Scaleform::Render::ImageFormat auiArg5, unsigned short auiArg6,
    unsigned __int64 auiArg7) : Scaleform::Render::FileImageSource(auiArg2, auiArg5, auiArg7), Zlib(auiArg1), ColorTableSize(auiArg6),
    BitmapFormatId(auiArg4) {
    unsigned long uiValue = apArg3.Height;
    Size.Width = apArg3.Width;
    Size.Height = uiValue;
}
