#pragma once
#include "scaleform/render/imagefiles/render_imagefile.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace Render { class ImageFileReader; class ImageSource; struct ImageCreateArgs; }}
namespace Scaleform { namespace Render { namespace GTX { class FileReader; }}}

namespace Scaleform {

namespace Render {

namespace GTX {

class FileReader : public Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::GTX::FileReader, Scaleform::Render::ImageFileReader> {
public:
    virtual Scaleform::Render::ImageFileFormat GetFormat() const;
    virtual bool MatchFormat(Scaleform::File *, unsigned char *, unsigned __int64) const;
    virtual Scaleform::Render::ImageSource * ReadImageSource(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &) const;
    static Scaleform::Render::GTX::FileReader Instance;
};

}  // namespace GTX

}  // namespace Render

}  // namespace Scaleform
