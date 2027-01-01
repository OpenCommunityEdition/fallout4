#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet { class ChunkUploadedResult; class IUploader; }
namespace bnet { namespace _impl { class SharedMutex; }}

namespace bnet {

class ChunkUploadedResult {
public:
    ~ChunkUploadedResult();
    BNetError UploadNextChunk(const unsigned char *, unsigned __int64);
    unsigned __int64 GetBytesWritten() const;
    unsigned __int64 GetBytesToWrite() const;
    float GetProgress() const;
    bool IsUploadCompleted() const;
private:
    ChunkUploadedResult(IUploader *, unsigned __int64, unsigned __int64, _impl::SharedMutex *);
    ChunkUploadedResult(ChunkUploadedResult &&);
    ChunkUploadedResult(const ChunkUploadedResult &);
    ChunkUploadedResult &operator=(const ChunkUploadedResult &);
    void UnsetUploader();
    IUploader *m_fileUploader;
    _impl::SharedMutex *m_fileUploaderMutex;
    unsigned __int64 m_bytesWritten;
    unsigned __int64 m_bytesToWrite;
    bool m_chunkUploadRequested;
};

}  // namespace bnet
