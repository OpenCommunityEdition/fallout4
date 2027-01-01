#pragma once
#include <memory>
#include "bscore/memorymanager.h"
#include "bssystem/bssystemenums.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSFixedStringCS;
class BSStorage;
namespace BSStorageDefs { class StreamBuffer; }

namespace BSStorage_Internal {

template <class T>
struct IsValidStorageType {
    static const bool bResult;
};

}

namespace BSStorageDefs {

enum ErrorCode {
    NONE,
    FAILED,
    NOTSUPPORTED,
};

class StreamBuffer {
public:
    StreamBuffer(unsigned __int64 aCapacity);
    const unsigned char *QBuffer() const { return static_cast<const unsigned char *>(Buffer.QPtr()); }
    unsigned __int64 QPosition() const;
    unsigned __int64 QAvailableSize() const;
    void Reset();
    void Write(unsigned __int64 aSize, const unsigned char *apData);
    void WriteString(const char *apValue, bool aUseShortLength);
private:
    unsigned __int64 Capacity;
    MemoryManager::AutoScrapBuffer Buffer;
    unsigned char *pHead;
};

}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(__int64, BSStorageDefs::SeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64, unsigned char *) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char *) = 0;
private:
    BSStorage(const BSStorage &);
public:
    BSStorage();
    BSStorageDefs::ErrorCode ReadString(BSFixedString &arkValue, bool abUseShortStrLen) const;
    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS &arkValue, bool abUseShortStrLen) const;
    BSStorageDefs::ErrorCode WriteString(const char *akValue, bool abUseShortStrLen);
protected:
    bool QUseStreamBuffer() const;
    void SetUseStreamBuffer(bool aUse) { UseStreamBuffer = aUse; }
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);
    BSStorageDefs::ErrorCode FlushStreamBuffer();
private:
    BSStorage &operator=(const BSStorage &);
protected:
    std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer> > upStreamBuffer;
    bool UseStreamBuffer;
};
