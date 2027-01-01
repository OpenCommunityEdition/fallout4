#pragma once
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace GFx { class ImageResource; class LoadStates; class MovieDataDef; class MovieDefImpl; }}

namespace Scaleform {

namespace GFx {

class MovieImageLoadTask : public Scaleform::GFx::LoaderTask {
public:
    MovieImageLoadTask(Scaleform::GFx::MovieDataDef *, Scaleform::GFx::MovieDefImpl *, Scaleform::File *, Scaleform::GFx::FileTypeConstants::FileFormatType, Scaleform::GFx::LoadStates *);
    virtual void Execute();
    virtual void OnAbandon(bool);
    bool LoadingSucceeded() const;
private:
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef> pDef;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pDefImpl;  // 0x28
    Scaleform::Ptr<Scaleform::File> pImageFile;  // 0x30
    Scaleform::GFx::FileTypeConstants::FileFormatType ImageFormat;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::ImageResource> pImageRes;  // 0x40
};

}  // namespace GFx

}  // namespace Scaleform
