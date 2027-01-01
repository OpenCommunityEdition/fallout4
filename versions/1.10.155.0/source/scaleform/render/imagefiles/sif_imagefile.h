#pragma once
#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace Render { class ImageData; class ImageFileReader; class ImageFileWriter; class ImageSource; struct ImageCreateArgs; struct ImageWriteArgs; }}
namespace Scaleform { namespace Render { namespace SIF { class FileReader; class FileWriter; struct ImageWriteArgs; }}}

namespace Scaleform {

namespace Render {

namespace SIF {

struct SIFHeaderInfo {
    unsigned char HeaderSize;  // 0x0
    Scaleform::Render::ImageFormat Format;  // 0x4
    unsigned long Height;  // 0x8
    unsigned long Width;  // 0xc
    unsigned short RawPlaneCount;  // 0x10
    unsigned char LevelCount;  // 0x12
    unsigned char Flags;  // 0x13
};

struct ImageWriteArgs : public Scaleform::Render::ImageWriteArgs {
    ImageWriteArgs(const Scaleform::Render::SIF::ImageWriteArgs &);
    ImageWriteArgs();
    Scaleform::Render::ImageFormat Format;  // 0x4
};

class FileReader : public Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::SIF::FileReader, Scaleform::Render::ImageFileReader> {
public:
    virtual Scaleform::Render::ImageFileFormat GetFormat() const { return Scaleform::Render::ImageFile_SIF; }
    virtual bool MatchFormat(Scaleform::File *, unsigned char *, unsigned __int64) const;
    virtual Scaleform::Render::ImageSource * ReadImageSource(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &) const;
    static Scaleform::Render::SIF::FileReader Instance;
};

class FileWriter : public Scaleform::Render::ImageFileWriter_Mixin<Scaleform::Render::SIF::FileWriter, Scaleform::Render::ImageFileWriter> {
public:
    virtual Scaleform::Render::ImageFileFormat GetFormat() const;
    virtual bool Write(Scaleform::File *, const Scaleform::Render::ImageData &, const Scaleform::Render::ImageWriteArgs *) const;
    static Scaleform::Render::SIF::FileWriter Instance;
};

}  // namespace SIF

}  // namespace Render

}  // namespace Scaleform
