#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bsresource/bsresourceconstants.h"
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

namespace `anonymous-namespace' {

template <class T>
struct TCreateStreamFunctor {
private:
    TCreateStreamFunctor(const BSResource::`anonymous-namespace'::TCreateStreamFunctor<T> &);
public:
    TCreateStreamFunctor(T &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    ~TCreateStreamFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    BSResource::`anonymous-namespace'::TCreateStreamFunctor<T> & operator=(const BSResource::`anonymous-namespace'::TCreateStreamFunctor<T> &);
    T & rspResult;
    BSResource::Location *& rpLocation;
    BSResource::LocationTraverser * pTraverser;
    const bool bWriteable;
};

struct DeleteFunctor {
private:
    DeleteFunctor(const BSResource::`anonymous-namespace'::DeleteFunctor &);
public:
    DeleteFunctor();
    ~DeleteFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    BSResource::`anonymous-namespace'::DeleteFunctor & operator=(const BSResource::`anonymous-namespace'::DeleteFunctor &);
};

struct GetInfoFunctor {
private:
    GetInfoFunctor(const BSResource::`anonymous-namespace'::GetInfoFunctor &);
public:
    GetInfoFunctor(BSResource::Info &, BSResource::LocationTraverser *);
    ~GetInfoFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    BSResource::`anonymous-namespace'::GetInfoFunctor & operator=(const BSResource::`anonymous-namespace'::GetInfoFunctor &);
    BSResource::Info & rResult;  // 0x0
    BSResource::LocationTraverser * pTraverser;  // 0x8
};

struct GetInfoLocationFunctor {
private:
    GetInfoLocationFunctor();
    GetInfoLocationFunctor(const BSResource::`anonymous-namespace'::GetInfoLocationFunctor &);
public:
    GetInfoLocationFunctor(BSResource::Info &, BSResource::Location *&);
    ~GetInfoLocationFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    BSResource::`anonymous-namespace'::GetInfoLocationFunctor & operator=(const BSResource::`anonymous-namespace'::GetInfoLocationFunctor &);
    BSResource::Info & rResult;  // 0x0
    BSResource::Location *& rpLocation;  // 0x8
};

class RegisterFoundStreamTraverser : public BSResource::LocationTraverser {
    RegisterFoundStreamTraverser(const BSResource::`anonymous-namespace'::RegisterFoundStreamTraverser &);
public:
    RegisterFoundStreamTraverser(const BSResource::ID &);
private:
    BSResource::`anonymous-namespace'::RegisterFoundStreamTraverser & operator=(const BSResource::`anonymous-namespace'::RegisterFoundStreamTraverser &);
    virtual void ProcessName(const char *, BSResource::Location &);
    const BSResource::ID & rID;  // 0x8
};

struct TraversePrefixFunctor {
private:
    TraversePrefixFunctor(const BSResource::`anonymous-namespace'::TraversePrefixFunctor &);
public:
    TraversePrefixFunctor(BSResource::LocationTraverser &);
    ~TraversePrefixFunctor();
    BSResource::ErrorCode operator()(BSResource::Location *, const char *);
private:
    BSResource::`anonymous-namespace'::TraversePrefixFunctor & operator=(const BSResource::`anonymous-namespace'::TraversePrefixFunctor &);
    BSResource::LocationTraverser & rTraverser;  // 0x0
};

