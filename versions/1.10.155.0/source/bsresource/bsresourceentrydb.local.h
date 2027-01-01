#pragma once
#include "bscore/bsthread.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"

namespace BSResource { class IEntryDB; class LocationTraverser; class Stream; struct ID; }

namespace {

struct TestTraits {
    typedef unsigned int DataType;
    typedef unsigned int StorageType;
    typedef unsigned int ArgsType;
    static void Create(BSTSmartPointer<BSResource::Stream> &, const char *, unsigned int, unsigned int &);
    static void Destroy(unsigned int &);
    static bool IsReleasable(const BSResource::ID &, unsigned int);
};

struct DevNull : public BSResource::Location {
    struct NullStream : public BSResource::Stream {
        NullStream();
        virtual ~NullStream();
    private:
        virtual void DoClone(BSTSmartPointer<BSResource::Stream> &) const;
        virtual BSResource::ErrorCode DoOpen();
        virtual BSResource::ErrorCode DoRead(void *, unsigned __int64, unsigned __int64 &) const;
        virtual BSResource::ErrorCode DoSeek(__int64, BSResource::SeekMode, unsigned __int64 &) const;
        virtual BSResource::ErrorCode DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
        virtual void DoClose();
    };
    virtual BSResource::ErrorCode DoMount();
    virtual void DoUnmount();
    virtual BSResource::ErrorCode DoCreateStream(const char *, BSTSmartPointer<BSResource::Stream> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &);
};

class TestThread : public BSThread {
public:
    TestThread(BSResource::IEntryDB &);
    virtual ~TestThread();
    void Kill();
    virtual unsigned int ThreadProc();
    BSResource::IEntryDB &rDB;
    volatile bool bExit;
    volatile bool bDone;
};

}  // namespace
