#pragma once
#include <windows.h>
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"
#include "bssystem/bstsmartpointer.h"

class BSEventFlag;
class BSFixedString;
class BSSystemFile;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class Location; struct Info; template <class T> struct StreamBuffer; }
namespace BSSystemFileStreamer { struct ID; }

namespace BSResource {

namespace `anonymous-namespace' {

struct TranslatedPath {
    static void TranslatePath(const char *, char *, const char *&, const char *&);
private:
    TranslatedPath(const BSResource::`anonymous-namespace'::TranslatedPath &);
public:
    TranslatedPath(const BSFixedString &, const char *);
    TranslatedPath(const char *);
    ~TranslatedPath();
private:
    BSResource::`anonymous-namespace'::TranslatedPath & operator=(const BSResource::`anonymous-namespace'::TranslatedPath &);
public:
    char Buffer[260];  // 0x0
    const char * pFileName;  // 0x108
    const char * pEnd;  // 0x110
};

struct LooseFileSBTraits {
    typedef BSSystemFile StreamType;
    LooseFileSBTraits();
    ~LooseFileSBTraits();
    static BSResource::ErrorCode Read(BSSystemFile &, void *, unsigned __int64, unsigned __int64 &);
    BSResource::ErrorCode ReadAt(BSSystemFile &, void *, unsigned __int64, unsigned __int64, unsigned __int64 &);
    static BSResource::ErrorCode Write(BSSystemFile &, const void *, unsigned __int64, unsigned __int64 &);
    static BSResource::ErrorCode MovePosition(BSSystemFile &, __int64, unsigned __int64 &);
    BSSystemFileStreamer::ID PathID;  // 0x0
};

struct LooseFileStreamBase {
private:
    LooseFileStreamBase();
public:
    LooseFileStreamBase(const BSResource::`anonymous-namespace'::LooseFileStreamBase &);
    LooseFileStreamBase(const BSFixedString &, const BSFixedString &, const BSFixedString &);
    ~LooseFileStreamBase();
    BSSystemFile::ErrorCode OpenFile(bool, bool);
    BSResource::ErrorCode GetFileInfo(BSResource::Info &);
    void CloseFile();
private:
    const BSResource::`anonymous-namespace'::LooseFileStreamBase & operator=(const BSResource::`anonymous-namespace'::LooseFileStreamBase &);
public:
    BSFixedString Prefix;  // 0x0
    BSFixedString DirName;  // 0x8
    BSFixedString FileName;  // 0x10
    BSSystemFile File;  // 0x18
    BSSystemFileStreamer::ID PathID;  // 0x28
};

struct LooseFileAsyncBase {
    class FunctorType : public BSSystemFileAsyncFunctor {
        FunctorType(const BSResource::`anonymous-namespace'::LooseFileAsyncBase::FunctorType &);
    public:
        FunctorType();
        virtual ~FunctorType();
        bool Wait(unsigned __int64 &, bool);
    private:
        virtual void operator()(BSSystemFile::ErrorCode, unsigned __int64);
        BSResource::`anonymous-namespace'::LooseFileAsyncBase::FunctorType & operator=(const BSResource::`anonymous-namespace'::LooseFileAsyncBase::FunctorType &);
        unsigned __int64 uiTransferred;  // 0x30
    };
    LooseFileAsyncBase(const BSSystemFileStreamer::ID &);
    LooseFileAsyncBase(const BSResource::`anonymous-namespace'::LooseFileAsyncBase &);
    LooseFileAsyncBase();
    BSResource::ErrorCode StartRead(void *, unsigned __int64, unsigned __int64, const BSSystemFile &) const;
    BSResource::ErrorCode StartPacketAlignedBufferedRead(BSResource::AsyncStream::PacketAlignedBuffer *, unsigned __int64, unsigned __int64, const BSSystemFile &, unsigned int) const;
    BSResource::ErrorCode PrefetchAt(unsigned __int64, unsigned __int64, unsigned int, const BSSystemFile &) const;
    BSResource::ErrorCode StartWrite(const void *, unsigned __int64, unsigned __int64, const BSSystemFile &) const;
    BSResource::ErrorCode Truncate(unsigned __int64, const BSSystemFile &) const;
    BSResource::ErrorCode WaitOperation(unsigned __int64 &, bool);
    BSResource::`anonymous-namespace'::LooseFileAsyncBase::FunctorType Functor;  // 0x0
    BSSystemFileStreamer::AsyncParams Params;  // 0x38
    BSSystemFileStreamer::ID PathID;  // 0x58
    BSResource::AsyncStream::PacketAlignedBuffer * pCurrentBuffer;  // 0x60
    bool bUseStreamer;  // 0x68
};

class LooseFileAsyncChild : protected BSResource::`anonymous-namespace'::LooseFileAsyncBase, public BSResource::AsyncStream {
protected:
    LooseFileAsyncChild(const BSResource::`anonymous-namespace'::LooseFileAsyncChild &);
public:
    LooseFileAsyncChild(BSResource::`anonymous-namespace'::LooseFileAsyncStream *);
    virtual ~LooseFileAsyncChild();
private:
    virtual BSResource::ErrorCode DoOpen();
    virtual void DoClose();
    virtual void DoClone(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual BSResource::ErrorCode DoStartRead(void *, unsigned __int64, unsigned __int64) const;
    virtual BSResource::ErrorCode DoStartPacketAlignedBufferedRead(BSResource::AsyncStream::PacketAlignedBuffer *, unsigned __int64, unsigned __int64) const;
    virtual BSResource::ErrorCode DoStartWrite(const void *, unsigned __int64, unsigned __int64) const;
    virtual BSResource::ErrorCode DoTruncate(unsigned __int64) const;
    virtual BSResource::ErrorCode DoWait(unsigned __int64 &, bool);
    virtual BSResource::ErrorCode DoGetInfo(BSResource::Info &);
    const BSResource::`anonymous-namespace'::LooseFileAsyncChild & operator=(const BSResource::`anonymous-namespace'::LooseFileAsyncChild &);
    BSTSmartPointer<LooseFileAsyncStream, BSTSmartPointerIntrusiveRefCount> spSource;  // 0x88
};

