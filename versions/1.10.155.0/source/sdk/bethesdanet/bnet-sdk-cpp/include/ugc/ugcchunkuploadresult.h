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
    UgcChunkUploadResult(UgcChunkUploadResult::Status, unsigned __int64, unsigned __int64, IUgcUploader *, _impl::SharedMutex *);
    ~UgcChunkUploadResult();
    BNetError UploadNextChunk(const unsigned char *, unsigned __int64);
    UgcChunkUploadResult::Status GetStatus() const { return m_status; }
    unsigned __int64 GetLastChunkId() const;
    unsigned __int64 GetUploadId() const;
private:
    void DetachUploader();
    IUgcUploader *m_uploader;
    UgcChunkUploadResult::Status m_status;
    unsigned __int64 m_lastChunkId;
    unsigned __int64 m_uploadId;
    _impl::SharedMutex *m_uploaderMutex;
};

}  // namespace bnet