class GlobalLocations : public BSResource::Location, public BSTSingletonSDM<GlobalLocations, BSTSingletonSDMOpStaticBuffer> {
public:
    struct Entry {
    private:
        Entry(const BSResource::`anonymous-namespace'::GlobalLocations::Entry &);
    public:
        Entry();
        BSResource::`anonymous-namespace'::GlobalLocations::Entry * pNext;  // 0x0
        BSResource::Location * pLocation;  // 0x8
        unsigned int uiPriority;  // 0x10
    };
private:
    void ClearList(BSResource::`anonymous-namespace'::GlobalLocations::Entry *&);
    GlobalLocations(const BSResource::`anonymous-namespace'::GlobalLocations &);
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
    BSResource::`anonymous-namespace'::GlobalLocations & operator=(const BSResource::`anonymous-namespace'::GlobalLocations &);
    BSSpinLock Lock;  // 0x14
    BSResource::`anonymous-namespace'::GlobalLocations::Entry * pHead;  // 0x20
    BSResource::`anonymous-namespace'::GlobalLocations::Entry * pPendingMount;  // 0x28
    BSResource::`anonymous-namespace'::GlobalLocations::Entry * pFree;  // 0x30
};

struct LocationTree : public BSResource::Location {
private:
    LocationTree();
    LocationTree(const BSResource::`anonymous-namespace'::LocationTree &);
public:
    LocationTree(BSResource::Location *, BSResource::Location *);
    virtual ~LocationTree();
private:
    BSResource::`anonymous-namespace'::LocationTree & operator=(const BSResource::`anonymous-namespace'::LocationTree &);
    virtual BSResource::ErrorCode DoCreateStream(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoCreateAsyncStream(const char *, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoDelete(const char *);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::Location *&);
    virtual BSResource::ErrorCode DoGetInfo(const char *, BSResource::Info &, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &);
    BSResource::Location * pLhs;  // 0x10
    BSResource::Location * pRhs;  // 0x18
};

class GlobalPaths : public BSResource::Location, public BSTSingletonSDM<GlobalPaths, BSTSingletonSDMOpStaticBuffer> {
public:
    GlobalPaths();
    virtual ~GlobalPaths();
private:
    void MakeName(BSFixedString &, const char *);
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
    BSTArray<BSFixedString, BSTArrayHeapAllocator> NamesA;  // 0x18
    BSResource::Location * pRootLocation;  // 0x30
};

class DevNull : public BSResource::Location, public BSTSingletonSDM<DevNull, BSTSingletonSDMOpStaticBuffer> {
public:
    struct NullStream : public BSResource::Stream {
    private:
        NullStream();
    protected:
        NullStream(const BSResource::`anonymous-namespace'::DevNull::NullStream &);
    public:
        NullStream(bool);
        virtual ~NullStream();
    private:
        const BSResource::`anonymous-namespace'::DevNull::NullStream & operator=(const BSResource::`anonymous-namespace'::DevNull::NullStream &);
        virtual void DoClone(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &) const;
        virtual BSResource::ErrorCode DoOpen();
        virtual BSResource::ErrorCode DoRead(void *, unsigned __int64, unsigned __int64 &) const;
        virtual BSResource::ErrorCode DoSeek(__int64, BSResource::SeekMode, unsigned __int64 &) const;
        virtual BSResource::ErrorCode DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
        virtual void DoClose();
    };
private:
    DevNull(const BSResource::`anonymous-namespace'::DevNull &);
public:
    DevNull();
    virtual ~DevNull();
private:
    virtual BSResource::ErrorCode DoMount();
    virtual void DoUnmount();
    virtual BSResource::ErrorCode DoCreateStream(const char *, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, BSResource::Location *&, bool, BSResource::LocationTraverser *);
    virtual BSResource::ErrorCode DoTraversePrefix(const char *, BSResource::LocationTraverser &);
    const BSResource::`anonymous-namespace'::DevNull & operator=(const BSResource::`anonymous-namespace'::DevNull &);
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spNullReader;  // 0x18
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spNullWriter;  // 0x20
};

class ExtensionToDB : public BSTSingletonSDM<ExtensionToDB, BSTSingletonSDMOpStaticBuffer> {
    ExtensionToDB(const BSResource::`anonymous-namespace'::ExtensionToDB &);
public:
    ExtensionToDB();
    ~ExtensionToDB();
    bool Register(unsigned int, BSResource::IEntryDB *);
    bool GetDB(unsigned int, BSResource::IEntryDB *&);
    bool Unregister(unsigned int, BSResource::IEntryDB *&);
private:
    BSResource::`anonymous-namespace'::ExtensionToDB & operator=(const BSResource::`anonymous-namespace'::ExtensionToDB &);
    BSReadWriteLock Lock;  // 0x4
    BSTStaticHashMap<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol> Map;  // 0x10
};

class EventSources : public BSTSingletonSDM<EventSources, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~EventSources();
    EventSources();
    BSTEventSource<BSResource::NameFoundEvent> NameFoundEventSource;  // 0x10
};

}  // namespace `anonymous-namespace'

}  // namespace BSResource
