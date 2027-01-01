#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstsmartpointer.h"

namespace BSExternalAudioIO { struct ExternalLoad; }

namespace BSResource {
class AsyncStream;
class Stream;
ErrorCode GetStream(const ID &arName, BSTSmartPointer<Stream> &arspStream);
ErrorCode GetAsyncStream(const ID &arName, BSTSmartPointer<AsyncStream> &arspStream);
}

class BSAudioDataSrcBase : public BSIntrusiveRefCounted {
public:
    enum SourceFlags {
        SAMPLE = 0x1000000,
        STREAM = 0x2000000,
        CONTAINS_INTERIOR_LOOP = 0x4000000,
    };

    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;

protected:
    void SetAsSample() { uiFlags = (uiFlags & ~STREAM) | SAMPLE; }
    void SetAsStream() { uiFlags = (uiFlags & ~SAMPLE) | STREAM; }
    void SetHasInteriorLoopData() { uiFlags |= CONTAINS_INTERIOR_LOOP; }

public:
    BSAudioDataSrcBase() : uiFlags(0) {}
    virtual ~BSAudioDataSrcBase() {}

    bool QIsSample() const { return (uiFlags & SAMPLE) != 0; }
    bool QIsStream() const { return (uiFlags & STREAM) != 0; }
    bool QIsReady() const { return (uiFlags & (SAMPLE | STREAM)) != 0; }
    bool QContainsInteriorLoopData() const { return (uiFlags & CONTAINS_INTERIOR_LOOP) != 0; }

protected:
    unsigned int uiFlags;
};

// The data of a sound. T is the class of the platform, which derives from this one.
template <class T>
class BSAudioDataSrc : public BSAudioDataSrcBase {
public:
    typedef BSTSmallArray<BSResource::ID, 3> AudioExtArray;

protected:
    static const AudioExtArray &QAudioExtensions() { return PlatformExtensionsA; }
    static AudioExtArray &QAudioExtensionsInstance() { return PlatformExtensionsA; }

    template <class Functor>
    static void ForEachExt(Functor &arFunctor) {
        PlatformExtensionsA.ForEach(arFunctor);
    }

public:
    // Opens the first file of a name that exists with one of the extensions.
    template <class Finder, class StreamPtr>
    class StreamFinder {
        StreamFinder(const StreamFinder<Finder, StreamPtr> &);

    public:
        StreamFinder(const BSResource::ID &arName, StreamPtr &arspStream) : ErrCode(BSResource::EC_NOT_EXIST), rName(arName),
                     rspStream(arspStream) {}

        BSContainer::ForEachResult operator()(const BSResource::ID &arExtID) {
            ErrCode = static_cast<Finder *>(this)->GetStream(BSResource::ID(rName.QDir(), rName.QFile(), arExtID.QExt()), rspStream);
            if (QFound()) {
                uiFoundExt = arExtID.QExt();
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        }

        bool QFound() const { return ErrCode == BSResource::EC_NONE && rspStream; }
        unsigned int QFoundExt() const { return uiFoundExt; }

    private:
        StreamFinder<Finder, StreamPtr> &operator=(const StreamFinder<Finder, StreamPtr> &);

        BSResource::ErrorCode ErrCode;
        const BSResource::ID &rName;
        StreamPtr &rspStream;
        unsigned int uiFoundExt;
    };

    class SyncStreamFinder : public StreamFinder<SyncStreamFinder, BSTSmartPointer<BSResource::Stream> > {
    public:
        SyncStreamFinder(const BSResource::ID &arName, BSTSmartPointer<BSResource::Stream> &arspStream)
            : StreamFinder<SyncStreamFinder, BSTSmartPointer<BSResource::Stream> >(arName, arspStream) {}

        BSResource::ErrorCode GetStream(const BSResource::ID &arName, BSTSmartPointer<BSResource::Stream> &arStream) {
            return BSResource::GetStream(arName, arStream);
        }
    };

    class AsyncStreamFinder : public StreamFinder<AsyncStreamFinder, BSTSmartPointer<BSResource::AsyncStream> > {
    public:
        AsyncStreamFinder(const BSResource::ID &arName, BSTSmartPointer<BSResource::AsyncStream> &arspStream)
            : StreamFinder<AsyncStreamFinder, BSTSmartPointer<BSResource::AsyncStream> >(arName, arspStream) {}

        BSResource::ErrorCode GetStream(const BSResource::ID &arName, BSTSmartPointer<BSResource::AsyncStream> &arStream) {
            return BSResource::GetAsyncStream(arName, arStream);
        }
    };

    BSAudioDataSrc() : pExtPayload(nullptr) {}
    virtual ~BSAudioDataSrc() {}

    bool QueuedSyncOpen(const BSResource::ID &arFile) { return static_cast<T *>(this)->DoQueuedSyncOpen(arFile); }
    bool StartAsyncOpen(const BSResource::ID &arFile) { return static_cast<T *>(this)->DoStartAsyncOpen(arFile); }
    bool TestAsyncOpenReady() { return static_cast<T *>(this)->DoTestAsyncOpenReady(); }
    bool FinishAsyncOpen() { return static_cast<T *>(this)->DoFinishAsyncOpen(); }

    // A static object of this class makes the platform try the extension.
    struct SupportedAudioExtension {
        SupportedAudioExtension(const char *apExt) : AudID(apExt) { QAudioExtensionsInstance().Add(AudID); }
        SupportedAudioExtension(const SupportedAudioExtension &aOther) : AudID(aOther.AudID) {}

        unsigned int QExt() const { return AudID.QExt(); }

    private:
        SupportedAudioExtension &operator=(const SupportedAudioExtension &);

    public:
        const BSResource::ID AudID;
    };

protected:
    static AudioExtArray PlatformExtensionsA;

    BSTSmartPointer<BSResource::AsyncStream> spAsyncStream;
    BSExternalAudioIO::ExternalLoad *pExtPayload;
};
