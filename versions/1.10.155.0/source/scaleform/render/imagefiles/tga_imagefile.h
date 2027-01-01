#pragma once
#include "scaleform/render/imagefiles/render_imagefile.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace Render { class ImageData; class ImageFileReader; class ImageFileWriter; class ImageSource; struct ImageCreateArgs; struct ImageWriteArgs; }}
namespace Scaleform { namespace Render { namespace TGA { class FileReader; class FileWriter; }}}

namespace Scaleform {

namespace Render {

namespace TGA {

class FileReader : public Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::TGA::FileReader, Scaleform::Render::ImageFileReader> {
public:
    virtual Scaleform::Render::ImageFileFormat GetFormat() const { return Scaleform::Render::ImageFile_TGA; }
    virtual bool MatchFormat(Scaleform::File *, unsigned char *, unsigned __int64) const;
    virtual Scaleform::Render::ImageSource * ReadImageSource(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &) const;
    static Scaleform::Render::TGA::FileReader Instance;
};

class FileWriter : public Scaleform::Render::ImageFileWriter_Mixin<Scaleform::Render::TGA::FileWriter, Scaleform::Render::ImageFileWriter> {
public:
    virtual Scaleform::Render::ImageFileFormat GetFormat() const;
    virtual bool Write(Scaleform::File *, const Scaleform::Render::ImageData &, const Scaleform::Render::ImageWriteArgs *) const;
    static Scaleform::Render::TGA::FileWriter Instance;
};

enum TGAColorMapType {
    TGAColorMap_NotIncluded,
    TGAColorMap_Included,
};

enum TGAImageType {
    TGAImage_NoData,
    TGAImage_ColorMapped,
    TGAImage_TrueColor,
    TGAImage_BlackAndWhite,
    TGAImage_RLE_ColorMapped = 9,
    TGAImage_RLE_TrueColor,
    TGAImage_RLE_BlackAndWhite,
};

enum TGAImageDescBits {
    TGAImageDesc_TopToBottom = 32,
    TGAImageDesc_LeftToRight = 16,
    TGAImageDesc_ZeroMaskBits = 192,
};

}  // namespace TGA

}  // namespace Render

}  // namespace Scaleform
