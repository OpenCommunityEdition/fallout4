#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/media/imageformat.h"

namespace bnet { class MediaImageFile; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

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
    MediaImageFile(bnet::MediaImageFile &&);
    MediaImageFile(const bnet::MediaImageFile &);
    bnet::MediaImageFile & operator=(bnet::MediaImageFile &&);
    bnet::MediaImageFile & operator=(const bnet::MediaImageFile &);
private:
    bnet::_impl::FixedString<300, 1, 1, bnet::_impl::StdAllocator<char> > & GetUrl();
public:
    const char * GetUrl() const;
    bnet::ImageFormat GetFormat() const;
    unsigned __int64 GetFileSize() const;
    bnet::MediaImageFile::Size GetSize() const;
    unsigned __int64 GetWidth() const;
    unsigned __int64 GetHeight() const;
private:
    void SetFileSize(unsigned __int64);
    void SetSize(bnet::MediaImageFile::Size);
    bnet::_impl::FixedString<300, 1, 1, bnet::_impl::StdAllocator<char> > m_url;  // 0x0
    bnet::ImageFormat m_format;  // 0x150
    unsigned __int64 m_fileSize;  // 0x158
    bnet::MediaImageFile::Size m_size;  // 0x160
    unsigned __int64 m_width;  // 0x168
    unsigned __int64 m_height;  // 0x170
};

}  // namespace bnet
