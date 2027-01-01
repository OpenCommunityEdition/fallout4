#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/media/imageformat.h"

namespace bnet { class MediaImageFile; }

namespace bnet {

class MediaImageFile {
public:
    enum Size {
        Small,
        Medium,
        Large,
    };
private:
    MediaImageFile();
public:
    MediaImageFile(MediaImageFile &&);
    MediaImageFile(const MediaImageFile &);
    MediaImageFile &operator=(MediaImageFile &&);
    MediaImageFile &operator=(const MediaImageFile &);
private:
    _impl::FixedString<300> &GetUrl();
public:
    const char *GetUrl() const { return m_url.c_str(); }
    ImageFormat GetFormat() const;
    unsigned __int64 GetFileSize() const { return m_fileSize; }
    MediaImageFile::Size GetSize() const;
    unsigned __int64 GetWidth() const;
    unsigned __int64 GetHeight() const;
private:
    void SetFileSize(unsigned __int64);
    void SetSize(MediaImageFile::Size);
    _impl::FixedString<300> m_url;
    ImageFormat m_format;
    unsigned __int64 m_fileSize;
    MediaImageFile::Size m_size;
    unsigned __int64 m_width;
    unsigned __int64 m_height;
};

}  // namespace bnet
