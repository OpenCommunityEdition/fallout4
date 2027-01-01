#pragma once
#include "scaleform/render/imagefiles/render_imagefile.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace Render { class ImageFileReader; class ImageSource; struct ImageCreateArgs; }}
namespace Scaleform { namespace Render { namespace GXT { class FileReader; }}}

namespace Scaleform {

namespace Render {

namespace GXT {

class FileReader : public Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::GXT::FileReader, Scaleform::Render::ImageFileReader> {
public:
    virtual Scaleform::Render::ImageFileFormat GetFormat() const;
    virtual bool MatchFormat(Scaleform::File *, unsigned char *, unsigned __int64) const;
    virtual Scaleform::Render::ImageSource * ReadImageSource(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &) const;
    static Scaleform::Render::GXT::FileReader Instance;
};

}  // namespace GXT

}  // namespace Render

}  // namespace Scaleform
