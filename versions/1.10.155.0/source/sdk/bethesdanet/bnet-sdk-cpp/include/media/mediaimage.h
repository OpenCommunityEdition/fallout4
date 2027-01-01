#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/media/mediaimagefile.h"

namespace bnet { class MediaImage; }

namespace bnet {

class MediaImage {
public:
    enum SizeOption {
        ExactSize,
        BestQualityMatch,
        RequestedSizeOrSmaller,
    };
    typedef _impl::FixedVector<MediaImageFile, 3> FileArrayT;
private:
    MediaImage();
public:
    MediaImage(MediaImage &&);
    MediaImage(const MediaImage &);
    MediaImage &operator=(MediaImage &&);
    MediaImage &operator=(const MediaImage &);
private:
    _impl::FixedString<70> &GetName();
public:
    const char *GetName() const { return m_name.c_str(); }
    const MediaImageFile *FindFile(MediaImageFile::Size, MediaImage::SizeOption) const;
private:
    _impl::FixedVector<MediaImageFile, 3> &GetFiles();
public:
    const _impl::FixedVector<MediaImageFile, 3> &GetFiles() const;
    static const unsigned __int64 FILE_ARRAY_SIZE;
private:
    _impl::FixedString<70> m_name;
    _impl::FixedVector<MediaImageFile, 3> m_files;
};

}  // namespace bnet
