#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class File; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class Image; class ImageData; class ImageUpdateSync; class MemoryBufferImage; class Palette; class Texture; class TextureManager; }}

namespace Scaleform {

namespace Render {

class FileImageSource : public Scaleform::Render::ImageSource {
public:
    virtual unsigned int GetUse() const;
    FileImageSource(Scaleform::File *, Scaleform::Render::ImageFormat, unsigned __int64);
    virtual ~FileImageSource();
    virtual Scaleform::Render::ImageFormat GetFormat() const;
    virtual Scaleform::Render::Size<unsigned long> GetSize() const;
    virtual Scaleform::Render::Image * GetAsImage();
protected:
    bool seekFileToDecodeStart() const;
    Scaleform::Render::ImageFormat Format;  // 0x10
    Scaleform::Render::Size<unsigned long> Size;  // 0x14
    unsigned int Use;  // 0x1c
    Scaleform::Ptr<Scaleform::File> pFile;  // 0x20
    __int64 FilePos;  // 0x28
    unsigned __int64 FileLen;  // 0x30
};

class MemoryBufferImage : public Scaleform::Render::Image {
public:
    MemoryBufferImage(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageUpdateSync *, const unsigned char *, unsigned __int64);
    MemoryBufferImage(Scaleform::Render::ImageFormat, const Scaleform::Render::Size<unsigned long> &, unsigned int, Scaleform::Render::ImageUpdateSync *, Scaleform::File *, __int64, unsigned __int64);
    virtual Scaleform::Render::ImageFormat GetFormat() const { return Format; }
    virtual unsigned int GetUse() const { return Use; }
    virtual Scaleform::Render::Size<unsigned long> GetSize() const { return Size; }
    virtual Scaleform::Render::Texture * GetTexture(Scaleform::Render::TextureManager *);
    virtual unsigned int GetMipmapCount() const { return 1; }
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const = 0;
    virtual Scaleform::Render::Image * GetAsImage() { return this; }
    virtual Scaleform::Render::MemoryBufferImage * GetAsMemoryImage() { return this; }
    bool GetImageDataBits(const unsigned char **, unsigned __int64 *);
    void SetImageSize(Scaleform::Render::Size<unsigned long>);
    void SetFormat(Scaleform::Render::ImageFormat);
protected:
    Scaleform::Render::ImageFormat Format;  // 0x28
    Scaleform::Render::Size<unsigned long> Size;  // 0x2c
    unsigned int Use;  // 0x34
    Scaleform::ArrayLH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> FileData;  // 0x38
    Scaleform::StringLH FilePath;  // 0x50
};

class FileHeaderReaderImpl {
public:
    FileHeaderReaderImpl(Scaleform::File *, unsigned char *, unsigned __int64, unsigned char *, unsigned char);
    unsigned char * GetPtr() const { return pHeader; }
protected:
    unsigned char * pHeader;  // 0x0
};

template <int T>
class FileHeaderReader : public Scaleform::Render::FileHeaderReaderImpl {
public:
    FileHeaderReader(Scaleform::File *, unsigned char *, unsigned __int64);
    unsigned char operator[](unsigned int) const;
    operator bool() const;
    bool operator!() const;
private:
    unsigned char Buffer[T];
};

class ImageScanlineBufferImpl {
public:
    typedef void (*CopyFunc)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *);
    ImageScanlineBufferImpl(Scaleform::Render::ImageFormat, unsigned int, Scaleform::Render::ImageFormat, unsigned char *, unsigned __int64);
    ~ImageScanlineBufferImpl();
    bool IsValid() const;
    unsigned char * GetReadBuffer() const { return pReadScanline; }
    unsigned __int64 GetReadSize() const { return ReadScanlineSize; }
    void ConvertReadBuffer(unsigned char *, Scaleform::Render::Palette *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *);
private:
    Scaleform::Render::ImageFormat ReadFormat;  // 0x0
    Scaleform::Render::ImageFormat ConvertSourceFormat;  // 0x4
    unsigned int Width;  // 0x8
    unsigned char * pReadScanline;  // 0x10
    unsigned char * pConvertScanline;  // 0x18
    unsigned __int64 ReadScanlineSize;  // 0x20
    unsigned __int64 ConvertScanlineSize;  // 0x28
    void (*pConvertFunc)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *);  // 0x30
    bool BuffersAllocated;  // 0x38
};

template <int T>
class ImageScanlineBuffer : public Scaleform::Render::ImageScanlineBufferImpl {
public:
    ImageScanlineBuffer(Scaleform::Render::ImageFormat, unsigned int, Scaleform::Render::ImageFormat);
private:
    unsigned char TempBuffer[T];
};

}  // namespace Render

}  // namespace Scaleform
