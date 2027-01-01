#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSTArrayHeapAllocator;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class AsyncStream; class IEntryDB; class Location; class LocationTraverser; class Stream; struct ID; struct Info; struct NameFoundEvent; }
namespace BSResource { namespace Hash { template <class T> struct HPol; }}

namespace BSResource {

namespace {

template <class T>
struct TCreateStreamFunctor {
private:
    TCreateStreamFunctor(const TCreateStreamFunctor<T> &);
public:
    TCreateStreamFunctor(T &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    ~TCreateStreamFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    TCreateStreamFunctor<T> & operator=(const TCreateStreamFunctor<T> &);
    T &rspResult;
    BSResource::Location *&rpLocation;
    BSResource::LocationTraverser *pTraverser;
    const bool bWriteable;
};

struct DeleteFunctor {
private:
    DeleteFunctor(const DeleteFunctor &);
public:
    DeleteFunctor();
    ~DeleteFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    DeleteFunctor & operator=(const DeleteFunctor &);
};

struct GetInfoFunctor {
private:
    GetInfoFunctor(const GetInfoFunctor &);
public:
    GetInfoFunctor(BSResource::Info &, BSResource::LocationTraverser *);
    ~GetInfoFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    GetInfoFunctor & operator=(const GetInfoFunctor &);
    BSResource::Info &rResult;
    BSResource::LocationTraverser *pTraverser;
};

struct GetInfoLocationFunctor {
private:
    GetInfoLocationFunctor();
    GetInfoLocationFunctor(const GetInfoLocationFunctor &);
public:
    GetInfoLocationFunctor(BSResource::Info &, BSResource::Location *&);
    ~GetInfoLocationFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    GetInfoLocationFunctor & operator=(const GetInfoLocationFunctor &);
    BSResource::Info &rResult;
    BSResource::Location *&rpLocation;
};

class RegisterFoundStreamTraverser : public BSResource::LocationTraverser {
    RegisterFoundStreamTraverser(const RegisterFoundStreamTraverser &);
public:
    RegisterFoundStreamTraverser(const BSResource::ID &);
private:
    RegisterFoundStreamTraverser & operator=(const RegisterFoundStreamTraverser &);
    virtual void ProcessName(const char *, BSResource::Location &);
    const BSResource::ID &rID;
};

struct TraversePrefixFunctor {
private:
    TraversePrefixFunctor(const TraversePrefixFunctor &);
public:
    TraversePrefixFunctor(BSResource::LocationTraverser &);
    ~TraversePrefixFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    TraversePrefixFunctor & operator=(const TraversePrefixFunctor &);
    BSResource::LocationTraverser &rTraverser;
};

class GlobalLocations : public BSResource::Location, public BSTSingletonSDM<GlobalLocations, BSTSingletonSDMOpStaticBuffer> {
public:
    struct Entry {
    private:
        Entry(const GlobalLocations::Entry &);
    public:
        Entry();
        GlobalLocations::Entry *pNext;
        BSResource::Location *pLocation;
        unsigned int uiPriority;
    };
private:
    void ClearList(GlobalLocations::Entry *&);
    template <class T> BSResource::ErrorCode Traverse(const char *apPath, T &arFunctor);
    GlobalLocations(const GlobalLocations &);
public:
    GlobalLocations();
    virtual ~GlobalLocations();
private:
    virtual BSResource::ErrorCode DoMount();
    virtual BSResource::ErrorCode DoCreateStream(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char *, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::Location *&);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &);
    virtual void DoUnmount();
    virtual BSResource::ErrorCode DoDelete(const char *);
    void Insert(BSResource::Location *, unsigned int);
public:
    void FlushPendingMounts();
    void Register(BSResource::Location *, unsigned int);
    void Unregister(BSResource::Location *);
private:
    GlobalLocations & operator=(const GlobalLocations &);
    BSSpinLock Lock;
    GlobalLocations::Entry *pHead;
    GlobalLocations::Entry *pPendingMount;
    GlobalLocations::Entry *pFree;
};

struct LocationTree : public BSResource::Location {
private:
    LocationTree();
    LocationTree(const LocationTree &);
public:
    LocationTree(BSResource::Location *, BSResource::Location *);
    virtual ~LocationTree();
private:
    LocationTree & operator=(const LocationTree &);
    template <class T> BSResource::ErrorCode Traverse(const char *apPath, T &arFunctor);
    virtual BSResource::ErrorCode DoCreateStream(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char *, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoDelete(const char *);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::Location *&);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &);
    BSResource::Location *pLhs;
    BSResource::Location *pRhs;
};

class GlobalPaths : public BSResource::Location, public BSTSingletonSDM<GlobalPaths, BSTSingletonSDMOpStaticBuffer> {
public:
    GlobalPaths();
    virtual ~GlobalPaths();
private:
    void MakeName(BSFixedString &, const char *);
    template <class T> BSResource::ErrorCode Traverse(const char *apPath, T &arFunctor);
public:
    void AddPath(const char *);
    void RemovePath(const char *);
    void SetRootLocation(BSResource::Location *);
private:
    virtual BSResource::ErrorCode DoCreateStream(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char *, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::Location *&);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoDelete(const char *);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &);
    BSTArray<BSFixedString, BSTArrayHeapAllocator> NamesA;
    BSResource::Location *pRootLocation;
};

class DevNull : public BSResource::Location, public BSTSingletonSDM<DevNull, BSTSingletonSDMOpStaticBuffer> {
public:
    struct NullStream : public BSResource::Stream {
    private:
        NullStream();
    protected:
        NullStream(const DevNull::NullStream &);
    public:
        NullStream(bool);
        virtual ~NullStream();
    private:
        const DevNull::NullStream & operator=(const DevNull::NullStream &);
        virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &) const;
        virtual BSResource::ErrorCode DoOpen();
        virtual BSResource::ErrorCode DoRead(void *, unsigned __int64, unsigned __int64 &) const;
        virtual BSResource::ErrorCode DoSeek(__int64, BSResource::SeekMode, unsigned __int64 &) const;
        virtual BSResource::ErrorCode DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
        virtual void DoClose();
    };
private:
    DevNull(const DevNull &);
public:
    DevNull();
    virtual ~DevNull();
private:
    virtual BSResource::ErrorCode DoMount();
    virtual void DoUnmount();
    virtual BSResource::ErrorCode DoCreateStream(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &);
    const DevNull & operator=(const DevNull &);
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spNullReader;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spNullWriter;
};

class ExtensionToDB : public BSTSingletonSDM<ExtensionToDB, BSTSingletonSDMOpStaticBuffer> {
    ExtensionToDB(const ExtensionToDB &);
public:
    ExtensionToDB();
    ~ExtensionToDB();
    bool Register(unsigned int, BSResource::IEntryDB *);
    bool GetDB(unsigned int, BSResource::IEntryDB *&);
    bool Unregister(unsigned int, BSResource::IEntryDB *&);
private:
    ExtensionToDB & operator=(const ExtensionToDB &);
    BSReadWriteLock Lock;
    BSTStaticHashMap<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol> Map;
};

class EventSources : public BSTSingletonSDM<EventSources, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~EventSources();
    EventSources();
    BSTEventSource<BSResource::NameFoundEvent> NameFoundEventSource;
};

}  // namespace

}  // namespace BSResource
