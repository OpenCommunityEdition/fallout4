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
    StreamOpenedEvent(BSFixedString && amStreamName, BSFixedString && amSourceName, unsigned __int64 aStartOffset, unsigned int aSizeInArchive);
    ~StreamOpenedEvent();
private:
    BSResource::Archive2::StreamOpenedEvent & operator=(const BSResource::Archive2::StreamOpenedEvent &);
public:
    const BSFixedString StreamName;  // 0x0
    const BSFixedString SourceName;  // 0x8
    const unsigned __int64 StartOffset;  // 0x10
    const unsigned int SizeInArchive;  // 0x18
};

struct ClearRegistryEvent {
    ClearRegistryEvent();
    ~ClearRegistryEvent();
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
        BSResource::ErrorCode FillIOBuffer(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream);
        BSResource::ErrorCode GetData(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, void * apData, unsigned __int64 aSize);
    private:
        static const unsigned __int64 IOBufferSizeC;
        MemoryManager::AutoScrapBuffer Buffer;  // 0x0
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // 0x8
        unsigned __int64 InitialPosition;  // 0x10
        unsigned __int64 Position;  // 0x18
        unsigned __int64 IOBufferPos;  // 0x20
        unsigned __int64 IOBufferEnd;  // 0x28
    };
    class StringLoader : protected BSResource::Archive2::DataReader::DataLoader {
    public:
        StringLoader(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, unsigned __int64 aStringTableOffset, unsigned int aTotalStrings);
        ~StringLoader();
        unsigned int QTotalStrings() const;
        BSResource::ErrorCode NextString(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream);
        unsigned int QCurrentStringLength() const;
        const char * QCurrentString() const;
        BSResource::ErrorCode Reset(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream);
    private:
        char CurrentString[260];  // 0x30
        unsigned int TotalStrings;  // 0x134
        unsigned int NextStringIndex;  // 0x138
        unsigned short CurrentStringLength;  // 0x13c
    };
private:
    DataReader(const BSResource::Archive2::DataReader & amRhs);
public:
    DataReader(BSResource::Archive2::DataReader && amRhs);
    DataReader(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, BSResource::Archive2::DataReader::DataLoader * apDataLoader, BSResource::Archive2::DataReader::StringLoader * apStringLoader, unsigned int aTotalFiles);
    ~DataReader();
private:
    BSResource::Archive2::DataReader & operator=(const BSResource::Archive2::DataReader & amRhs);
public:
    BSResource::Archive2::DataReader & operator=(BSResource::Archive2::DataReader && amRhs);
    BSResource::ErrorCode Reset() const;
    unsigned int QTotalFiles() const;
    BSResource::ErrorCode GetData(void * apBuffer, unsigned __int64 aSize) const;
    bool QHasStringData() const;
    BSResource::ErrorCode NextString() const;
    const char * QCurrentString() const;
    unsigned int QCurrentStringLength() const;
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & QStream() const;
private:
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // 0x0
    BSResource::Archive2::DataReader::DataLoader * pDataLoader;  // 0x8
    BSResource::Archive2::DataReader::StringLoader * pStringLoader;  // 0x10
    unsigned int TotalFiles;  // 0x18
};

class RegisteredEvent {
public:
    ~RegisteredEvent();
private:
    RegisteredEvent(BSResource::Archive2::DataReader && amReader, const char * apNameText, unsigned int aContentsFormat, unsigned int aFileCount);
    RegisteredEvent(const BSResource::Archive2::RegisteredEvent &);
    BSResource::Archive2::RegisteredEvent & operator=(const BSResource::Archive2::RegisteredEvent &);
public:
    BSResource::Archive2::DataReader Reader;  // 0x0
    BSResource::ID NameID;  // 0x20
    const char * pNameText;  // 0x30
    unsigned int ContentsFormat;  // 0x38
    unsigned int FileCount;  // 0x3c
};

