#pragma once
#include "bscore/bscoretypes.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstsmartpointer.h"

class BSXAudio2DataSrc;
template <class T, int U> class BSTSmallArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSExternalAudioIO { struct ExternalLoad; }
namespace BSResource { class AsyncStream; class Stream; }

class BSAudioDataSrcBase : public BSIntrusiveRefCounted {
public:
    enum SourceFlags {
        SAMPLE = 0x1000000,
        STREAM = 0x2000000,
        CONTAINS_INTERIOR_LOOP = 0x4000000,
    };
    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;
protected:
    void SetAsSample();
    void SetAsStream();
    void SetHasInteriorLoopData();
public:
    BSAudioDataSrcBase();
    bool QIsSample() const;
    bool QIsStream() const;
    bool QIsReady() const;
    bool QContainsInteriorLoopData() const;
protected:
    unsigned int uiFlags;  // 0xc
};

template <class T>
class BSAudioDataSrc : public BSAudioDataSrcBase {
public:
    template <class U, class V>
    class StreamFinder {
        StreamFinder(const BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<U, V> &);
    public:
        StreamFinder(const BSResource::ID & arName, V & arspStream);
        BSContainer::ForEachResult operator()(const BSResource::ID & arExtID);
        bool QFound() const;
        unsigned int QFoundExt() const;
    private:
        BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<U, V> & operator=(const BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<U, V> &);
        BSResource::ErrorCode ErrCode;
        const BSResource::ID & rName;
        V & rspStream;
        unsigned int uiFoundExt;
    };
    class SyncStreamFinder : public BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> > {
        // TODO SyncStreamFinder: DEPENDENT SyncStreamFinder(const BSResource::ID &, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &)
    public:
        BSResource::ErrorCode GetStream(const BSResource::ID & arName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arStream);
    };
    class AsyncStreamFinder : public BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> > {
        // TODO AsyncStreamFinder: DEPENDENT AsyncStreamFinder(const BSResource::ID &, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &)
    public:
        BSResource::ErrorCode GetStream(const BSResource::ID & arName, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> & arStream);
    };
    struct SupportedAudioExtension {
        // TODO SupportedAudioExtension: DEPENDENT SupportedAudioExtension(const BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension &)
        // TODO SupportedAudioExtension: DEPENDENT SupportedAudioExtension(const DEPENDENT *)
        // TODO QExt: DEPENDENT QExt()
    private:
        BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension & operator=(const BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension &);
    public:
        const BSResource::ID AudID;
    };
    // TODO typedef BSTSmallArray<BSResource::ID, DEPENDENT> AudioExtArray
    // TODO QAudioExtensions: const BSTSmallArray<BSResource::ID, DEPENDENT> & QAudioExtensions()
    // TODO QAudioExtensionsInstance: BSTSmallArray<BSResource::ID, DEPENDENT> & QAudioExtensionsInstance()
    // TODO BSAudioDataSrc: DEPENDENT BSAudioDataSrc()
    // TODO ~BSAudioDataSrc: DEPENDENT ~BSAudioDataSrc()
    // TODO QueuedSyncOpen: DEPENDENT QueuedSyncOpen(const BSResource::ID &)
    // TODO StartAsyncOpen: DEPENDENT StartAsyncOpen(const BSResource::ID &)
    // TODO TestAsyncOpenReady: DEPENDENT TestAsyncOpenReady()
    // TODO FinishAsyncOpen: DEPENDENT FinishAsyncOpen()
protected:
    static BSTSmallArray<BSResource::ID, DEPENDENT> PlatformExtensionsA;
    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncStream;
    BSExternalAudioIO::ExternalLoad * pExtPayload;
};
