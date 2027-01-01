#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet { class IUgcUploader; }
namespace bnet { namespace _impl { class SharedMutex; }}

namespace bnet {

class UgcChunkUploadResult {
public:
    enum Status {
        Completed,
        WaitingForNextChunk,
        Cancelled,
    };
    UgcChunkUploadResult(bnet::UgcChunkUploadResult::Status, unsigned __int64, unsigned __int64, bnet::IUgcUploader *, bnet::_impl::SharedMutex *);
    ~UgcChunkUploadResult();
    bnet::BNetError UploadNextChunk(const unsigned char *, unsigned __int64);
    bnet::UgcChunkUploadResult::Status GetStatus() const;
    unsigned __int64 GetLastChunkId() const;
    unsigned __int64 GetUploadId() const;
private:
    void DetachUploader();
    bnet::IUgcUploader * m_uploader;  // 0x0
    bnet::UgcChunkUploadResult::Status m_status;  // 0x8
    unsigned __int64 m_lastChunkId;  // 0x10
    unsigned __int64 m_uploadId;  // 0x18
    bnet::_impl::SharedMutex * m_uploaderMutex;  // 0x20
};

}  // namespace bnet
