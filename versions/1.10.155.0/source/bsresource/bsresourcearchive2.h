#pragma once
#include "bscore/memorymanager.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "sdk/zlib/zlib127/zlib.h"

class BSEventFlag;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class Stream; }
namespace BSResource { namespace Archive2 { class DataReader; class ReaderStream; class RegisteredEvent; class StreamOpenedEvent; }}

namespace BSResource {

namespace Archive2 {

class StreamOpenedEvent {
    StreamOpenedEvent(const BSResource::Archive2::StreamOpenedEvent &);
public:
    StreamOpenedEvent(BSFixedString &&amStreamName, BSFixedString &&amSourceName, unsigned __int64 aStartOffset, unsigned int aSizeInArchive);
    ~StreamOpenedEvent();
private:
    BSResource::Archive2::StreamOpenedEvent & operator=(const BSResource::Archive2::StreamOpenedEvent &);
public:
    const BSFixedString StreamName;
    const BSFixedString SourceName;
    const unsigned __int64 StartOffset;
    const unsigned int SizeInArchive;
};

struct ClearRegistryEvent {
    ClearRegistryEvent() {}
    ~ClearRegistryEvent() {}
};

class IPathStringIterator {
public:
    virtual void operator()(const char *) const = 0;
};

class DataReader {
public:
    class DataLoader {
    public:
        DataLoader(unsigned __int64 aInitialPosition);
        ~DataLoader();
        void Reset();
        void MarkCurrentInitial();
        BSResource::ErrorCode FillIOBuffer(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream);
        BSResource::ErrorCode GetData(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, void *apData, unsigned __int64 aSize);
    private:
        static const unsigned __int64 IOBufferSizeC;
        MemoryManager::AutoScrapBuffer Buffer;
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
        unsigned __int64 InitialPosition;
        unsigned __int64 Position;
        unsigned __int64 IOBufferPos;
        unsigned __int64 IOBufferEnd;
    };
    class StringLoader : protected BSResource::Archive2::DataReader::DataLoader {
    public:
        StringLoader(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, unsigned __int64 aStringTableOffset, unsigned int aTotalStrings);
        ~StringLoader();
        unsigned int QTotalStrings() const;
        BSResource::ErrorCode NextString(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream);
        unsigned int QCurrentStringLength() const;
        const char *QCurrentString() const;
        BSResource::ErrorCode Reset(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream);
    private:
        char CurrentString[260];
        unsigned int TotalStrings;
        unsigned int NextStringIndex;
        unsigned short CurrentStringLength;
    };
private:
    DataReader(const BSResource::Archive2::DataReader &amRhs);
public:
    DataReader(BSResource::Archive2::DataReader &&amRhs);
    DataReader(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, BSResource::Archive2::DataReader::DataLoader *apDataLoader, BSResource::Archive2::DataReader::StringLoader *apStringLoader, unsigned int aTotalFiles);
    ~DataReader();
private:
    BSResource::Archive2::DataReader & operator=(const BSResource::Archive2::DataReader & amRhs);
public:
    BSResource::Archive2::DataReader & operator=(BSResource::Archive2::DataReader && amRhs);
    BSResource::ErrorCode Reset() const;
    unsigned int QTotalFiles() const { return TotalFiles; }
    BSResource::ErrorCode GetData(void *apBuffer, unsigned __int64 aSize) const;
    bool QHasStringData() const;
    BSResource::ErrorCode NextString() const;
    const char *QCurrentString() const;
    unsigned int QCurrentStringLength() const;
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &QStream() const { return spStream; }
private:
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSResource::Archive2::DataReader::DataLoader *pDataLoader;
    BSResource::Archive2::DataReader::StringLoader *pStringLoader;
    unsigned int TotalFiles;
};

class RegisteredEvent {
public:
    ~RegisteredEvent();
private:
    RegisteredEvent(BSResource::Archive2::DataReader &&amReader, const char *apNameText, unsigned int aContentsFormat, unsigned int aFileCount);
    RegisteredEvent(const BSResource::Archive2::RegisteredEvent &);
    BSResource::Archive2::RegisteredEvent & operator=(const BSResource::Archive2::RegisteredEvent &);
public:
    BSResource::Archive2::DataReader Reader;
    BSResource::ID NameID;
    const char *pNameText;
    unsigned int ContentsFormat;
    unsigned int FileCount;
};

class ReaderStream : public BSResource::Stream {
public:
    struct PlatformContext;
    struct StandardContext {
    private:
        StandardContext(const BSResource::Archive2::ReaderStream::StandardContext &);
    public:
        StandardContext(char *apBufferBase, unsigned int aInputBufferSize, unsigned int aInputBufferCount, unsigned int aOutputBufferSize, unsigned int aCompressedSize);
        ~StandardContext();
        BSResource::ErrorCode BeginMultiplexed(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspSource, unsigned __int64 aStartOffset, unsigned int &arPos);
        BSResource::ErrorCode UpdateInput(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspSource, unsigned __int64 aStartOffset, unsigned int &arPos, unsigned int aMultiplexedFlag);
    private:
        BSResource::Archive2::ReaderStream::StandardContext & operator=(const BSResource::Archive2::ReaderStream::StandardContext &);
    public:
        z_stream_s ZStream;
        void *pInputBufferA[2];
        char *pOutputBuffer;
        char *pCurrentOut;
        BSEventFlag *pEventFlag;
        unsigned int Tags[2];
        unsigned int TagVals[2];
        const unsigned int InputSize;
        const unsigned int OutputSize;
        unsigned int OutputAvail;
        unsigned int RemainIn;
        unsigned int RemainFetch;
        unsigned int WhichFetch;
        unsigned int WhichWait;
        unsigned int OffsetInDecompressed;
    };
private:
    ReaderStream();
protected:
    ReaderStream(const BSResource::Archive2::ReaderStream &arRhs);
public:
    ReaderStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspSource, unsigned __int64 aStartOffset, unsigned int aCompressedSize, unsigned int aUncompressedSize, const BSFixedString &arName, bool abPlatformStream, bool abEmbeddedName, unsigned char aDataFileIndex);
    virtual ~ReaderStream();
    unsigned __int64 QStartOffset() const;
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &QSource() const;
    unsigned int QSizeInArchive() const {
        if ((Flags & 0x300) != 0)
            return CompressedSize;
        return UncompressedSize;
    }
private:
    const BSResource::Archive2::ReaderStream & operator=(const BSResource::Archive2::ReaderStream &);
    virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspResult) const;
    virtual BSResource::ErrorCode DoOpen();
    virtual BSResource::ErrorCode DoRead(void *apBuffer, unsigned __int64 aBytes, unsigned __int64 &arRead) const;
    virtual BSResource::ErrorCode DoSeek(__int64 aOffset, BSResource::SeekMode aeWhence, unsigned __int64 &arPos) const;
    virtual BSResource::ErrorCode DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
    virtual BSResource::ErrorCode DoPrefetchAll(unsigned int aPriority) const;
    virtual void DoClose();
    virtual bool DoGetName(BSFixedString &arResult) const;
    virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspResult) const;
    virtual unsigned __int64 DoGetKey() const;
    virtual bool DoGetIsFromArchive() const;
    BSResource::ErrorCode CreateStandardContext();
    BSResource::ErrorCode StandardRead(void *apBuffer, unsigned __int64 aBytes, unsigned __int64 &arRead) const;
    BSResource::ErrorCode StandardSeek(unsigned __int64 aBytes, unsigned __int64 &arPos) const;
    void DestroyStandardContext();
    BSResource::ErrorCode CreatePlatformContext();
    BSResource::ErrorCode PlatformRead(void *, unsigned __int64, unsigned __int64 &) const;
    BSResource::ErrorCode PlatformSeek(unsigned __int64, unsigned __int64 &) const;
    void DestroyPlatformContext();
    static const unsigned int DataFileIndexMaskC;
    static const unsigned int CompressedStandardC;
    static const unsigned int CompressedPlatformC;
    static const unsigned int CompressedC;
    static const unsigned int CtxInFullReadC;
    static const unsigned int CtxInScrapHeapC;
    static const unsigned int CtxMultiplexedC;
    static const unsigned int EmbeddedNameC;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;
    union {
        BSResource::Archive2::ReaderStream::StandardContext *pStandardCtx;
        BSResource::Archive2::ReaderStream::PlatformContext *pPlatformCtx;
    };
    const unsigned __int64 StartOffset;
    BSFixedString Name;
    unsigned int CurrentRelativeOffset;
    unsigned int CompressedSize;
    unsigned int UncompressedSize;
    unsigned int Flags;
};

}  // namespace Archive2

}  // namespace BSResource
