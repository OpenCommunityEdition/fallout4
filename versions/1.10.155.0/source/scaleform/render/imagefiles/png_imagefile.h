#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace Render { class ImageData; class ImageFileReader; class ImageFileWriter; class ImageSource; class Palette; struct ImageCreateArgs; struct ImageWriteArgs; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace PNG { class FileReader; class FileWriter; class Input; }}}

namespace Scaleform {

namespace Render {

namespace PNG {

class Input : public Scaleform::NewOverrideBase<2> {
public:
    virtual ~Input() {}
    virtual int ReadData(void **) = 0;
    virtual int ReadScanline(unsigned char *) = 0;
    virtual bool Decode(Scaleform::Render::ImageFormat, Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) = 0;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const = 0;
};

class FileReader : public Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::PNG::FileReader, Scaleform::Render::ImageFileReader> {
public:
    virtual Scaleform::Render::PNG::Input * CreateInput(Scaleform::File *) const;
    virtual Scaleform::Render::ImageFileFormat GetFormat() const { return Scaleform::Render::ImageFile_PNG; }
    virtual bool MatchFormat(Scaleform::File *, unsigned char *, unsigned __int64) const;
    virtual Scaleform::Render::ImageSource * ReadImageSource(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &) const;
    static Scaleform::Render::PNG::FileReader Instance;
};

class FileWriter : public Scaleform::Render::ImageFileWriter_Mixin<Scaleform::Render::PNG::FileWriter, Scaleform::Render::ImageFileWriter> {
public:
    virtual Scaleform::Render::ImageFileFormat GetFormat() const { return Scaleform::Render::ImageFile_PNG; }
    virtual bool Write(Scaleform::File *, const Scaleform::Render::ImageData &, const Scaleform::Render::ImageWriteArgs *) const;
    static Scaleform::Render::PNG::FileWriter Instance;
};

}  // namespace PNG

}  // namespace Render

}  // namespace Scaleform
