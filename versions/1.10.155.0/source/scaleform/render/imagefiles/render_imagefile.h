#pragma once
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { class File; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class Image; class ImageData; class ImageFileHandler; class ImageFileReader; class ImageFileWriter; class ImageSource; struct ImageCreateArgs; struct ImageWriteArgs; }}

namespace Scaleform {

namespace Render {

enum ImageFileFormat {
    ImageFile_Unopened,
    ImageFile_Unknown,
    ImageFile_JPEG,
    ImageFile_DDS,
    ImageFile_PNG,
    ImageFile_TGA,
    ImageFile_PVR,
    ImageFile_KTX,
    ImageFile_GXT,
    ImageFile_GTX,
    ImageFile_GNF,
    ImageFile_SIF,
    ImageFile_Other,
};

struct ImageWriteArgs {
    ImageWriteArgs(const Scaleform::Render::ImageWriteArgs &);
    ImageWriteArgs(Scaleform::Render::ImageFileFormat);
    Scaleform::Render::ImageFileFormat FileFormat;  // 0x0
};

class ImageFileHandler {
public:
    virtual ~ImageFileHandler() {}
    virtual Scaleform::Render::ImageFileFormat GetFormat() const { return Scaleform::Render::ImageFile_Unknown; }
    virtual bool IsReader() const { return false; }
    virtual bool IsWriter() const { return false; }
};

class ImageFileReader : public Scaleform::Render::ImageFileHandler {
public:
    virtual bool MatchFormat(Scaleform::File *, unsigned char *, unsigned __int64) const = 0;
    virtual Scaleform::Render::ImageSource * ReadImageSource(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &) const = 0;
    virtual Scaleform::Render::Image * Read(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &) const;
    virtual bool IsReader() const { return true; }
};

class ImageFileWriter : public Scaleform::Render::ImageFileHandler {
public:
    virtual bool Write(Scaleform::File *, const Scaleform::Render::ImageData &, const Scaleform::Render::ImageWriteArgs *) const = 0;
protected:
    static bool writeImage(Scaleform::File *, const Scaleform::Render::ImageFileWriter *, Scaleform::Render::Image *, const Scaleform::Render::ImageWriteArgs *);
public:
    virtual bool IsWriter() const { return true; }
};

template <class T, class U>
class ImageFileReader_Mixin : public Scaleform::Render::ImageFileReader {
public:
    static Scaleform::Render::Image * ReadImage(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &);
};

template <class T, class U>
class ImageFileWriter_Mixin : public Scaleform::Render::ImageFileWriter {
public:
    static bool WriteImage(Scaleform::File *, Scaleform::Render::Image *, const Scaleform::Render::ImageWriteArgs *);
    static bool WriteImage(Scaleform::File *, const Scaleform::Render::ImageData &, const Scaleform::Render::ImageWriteArgs *);
};

class ImageFileHandlerRegistry {
public:
    virtual ~ImageFileHandlerRegistry() {}
    virtual Scaleform::Render::Image * ReadImage(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &) const;
    ImageFileHandlerRegistry(unsigned int, ...);
    void AddHandler(Scaleform::Render::ImageFileHandler *);
    Scaleform::Render::ImageFileReader * GetReader(Scaleform::Render::ImageFileFormat);
    Scaleform::Render::ImageFileWriter * GetWriter(Scaleform::Render::ImageFileFormat);
    Scaleform::Render::ImageFileFormat DetectFormat(Scaleform::Render::ImageFileReader **, Scaleform::File *, unsigned char *, unsigned __int64);
private:
    Scaleform::Array<Scaleform::Render::ImageFileHandler *, 2, Scaleform::ArrayDefaultPolicy> Handlers;  // 0x8
};

}  // namespace Render

}  // namespace Scaleform
