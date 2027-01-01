#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet { class FileChunk; class IDownloader; }
namespace bnet { namespace _impl { class SharedMutex; }}

namespace bnet {

class FileChunk {
public:
    ~FileChunk();
    BNetError GetNextChunk(unsigned char *, unsigned __int64);
    const unsigned char *GetBuffer() const { return m_buffer; }
    unsigned char *GetBuffer() { return m_buffer; }
    unsigned __int64 GetBytesRead() const { return m_bytesRead; }
    unsigned __int64 GetBytesToRead() const;
    float GetProgress() const;
    bool IsDownloadCompleted() const {
        if (m_bytesToRead == UNKNOWN_SIZE)
            return m_bytesRead == 0;
        return m_bytesToRead == 0;
    }
private:
    FileChunk(IDownloader *, unsigned char *, unsigned __int64, unsigned __int64, _impl::SharedMutex *);
    FileChunk(FileChunk &&);
    FileChunk(const FileChunk &);
    FileChunk &operator=(const FileChunk &);
    void UnsetDownloader();
public:
    static const unsigned __int64 UNKNOWN_SIZE;
private:
    IDownloader *m_fileDownloader;
    _impl::SharedMutex *m_fileDownloaderMutex;
    unsigned char *m_buffer;
    unsigned __int64 m_bytesRead;
    unsigned __int64 m_bytesToRead;
    bool m_chunkRequested;
};

}  // namespace bnet