class ReaderStream : public BSResource::Stream {
public:
    struct StandardContext {
    private:
        StandardContext(const BSResource::Archive2::ReaderStream::StandardContext &);
    public:
        StandardContext(char * apBufferBase, unsigned int aInputBufferSize, unsigned int aInputBufferCount, unsigned int aOutputBufferSize, unsigned int aCompressedSize);
        ~StandardContext();
        BSResource::ErrorCode BeginMultiplexed(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspSource, unsigned __int64 aStartOffset, unsigned int & arPos);
        BSResource::ErrorCode UpdateInput(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspSource, unsigned __int64 aStartOffset, unsigned int & arPos, unsigned int aMultiplexedFlag);
    private:
        BSResource::Archive2::ReaderStream::StandardContext & operator=(const BSResource::Archive2::ReaderStream::StandardContext &);
    public:
        z_stream_s ZStream;  // 0x0
        void * pInputBufferA[2];  // 0x58
        char * pOutputBuffer;  // 0x68
        char * pCurrentOut;  // 0x70
        BSEventFlag * pEventFlag;  // 0x78
        unsigned int Tags[2];  // 0x80
        unsigned int TagVals[2];  // 0x88
        const unsigned int InputSize;  // 0x90
        const unsigned int OutputSize;  // 0x94
        unsigned int OutputAvail;  // 0x98
        unsigned int RemainIn;  // 0x9c
        unsigned int RemainFetch;  // 0xa0
        unsigned int WhichFetch;  // 0xa4
        unsigned int WhichWait;  // 0xa8
        unsigned int OffsetInDecompressed;  // 0xac
    };
private:
    ReaderStream();
protected:
    ReaderStream(const BSResource::Archive2::ReaderStream & arRhs);
public:
    ReaderStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspSource, unsigned __int64 aStartOffset, unsigned int aCompressedSize, unsigned int aUncompressedSize, const BSFixedString & arName, bool abPlatformStream, bool abEmbeddedName, unsigned char aDataFileIndex);
    virtual ~ReaderStream();
    unsigned __int64 QStartOffset() const;
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & QSource() const;
    unsigned int QSizeInArchive() const;
private:
    const BSResource::Archive2::ReaderStream & operator=(const BSResource::Archive2::ReaderStream &);
    virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspResult) const;
    virtual BSResource::ErrorCode DoOpen();
    virtual BSResource::ErrorCode DoRead(void * apBuffer, unsigned __int64 aBytes, unsigned __int64 & arRead) const;
    virtual BSResource::ErrorCode DoSeek(__int64 aOffset, BSResource::SeekMode aeWhence, unsigned __int64 & arPos) const;
    virtual BSResource::ErrorCode DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
    virtual BSResource::ErrorCode DoPrefetchAll(unsigned int aPriority) const;
    virtual void DoClose();
    virtual bool DoGetName(BSFixedString & arResult) const;
    virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arspResult) const;
    virtual unsigned __int64 DoGetKey() const;
    virtual bool DoGetIsFromArchive() const;
    BSResource::ErrorCode CreateStandardContext();
    BSResource::ErrorCode StandardRead(void * apBuffer, unsigned __int64 aBytes, unsigned __int64 & arRead) const;
    BSResource::ErrorCode StandardSeek(unsigned __int64 aBytes, unsigned __int64 & arPos) const;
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
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spSource;  // 0x10
    union {
        BSResource::Archive2::ReaderStream::StandardContext * pStandardCtx;  // 0x18
        BSResource::Archive2::ReaderStream::PlatformContext * pPlatformCtx;  // 0x18
    };
    const unsigned __int64 StartOffset;  // 0x20
    BSFixedString Name;  // 0x28
    unsigned int CurrentRelativeOffset;  // 0x30
    unsigned int CompressedSize;  // 0x34
    unsigned int UncompressedSize;  // 0x38
    unsigned int Flags;  // 0x3c
};

}  // namespace Archive2

}  // namespace BSResource
