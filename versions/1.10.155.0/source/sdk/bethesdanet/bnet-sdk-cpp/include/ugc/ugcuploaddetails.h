#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet { class UgcUploadDetails; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcUploadDetails {
public:
    UgcUploadDetails(bnet::UgcUploadDetails &&);
    UgcUploadDetails(const bnet::UgcUploadDetails &);
    UgcUploadDetails();
    const char * GetStartTime() const;
    unsigned __int64 GetSize() const;
    unsigned __int64 GetBytesUploaded() const;
    bnet::_impl::FixedString<65, 1, 1, bnet::_impl::StdAllocator<char> > GetChecksum() const;
    const char * GetFilename() const;
    unsigned __int64 GetUploadId() const;
    unsigned __int64 GetPartCount() const;
    bnet::BNetError GetError() const;
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > GetContentId() const;
    bool IsMultipart() const;
    bnet::UgcType::UploadStatus GetStatus() const;
private:
    bnet::UgcType::UploadStatus & GetRefStatus();
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefStartTime();
    unsigned __int64 & GetRefSize();
    unsigned __int64 & GetRefBytesUploaded();
    bnet::_impl::FixedString<65, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefChecksum();
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefFilename();
    unsigned __int64 & GetRefUploadId();
    unsigned __int64 & GetRefPartCount();
    bnet::BNetError & GetRefError();
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefContentId();
    bnet::UgcType::UploadStatus m_status;  // 0x0
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_startDateTime;  // 0x8
    unsigned __int64 m_size;  // 0x50
    unsigned __int64 m_bytesUploaded;  // 0x58
    bnet::_impl::FixedString<65, 1, 1, bnet::_impl::StdAllocator<char> > m_checksum;  // 0x60
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > m_filename;  // 0xc8
    unsigned __int64 m_uploadId;  // 0x1e8
    unsigned __int64 m_partCount;  // 0x1f0
    bnet::BNetError m_error;  // 0x1f8
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_contentId;  // 0x200
};

}  // namespace bnet