class LooseFileAsyncStream : protected BSResource::`anonymous-namespace'::LooseFileStreamBase, protected BSResource::`anonymous-namespace'::LooseFileAsyncBase, public BSResource::AsyncStream {
protected:
    LooseFileAsyncStream(const BSResource::`anonymous-namespace'::LooseFileAsyncStream &);
public:
    LooseFileAsyncStream(const BSFixedString &, const BSFixedString &, const BSFixedString &, unsigned int, bool, BSResource::Location *);
    virtual ~LooseFileAsyncStream();
    const BSSystemFile & QFile() const;
    const BSSystemFileStreamer::ID & QPathID() const;
private:
    virtual BSResource::ErrorCode DoOpen();
    virtual void DoClone(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual BSResource::ErrorCode DoStartRead(void *, unsigned __int64, unsigned __int64) const;
    virtual BSResource::ErrorCode DoStartPacketAlignedBufferedRead(BSResource::AsyncStream::PacketAlignedBuffer *, unsigned __int64, unsigned __int64) const;
    virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
    virtual BSResource::ErrorCode DoStartWrite(const void *, unsigned __int64, unsigned __int64) const;
    virtual BSResource::ErrorCode DoTruncate(unsigned __int64) const;
    virtual BSResource::ErrorCode DoWait(unsigned __int64 &, bool);
    virtual BSResource::ErrorCode DoGetInfo(BSResource::Info &);
    virtual void DoClose();
    unsigned int uiOpenCount;  // 0xb8
};

class LooseFileStream : protected BSResource::`anonymous-namespace'::LooseFileStreamBase, public BSResource::Stream {
public:
    typedef BSResource::StreamBuffer<LooseFileSBTraits> BufferType;
private:
    bool QUsingFileStreamer() const;
    LooseFileStream();
protected:
    LooseFileStream(const BSResource::`anonymous-namespace'::LooseFileStream &);
public:
    LooseFileStream(const BSFixedString &, const BSFixedString &, const BSFixedString &, unsigned int, bool, BSResource::Location *);
    virtual ~LooseFileStream();
    void UpdateTotalSize();
    void UpdateTotalSize(unsigned __int64);
    BSResource::Location * QLocation() const;
private:
    const BSResource::`anonymous-namespace'::LooseFileStream & operator=(const BSResource::`anonymous-namespace'::LooseFileStream &);
    static void CreateBuffer(BSResource::`anonymous-namespace'::LooseFileStream &);
    static void DestroyBuffer(BSResource::`anonymous-namespace'::LooseFileStream &);
    virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual BSResource::ErrorCode DoCreateAsync(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &) const;
    virtual BSResource::ErrorCode DoOpen();
    virtual BSResource::ErrorCode DoRead(void *, unsigned __int64, unsigned __int64 &) const;
    virtual BSResource::ErrorCode DoReadAt(void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    virtual BSResource::ErrorCode DoSeek(__int64, BSResource::SeekMode, unsigned __int64 &) const;
    virtual BSResource::ErrorCode DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
    virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
    virtual BSResource::ErrorCode DoStartTaggedPrioritizedRead(void *, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int *, unsigned int &, BSEventFlag *) const;
    virtual BSResource::ErrorCode DoWaitTags(volatile unsigned int *, unsigned int, BSEventFlag *) const;
    virtual BSResource::ErrorCode DoSetEndOfStream();
    virtual void DoClose();
    virtual bool DoGetName(BSFixedString &) const;
    virtual BSResource::ErrorCode DoGetInfo(BSResource::Info &);
    virtual unsigned __int64 DoGetKey() const;
    virtual bool DoQTaggedPrioritizedReadSupported() const;
    _FILETIME ModifyTime;  // 0x40
    BSResource::Location * pLocation;  // 0x48
    unsigned __int64 uiFilePos;  // 0x50
    BSResource::StreamBuffer<LooseFileSBTraits> * pBuffer;  // 0x58
};

}  // namespace `anonymous-namespace'

}  // namespace BSResource
