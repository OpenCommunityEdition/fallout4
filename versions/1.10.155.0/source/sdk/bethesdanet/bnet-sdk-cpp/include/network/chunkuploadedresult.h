#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet { class ChunkUploadedResult; class IUploader; }
namespace bnet { namespace _impl { class SharedMutex; }}

namespace bnet {

class ChunkUploadedResult {
public:
    ~ChunkUploadedResult();
    bnet::BNetError UploadNextChunk(const unsigned char *, unsigned __int64);
    unsigned __int64 GetBytesWritten() const;
    unsigned __int64 GetBytesToWrite() const;
    float GetProgress() const;
    bool IsUploadCompleted() const;
private:
    ChunkUploadedResult(bnet::IUploader *, unsigned __int64, unsigned __int64, bnet::_impl::SharedMutex *);
    ChunkUploadedResult(bnet::ChunkUploadedResult &&);
    ChunkUploadedResult(const bnet::ChunkUploadedResult &);
    bnet::ChunkUploadedResult & operator=(const bnet::ChunkUploadedResult &);
    void UnsetUploader();
    bnet::IUploader * m_fileUploader;  // 0x0
    bnet::_impl::SharedMutex * m_fileUploaderMutex;  // 0x8
    unsigned __int64 m_bytesWritten;  // 0x10
    unsigned __int64 m_bytesToWrite;  // 0x18
    bool m_chunkUploadRequested;  // 0x20
};

}  // namespace bnet
