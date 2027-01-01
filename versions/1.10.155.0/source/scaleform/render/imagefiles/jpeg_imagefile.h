#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/imagefiles/render_imagefile.h"
#include "scaleform/render/imagefiles/render_imagefileutil.h"
#include "scaleform/render/render_image.h"

namespace Scaleform { class File; class MemoryHeap; }
namespace Scaleform { namespace Render { class Image; class ImageData; class ImageSource; class ImageUpdateSync; class MemoryBufferImage; class Palette; struct ImageCreateArgs; template <class T> class Size; }}
namespace Scaleform { namespace Render { namespace JPEG { class Input; class Output; struct ExtraData; struct ImageWriteArgs; }}}

namespace Scaleform {

namespace Render {

namespace JPEG {

class AbstractReader : public Scaleform::Render::ImageFileReader {
public:
    virtual Scaleform::Render::ImageSource * CreateImageSource(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &, Scaleform::Render::JPEG::ExtraData *, unsigned __int64, bool) const = 0;
    virtual Scaleform::Render::MemoryBufferImage * CreateMemoryBufferImage(Scaleform::File *, const Scaleform::Render::ImageCreateArgs &, const Scaleform::Render::Size<unsigned long> &, unsigned __int64) = 0;
    virtual Scaleform::Render::ImageSource * CreateWrapperImageSource(Scaleform::Render::Image *) const = 0;
    virtual Scaleform::Render::JPEG::Input * CreateInput(Scaleform::File *) const = 0;
    virtual Scaleform::Render::JPEG::Input * CreateSwfJpeg2HeaderOnly(Scaleform::File *) const = 0;
    virtual Scaleform::Render::JPEG::Input * CreateSwfJpeg2HeaderOnly(const unsigned char *, unsigned __int64) const = 0;
    virtual Scaleform::Render::ImageFileFormat GetFormat() const;
};

class AbstractWriter : public Scaleform::Render::ImageFileWriter {
public:
    virtual Scaleform::Render::JPEG::Output * CreateOutput(Scaleform::File *, int, int, int) const = 0;
    virtual Scaleform::Render::JPEG::Output * CreateOutput(Scaleform::File *) const = 0;
    virtual Scaleform::Render::ImageFileFormat GetFormat() const;
};

struct ImageWriteArgs : public Scaleform::Render::ImageWriteArgs {
    ImageWriteArgs(const Scaleform::Render::JPEG::ImageWriteArgs &);
    ImageWriteArgs();
    int Quality;  // 0x4
};

struct ExtraData : public Scaleform::RefCountBase<Scaleform::Render::JPEG::ExtraData, 2> {
    virtual bool IsTableHeader() const { return false; }
    ExtraData(Scaleform::MemoryHeap *, unsigned __int64);
    ExtraData();
    virtual ~ExtraData() { Scaleform::Memory::pGlobalHeap->Free(Data); }
    void Allocate(Scaleform::MemoryHeap *, unsigned __int64);
    bool IsEmpty() const;
    unsigned char * Data;  // 0x10
    unsigned __int64 Size;  // 0x18
};

struct TablesHeader : public Scaleform::Render::JPEG::ExtraData {
    TablesHeader(Scaleform::MemoryHeap *, unsigned __int64);
    virtual bool IsTableHeader() const { return true; }
};

class Input : public Scaleform::NewOverrideBase<2> {
public:
    virtual ~Input();
    virtual void DiscardPartialBuffer() = 0;
    virtual bool StartImage() = 0;
    virtual bool StartRawImage() = 0;
    virtual bool FinishImage() = 0;
    virtual bool AbortImage() = 0;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const = 0;
    virtual bool ReadScanline(unsigned char *) = 0;
    virtual bool ReadRawData(void **) = 0;
    virtual void * GetCInfo() = 0;
    virtual bool HasError() const = 0;
};

class Output : public Scaleform::NewOverrideBase<2> {
public:
    virtual ~Output();
    virtual void WriteScanline(const unsigned char *) = 0;
    virtual void WriteRawData(const void *) = 0;
    virtual void CopyCriticalParams(void *) = 0;
    virtual void * GetCInfo() = 0;
};

class MemoryBufferImage : public Scaleform::Render::MemoryBufferImage {
    Scaleform::Render::JPEG::ExtraData * GetExtraData() const;
    unsigned int GetFlags() const;
public:
    MemoryBufferImage(Scaleform::Render::JPEG::ExtraData *, Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageUpdateSync *, const unsigned char *, unsigned __int64);
    MemoryBufferImage(Scaleform::Render::JPEG::ExtraData *, Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageUpdateSync *, Scaleform::File *, __int64, unsigned __int64);
    MemoryBufferImage(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageUpdateSync *, Scaleform::File *, __int64, unsigned __int64, bool);
    virtual ~MemoryBufferImage();
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
private:
    union {
        Scaleform::Render::JPEG::ExtraData * pExtraData;  // 0x58
        unsigned __int64 Flags;  // 0x58
    };
};

}  // namespace JPEG

}  // namespace Render

}  // namespace Scaleform
