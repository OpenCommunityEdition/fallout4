#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
struct TESDataHandlerPostBuildFileListEvent;
template <class T, class U> struct BSTScatterTableDefaultKVStorage;
template <class T, class U> struct BSTTuple;
template <class T> class BSTEventSource;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTScatterTableHeapAllocator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AppResourceCaching { namespace Internal { template <class T> struct HPol; }}
namespace BSResource { class Location; class LooseFileLocation; struct ArchiveRegisteredEvent; struct NameFoundEvent; }

namespace AppResourceCaching {

namespace Internal {

template <class T>
struct HPol {
private:
    HPol(const AppResourceCaching::Internal::HPol<T> &);
public:
    HPol();
    ~HPol();
    static unsigned int Hash(const T & aKey);
private:
    const AppResourceCaching::Internal::HPol<T> & operator=(const AppResourceCaching::Internal::HPol<T> &);
};

}  // namespace Internal

namespace `anonymous-namespace' {

namespace NameSet {

template <class T, class U>
class MPol : public BSTScatterTable<T, unsigned int, BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol, BSTScatterTableHeapAllocator, 8> {
};

}  // namespace NameSet

class CacheESMOp : public BSResource::CacheDrive::Op {
public:
    CacheESMOp(const BSFixedString &, BSResource::Location &);
    virtual ~CacheESMOp();
private:
    void NotifyCached() const;
    virtual void OnValid(BSResource::CacheDrive &);
    virtual void OnComplete(BSResource::CacheDrive &);
};

class Manager : public BSTEventSink<BSResource::NameFoundEvent>, public BSTEventSink<BSResource::ArchiveRegisteredEvent>, public BSTEventSink<TESDataHandlerPostBuildFileListEvent>, public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer> {
    const char * UpcasePath(char *, const char *);
    void AddOp(const char *, BSResource::Location &, unsigned int);
    void AddESMOp(const char *, BSResource::Location &, unsigned int);
    void RegisterForEvents();
    void UnregisterForEvents();
    Manager(const AppResourceCaching::`anonymous-namespace'::Manager &);
public:
    Manager();
    virtual ~Manager();
    void Enable(bool);
    void RegisterName(const char *);
    void FlushTask(unsigned int);
    virtual BSEventNotifyControl ProcessEvent(const TESDataHandlerPostBuildFileListEvent &, BSTEventSource<TESDataHandlerPostBuildFileListEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::ArchiveRegisteredEvent &, BSTEventSource<BSResource::ArchiveRegisteredEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent &, BSTEventSource<BSResource::NameFoundEvent> *);
    void AddPendingESM(const BSFixedString &, BSResource::LooseFileLocation *);
private:
    const AppResourceCaching::`anonymous-namespace'::Manager & operator=(const AppResourceCaching::`anonymous-namespace'::Manager &);
    BSTHashMap<unsigned int, unsigned int, NameSet::MPol> WildCardSet;  // 0x20
    BSTHashMap<BSResource::ID, unsigned int, NameSet::MPol> ArchiveSet;  // 0x50
    BSTSet<BSResource::ID, BSTScatterTableDefaultHashPolicy> RegisteredArchives;  // 0x80
    BSTSmallArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, 4> PendingESM;  // 0xb0
    BSResource::ID ESMId;  // 0x100
    BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;  // 0x110
    BSNonReentrantSpinLock PendingESMLock;  // 0x118
    unsigned int uiLastDir;  // 0x11c
    unsigned int uiLastDirPriority;  // 0x120
    unsigned int uiCurrentPriority;  // 0x124
    unsigned int uiESMPriority;  // 0x128
    bool bIsElement;  // 0x12c
    bool bEnabled;  // 0x12d
    bool bESMFound;  // 0x12e
};

}  // namespace `anonymous-namespace'

}  // namespace AppResourceCaching
