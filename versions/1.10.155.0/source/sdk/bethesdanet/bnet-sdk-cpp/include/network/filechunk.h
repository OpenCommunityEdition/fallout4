#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet { class FileChunk; class IDownloader; }
namespace bnet { namespace _impl { class SharedMutex; }}

namespace bnet {

class FileChunk {
public:
    ~FileChunk();
    bnet::BNetError GetNextChunk(unsigned char *, unsigned __int64);
    const unsigned char * GetBuffer() const;
    unsigned char * GetBuffer();
    unsigned __int64 GetBytesRead() const;
    unsigned __int64 GetBytesToRead() const;
    float GetProgress() const;
    bool IsDownloadCompleted() const;
private:
    FileChunk(bnet::IDownloader *, unsigned char *, unsigned __int64, unsigned __int64, bnet::_impl::SharedMutex *);
    FileChunk(bnet::FileChunk &&);
    FileChunk(const bnet::FileChunk &);
    bnet::FileChunk & operator=(const bnet::FileChunk &);
    void UnsetDownloader();
public:
    static const unsigned __int64 UNKNOWN_SIZE;
private:
    bnet::IDownloader * m_fileDownloader;  // 0x0
    bnet::_impl::SharedMutex * m_fileDownloaderMutex;  // 0x8
    unsigned char * m_buffer;  // 0x10
    unsigned __int64 m_bytesRead;  // 0x18
    unsigned __int64 m_bytesToRead;  // 0x20
    bool m_chunkRequested;  // 0x28
};

}  // namespace bnet
