#pragma once
#include "bscore/bsassert.h"
#include <memory>
#include "bscore/memorymanager.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemenums.h"
#include "bssystem/bstsmartpointer.h"
#include <string.h>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/BSStorage.h"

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
    StreamBuffer(unsigned __int64 aCapacity) : Capacity(aCapacity), Buffer(aCapacity, 8) {
        BSASSERT(69, aCapacity > sizeof(unsigned __int64), "StreamBuffer must have at least enough room to hold a 64bit value for performance reason.");
        pHead = static_cast<unsigned char *>(Buffer.QPtr());
    }
    const unsigned char *QBuffer() const { return static_cast<const unsigned char *>(Buffer.QPtr()); }
    unsigned __int64 QPosition() const { return pHead - QBuffer(); }
    unsigned __int64 QAvailableSize() const { return Capacity - QPosition(); }
    void Reset() { pHead = static_cast<unsigned char *>(Buffer.QPtr()); }

    template <class T>
    void Write(T aValue) {
        *reinterpret_cast<T *>(pHead) = aValue;
        pHead += sizeof(T);
    }

    void Write(unsigned __int64 aSize, const unsigned char *apData) {
        BSmemcpy(pHead, QAvailableSize(), apData, aSize);
        pHead += aSize;
    }

    void WriteString(const char *apValue, bool aUseShortLength) {
        unsigned int uiLength = apValue ? static_cast<unsigned int>(strlen(apValue)) : 0;
        if (aUseShortLength)
            Write(static_cast<unsigned short>(uiLength));
        else
            Write(uiLength);
        if (uiLength)
            Write(uiLength, reinterpret_cast<const unsigned char *>(apValue));
    }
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
    BSStorage() : UseStreamBuffer(false) {}

    template <class T>
    BSStorageDefs::ErrorCode Read(T &arValue) const {
        __declspec(align(8)) unsigned char ucBytes[sizeof(T)];
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), ucBytes);
        if (eResult == BSStorageDefs::NONE)
            arValue = *reinterpret_cast<T *>(ucBytes);
        return eResult;
    }

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue) {
        BSStorageDefs::ErrorCode eResult;
        if (QUseStreamBuffer()) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::NONE)
                upStreamBuffer->Write(aValue);
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&aValue));
        }
        return eResult;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString &arkValue, bool abUseShortStrLen) const {
        BSFixedStringCS value;
        BSStorageDefs::ErrorCode eResult = ReadString(value, abUseShortStrLen);
        arkValue = BSFixedString(value);
        return eResult;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS &arkValue, bool abUseShortStrLen) const {
        BSStorageDefs::ErrorCode eResult;
        unsigned int uiLength = 0;
        if (abUseShortStrLen) {
            unsigned short usLength = 0;
            eResult = Read(usLength);
            uiLength = usLength;
        } else {
            eResult = Read(uiLength);
        }
        if (eResult == BSStorageDefs::NONE) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char *pString = static_cast<char *>(buffer.QPtr());
                eResult = Read(uiLength, reinterpret_cast<unsigned char *>(pString));
                pString[uiLength] = '\0';
                arkValue << pString;
            } else {
                arkValue = BSFixedStringCS::QEmptyString();
            }
        }
        return eResult;
    }

    BSStorageDefs::ErrorCode WriteString(const char *akValue, bool abUseShortStrLen) {
        BSStorageDefs::ErrorCode eResult;
        unsigned int uiLength = akValue ? static_cast<unsigned int>(strlen(akValue)) : 0;
        BSASSERT(278, !abUseShortStrLen || uiLength <= 0xFFFF, "String too long for short size header");
        if (QUseStreamBuffer()) {
            eResult = PrepareStreamBuffer(uiLength + (abUseShortStrLen ? sizeof(unsigned short) : sizeof(unsigned int)));
            if (eResult == BSStorageDefs::NONE)
                upStreamBuffer->WriteString(akValue, abUseShortStrLen);
        } else {
            if (abUseShortStrLen)
                eResult = Write(static_cast<unsigned short>(uiLength));
            else
                eResult = Write(uiLength);
            if (eResult == BSStorageDefs::NONE && uiLength)
                eResult = Write(uiLength, reinterpret_cast<const unsigned char *>(akValue));
        }
        return eResult;
    }

protected:
    bool QUseStreamBuffer() const { return UseStreamBuffer && upStreamBuffer; }
    void SetUseStreamBuffer(bool aUse) { UseStreamBuffer = aUse; }
    // Makes room in the buffer: what is in it is written when the new data does not fit.
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize) {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::NONE;
        if (upStreamBuffer->QAvailableSize() < aSize) {
            eResult = FlushStreamBuffer();
            if (eResult == BSStorageDefs::NONE && upStreamBuffer->QAvailableSize() < aSize)
                eResult = BSStorageDefs::FAILED;
        }
        return eResult;
    }

    BSStorageDefs::ErrorCode FlushStreamBuffer() {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::NONE;
        if (upStreamBuffer->QPosition()) {
            SetUseStreamBuffer(false);
            eResult = Write(upStreamBuffer->QPosition(), upStreamBuffer->QBuffer());
            SetUseStreamBuffer(true);
            upStreamBuffer->Reset();
        }
        return eResult;
    }

private:
    BSStorage &operator=(const BSStorage &);
protected:
    std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer> > upStreamBuffer;
    bool UseStreamBuffer;
};
