#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet { class UgcUploadDetails; }

namespace bnet {

class UgcUploadDetails {
public:
    UgcUploadDetails(UgcUploadDetails &&);
    UgcUploadDetails(const UgcUploadDetails &);
    UgcUploadDetails();
    const char *GetStartTime() const;
    unsigned __int64 GetSize() const;
    unsigned __int64 GetBytesUploaded() const;
    _impl::FixedString<65> GetChecksum() const;
    const char *GetFilename() const;
    unsigned __int64 GetUploadId() const;
    unsigned __int64 GetPartCount() const;
    BNetError GetError() const;
    _impl::FixedString<10> GetContentId() const;
    bool IsMultipart() const;
    UgcType::UploadStatus GetStatus() const;
private:
    UgcType::UploadStatus &GetRefStatus();
    _impl::FixedString<33> &GetRefStartTime();
    unsigned __int64 &GetRefSize();
    unsigned __int64 &GetRefBytesUploaded();
    _impl::FixedString<65> &GetRefChecksum();
    _impl::FixedString<256> &GetRefFilename();
    unsigned __int64 &GetRefUploadId();
    unsigned __int64 &GetRefPartCount();
    BNetError &GetRefError();
    _impl::FixedString<10> &GetRefContentId();
    UgcType::UploadStatus m_status;
    _impl::FixedString<33> m_startDateTime;
    unsigned __int64 m_size;
    unsigned __int64 m_bytesUploaded;
    _impl::FixedString<65> m_checksum;
    _impl::FixedString<256> m_filename;
    unsigned __int64 m_uploadId;
    unsigned __int64 m_partCount;
    BNetError m_error;
    _impl::FixedString<10> m_contentId;
};

}  // namespace bnet
