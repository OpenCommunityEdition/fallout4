#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/media/mediaimagefile.h"

namespace bnet { class MediaImage; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class MediaImage {
public:
    enum SizeOption {
        ExactSize,
        BestQualityMatch,
        RequestedSizeOrSmaller,
    };
    typedef bnet::_impl::FixedVector<bnet::MediaImageFile, 3, 1, bnet::_impl::StdAllocator<bnet::MediaImageFile> > FileArrayT;
private:
    MediaImage();
public:
    MediaImage(bnet::MediaImage &&);
    MediaImage(const bnet::MediaImage &);
    bnet::MediaImage & operator=(bnet::MediaImage &&);
    bnet::MediaImage & operator=(const bnet::MediaImage &);
private:
    bnet::_impl::FixedString<70, 1, 1, bnet::_impl::StdAllocator<char> > & GetName();
public:
    const char * GetName() const;
    const bnet::MediaImageFile * FindFile(bnet::MediaImageFile::Size, bnet::MediaImage::SizeOption) const;
private:
    bnet::_impl::FixedVector<bnet::MediaImageFile, 3, 1, bnet::_impl::StdAllocator<bnet::MediaImageFile> > & GetFiles();
public:
    const bnet::_impl::FixedVector<bnet::MediaImageFile, 3, 1, bnet::_impl::StdAllocator<bnet::MediaImageFile> > & GetFiles() const;
    static const unsigned __int64 FILE_ARRAY_SIZE;
private:
    bnet::_impl::FixedString<70, 1, 1, bnet::_impl::StdAllocator<char> > m_name;  // 0x0
    bnet::_impl::FixedVector<bnet::MediaImageFile, 3, 1, bnet::_impl::StdAllocator<bnet::MediaImageFile> > m_files;  // 0x68
};

}  // namespace bnet
