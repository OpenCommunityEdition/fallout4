#include "f4_common.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BSFixedString.h"
#include <windows.h>
#include <utility>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x141b7cf10
// BSResource::InitSDM   bsresource.cpp:1095
namespace f4m_141b7cf20 {
extern __declspec(thread) uint32_t etMemContextS;

namespace BSResource {
    namespace Private { void RegisterDefaultLocations(bool abClearCacheDrives); }
    namespace ReadBuffer { void InitSDM(); }
    namespace Archive2 { void InitSDM(); }
    namespace SDirectory2 { void InitSDM(); }
    void InitSDM(bool abClearCacheDrives);
}

extern "C" const void* const DAT_142e13858[];
void BSTSingletonSDMBase_InitSDM();
void* BSResource_GlobalPaths_ctor(void* apBuffer);
void* BSResource_EventSources_ctor(void* apBuffer);
void* BSResource_DevNull_ctor(void* apBuffer);

namespace BSResource {
namespace {
    struct DevNull {
        DevNull();
    };
}
}

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

struct GlobalLocations;
extern GlobalLocations* DAT_145c07eb8;

struct GlobalLocationsSDM {
    GlobalLocationsSDM();
    const void* const* pVtable;
    bool bInitialized;
};

inline void Keep(BSSpinLock) {}
union LocationRange { __m128i v; uint64_t q[2]; };
struct GlobalLocations : GlobalLocationsSDM {
    GlobalLocations() { pVtable = DAT_142e13858; lock.owningThread = 0; lock.lockCount = 0; Keep(lock); pair.v = _mm_setzero_si128(); uiLast = 0; }
    uint32_t uiUnk10;
    BSSpinLock lock;
    LocationRange pair;
    uint64_t uiLast;
};

inline GlobalLocationsSDM::GlobalLocationsSDM() : bInitialized(false) { DAT_145c07eb8 = static_cast<GlobalLocations*>(this); }

extern GlobalLocations DAT_145c07ee0;
struct GlobalPaths { uint8_t pad00[0x30]; GlobalLocations* pLocations; };
extern GlobalPaths* DAT_145c07ec0;
extern BSResource::DevNull* DAT_145c07ec8;
extern void* DAT_145c07ed8;
extern uint8_t DAT_145c07f20[0x40];
extern BSResource::DevNull DAT_145c07f60;
extern uint8_t DAT_145c08bd0[0x10];

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// src: PC_PDB_2019 0x141b7cf20
void BSResource::InitSDM(bool abClearCacheDrives)
{
    MemoryContextScope context(9);
    if (!DAT_145c07eb8) {
        GlobalLocations* p = new (&DAT_145c07ee0) GlobalLocations;
        p->bInitialized = true;
        DAT_145c07eb8 = p;
    }
    BSTSingletonSDMBase_InitSDM();
    Private::RegisterDefaultLocations(abClearCacheDrives);
    ReadBuffer::InitSDM();
    if (!DAT_145c07ec0)
        DAT_145c07ec0 = (GlobalPaths*)BSResource_GlobalPaths_ctor(DAT_145c07f20);
    DAT_145c07ec0->pLocations = DAT_145c07eb8;
    if (!DAT_145c07ec8)
        DAT_145c07ec8 = (BSResource::DevNull*)BSResource_DevNull_ctor(&DAT_145c07f60);
    if (!DAT_145c07ed8)
        DAT_145c07ed8 = BSResource_EventSources_ctor(DAT_145c08bd0);
    Archive2::InitSDM();
    SDirectory2::InitSDM();
}
}   // namespace f4m_141b7cf20

// @f4 0x141b7d340
// BSResource::RegisterDBForExtension   bsresource.cpp:1225
namespace f4m_141b7d350 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

namespace BSResource {
class IEntryDB;
namespace Hash {
template <class T> struct HPol;
}
}

struct BSTScatterTableDefaultKVStorage;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Capacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};
};

template <class Traits> class BSTScatterTableBase {
protected:
    template <class PreviousValue>
    bool SetAtImpl(const typename Traits::KeyType& key, const typename Traits::ValueType& value,
                   PreviousValue& previousValue);
};

template <class Key, class Value, unsigned int Capacity, template <class> class Hash>
struct BSTStaticHashMapBase {
    template <class Entry> struct Allocator;
};

template <class Traits, class Key, class Value> class ExtensionMap : private BSTScatterTableBase<Traits> {
public:
    void SetAt(const Key& key, const Value& value)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        this->SetAtImpl(key, value, previousValue);
    }
};

namespace BSResource {
typedef BSTScatterTableDefaultKVStorage ExtensionStorage;
typedef BSTScatterTableEntry<unsigned int, IEntryDB*, ExtensionStorage> ExtensionEntry;
typedef BSTStaticHashMapBase<unsigned int, IEntryDB*, 128, Hash::HPol> ExtensionMapBase;
typedef BSTScatterTableTraits<unsigned int, IEntryDB*, ExtensionStorage, Hash::HPol<unsigned int>,
                              ExtensionMapBase::Allocator<ExtensionEntry>, 128> ExtensionTraits;

struct ResourceRegistry {
    unsigned int state;
    BSReadWriteLock extensionLock;
    unsigned char precedingState[12];
    ExtensionMap<ExtensionTraits, unsigned int, IEntryDB*> extensions;

    void RegisterDBForExtension(unsigned int extension, IEntryDB* database);
};

template <class LockType> struct BSAutoLockWriteLockPolicy {
    static void Lock(LockType& lock) { lock.LockForWrite(); }
    static void Unlock(LockType& lock) { lock.UnlockWrite(); }
};

inline void ResourceRegistry::RegisterDBForExtension(unsigned int extension, IEntryDB* database)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(extensionLock);
    extensions.SetAt(extension, database);
}

void RegisterDBForExtension(unsigned int extension, IEntryDB* database);
}

extern "C" BSResource::ResourceRegistry* DAT_145c07ed0;

// src: PC_PDB_2019 0x141b7d350
void BSResource::RegisterDBForExtension(unsigned int extension, IEntryDB* database)
{
    DAT_145c07ed0->RegisterDBForExtension(extension, database);
}
}   // namespace f4m_141b7d350

// @f4 0x141b7d3e0
// BSResource::GetStream   bsresource.cpp:1299
namespace f4m_141b7d3f0 {
struct Service;
void SDirectory2_HandlePolicy_ReleaseReader(Service* service);

// Holds the service for as long as it lives and gives it back afterwards.
struct ServiceHandle {
    ~ServiceHandle() { SDirectory2_HandlePolicy_ReleaseReader(service); }

    Service* service;
};

ServiceHandle BSResource_SDirectory2_GetReader();

struct Request;
struct Reply;
bool BSResource_SDirectory2_Retrieve(Service* service, Request* request, Reply* reply);

// Runs the request through the service; returns 1 when the service did not handle it, 0 when it did.
uint32_t BSResource_GetStream(Request* request, Reply* reply)
{
    return !BSResource_SDirectory2_Retrieve(BSResource_SDirectory2_GetReader().service, request, reply);
}
}   // namespace f4m_141b7d3f0

// @f4 0x141b7d4a0
// BSResource::GetInfoAndLocation   bsresource.cpp:1348
namespace f4m_141b7d4b0 {
// src: RTTI (BSResource::Location; BSResource::(anonymous)::LocationTree, whose anonymous-namespace vtable can only be
// referenced as data here). Runs one request through a stack LocationTree rooted at the given location and the
// global root (DAT_145c07ec0), using its slot-6 handler, then lets the Location part unmount if it was mounted.

struct LocationData141b7d4b0;
extern LocationData141b7d4b0* DAT_145c07ec0;   // global root location

typedef uint32_t (*LocationTreeHandler)(void* tree, void* a, void* b, void* c);
typedef void (*LocationUnmount)(void* location);

extern const void* const DAT_142e138c8[];   // ??_7LocationTree@?A0xf274e698@BSResource@@6B@
extern const void* const DAT_142c5bb68[];   // ??_7Location@BSResource@@6B@

struct LocationTree141b7d4b0
{
    LocationTree141b7d4b0(LocationData141b7d4b0* parent)
        : vtable(DAT_142e138c8), mounted(false), parent(parent), root(DAT_145c07ec0) {}
    ~LocationTree141b7d4b0() throw()
    {
        vtable = DAT_142c5bb68;
        if (mounted)
            Unmount();
    }

    void Unmount() throw() { ((LocationUnmount)DAT_142c5bb68[2])(this); }
    uint32_t Handle(void* a, void* b, void* c) throw() { return ((LocationTreeHandler)DAT_142e138c8[6])(this, a, b, c); }

    const void* const* vtable;       // 00
    bool mounted;                    // 08
    LocationData141b7d4b0* parent;   // 10
    LocationData141b7d4b0* root;     // 18
};

uint32_t BSResource_GetInfoAndLocation(void* a, void* b, void* c, LocationData141b7d4b0* parent)
{
    LocationTree141b7d4b0 tree(parent);
    return tree.Handle(a, b, c);
}
}   // namespace f4m_141b7d4b0

// @f4 0x141b7d510
// BSResource::RescanFor   bsresource.cpp:1359
namespace f4m_141b7d520 {

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
    T& operator*() const { return *pPtr; }
    ~BSTSmartPointer() { Policy<T>::ReleaseReader(pPtr); }
};

namespace BSResource {
    // Field names of the resource ID and the file metadata are inferred.
    enum ErrorCode { kNone = 0 };
    struct ID {
        explicit ID(const char*);
        uint32_t uiFile, uiExtension, uiDirectory;
    };
    struct Timestamp {
        uint32_t low;
        uint32_t high;
    };
    struct Info {
        Timestamp creationTime;
        Timestamp modificationTime;
        uint64_t fileSize;
        Info() : creationTime(), modificationTime() {}
    };
    namespace SDirectory2 {
        class Cursor;
        struct HandlePolicy {
            static void ReleaseReader(Cursor*);
        };
        template<class T> struct ReaderHandlePolicy : HandlePolicy {};
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor&, const ID&);
    }

    class Location;
    class Stream;
    class AsyncStream;
    class LocationTraverser {
    public:
        virtual ~LocationTraverser() {}
        virtual void ProcessName(const char*, Location&) = 0;
    };
    class Location {
    public:
        bool bMounted;
        Location() : bMounted(false) {}
        virtual ~Location() { Unmount(); }
        void Unmount() { if (bMounted) DoUnmount(); }
        ErrorCode GetInfo(const char* path, Info& info, LocationTraverser* scan) {
            return DoGetInfo(path, info, scan);
        }
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&);
        virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
    };
    namespace {
        class LocationTree : public Location {
        public:
            Location* start;
            Location* root; // inferred from the resource singleton
            explicit LocationTree(Location* aRoot) : root(aRoot) {}
            virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        };
        class RegisterFoundStreamTraverser : public LocationTraverser {
        public:
            const ID& key;
            RegisterFoundStreamTraverser(const ID& aKey) : key(aKey) {}
            virtual void ProcessName(const char*, Location&);
        };
    }
}
extern BSResource::Location* DAT_145c07ec0;
namespace BSResource {
    // src: PC_PDB_2019 0x141b7d520
    ErrorCode RescanFor(const char* apNameText, Location* apOptionalStart, bool abForceLooseScan)
    {
        ID id(apNameText);
        if (abForceLooseScan || !SDirectory2::Exists(*SDirectory2::GetReader(), id)) {
            Info scratch;
            LocationTree locs(DAT_145c07ec0);
            scratch.fileSize = 0; // Q14: split the scratch and tree initializations, preserving store order.
            locs.start = apOptionalStart;
            RegisterFoundStreamTraverser traverser(id);
            return locs.GetInfo(apNameText, scratch, &traverser);
        }
        return kNone;
    }
}
}   // namespace f4m_141b7d520

// @f4 0x141b7d740
// BSResource::ReplicateAt   bsresource.cpp:1379
namespace f4m_141b7d750 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(BSTSmartPointer&& rhs) : pPtr(rhs.pPtr) { rhs.pPtr = nullptr; }
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T& operator*() const { return *pPtr; }
private:
    T* pPtr;
};

namespace BSResource {
enum ErrorCode { kNone, kNotFound }; // Names inferred from results.
struct FileID {
    unsigned int fileHash, extension; // Names inferred from path hashing.
};
struct ID : FileID {
    explicit ID(const char*);
    unsigned int uiDir;
};
struct Info {
    Info() : ModifyTime(), CreateTime(), uiFileSize(0) {}
    FILETIME ModifyTime, CreateTime;
    uint64_t uiFileSize;
};
class Location;
class LocationTraverser {
public:
    virtual ~LocationTraverser() {}
    virtual void Visit(const char*, Location&) = 0; // Name inferred from callback use.
};
class Stream;
class AsyncStream;
class Location {
public:
    Location() : bMounted(false) {}
    virtual ~Location() { if (bMounted) Unmount(); }
    void Unmount() { DoUnmount(); }
    ErrorCode GetInfo(const char* path, Info& info, LocationTraverser* traverser) {
        return DoGetInfo(path, info, traverser);
    }
    virtual ErrorCode DoMount();
    virtual void DoUnmount();
    virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream>&, Location*&, bool, LocationTraverser*);
    virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream>&, Location*&, bool, LocationTraverser*);
    virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&);
    virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
    virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
    bool bMounted;
};

namespace SDirectory2 {
class Cursor;
class HandlePolicy {
public:
    static void ReleaseWriter(Cursor*);
};
struct WriterHandlePolicy {
    static void Release(Cursor* cursor) { HandlePolicy::ReleaseWriter(cursor); }
};
typedef BSTSmartPointer<Cursor, WriterHandlePolicy> Writer;
Writer GetWriter();
bool Exists(Cursor&, const ID&);
void ReplicateTo(const Writer&, const ID&);
void Register(const Writer&, const ID&, const char*, Location*);
}

extern Location* DAT_145c07ec0; // pinstanceS
}
extern "C" const void* const DAT_142e138c8[];
namespace BSResource {
struct LocationTree : Location {
    LocationTree(Location* start) : pStart(start) { *reinterpret_cast<const void* const**>(this) = DAT_142e138c8; pFallback = DAT_145c07ec0; }

    Location* pStart;
    Location* pFallback;
};


// src: PC_PDB_2019 0x141b7d750
ErrorCode ReplicateAt(const BSFixedString& aSourceNameText, const ID& aTargetNameID,
                      bool abRescanIfMissing, Location* apOptionalStart)
{
    ID id(aSourceNameText.QString());
    SDirectory2::Writer hw = SDirectory2::GetWriter();
    ErrorCode result = kNotFound;
    if (SDirectory2::Exists(*hw, id)) {
        SDirectory2::ReplicateTo(hw, aTargetNameID);
        result = kNone;
    } else if (abRescanIfMissing) {
        Info scratch;
        LocationTree locs(apOptionalStart);
        struct ReplicateFoundFunctor : LocationTraverser {
            ReplicateFoundFunctor(const ID& source, const ID& target, SDirectory2::Writer& hw)
                : source(source), target(target), writer(std::move(hw)) {}
            virtual void Visit(const char* path, Location& location) {
                SDirectory2::Register(writer, source, path, &location);
                SDirectory2::ReplicateTo(writer, target);
            }
            const ID& source;
            const ID& target;
            SDirectory2::Writer writer;
        } functor(id, aTargetNameID, hw);
        result = locs.GetInfo(aSourceNameText.QString(), scratch, &functor);
    }
    return result;
}
}
}   // namespace f4m_141b7d750

// @f4 0x141b7ee70
// BSResource::`anonymous namespace'::GlobalLocations::Traverse<BSResource::`anonymous namespace'::TCreateStreamFunctor<BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> > >   bsresource.cpp:237
namespace f4m_141b7ee80 {
// Holds the spin lock for its scope.
struct BSAutoLock_141b7ee80
{
    explicit BSAutoLock_141b7ee80(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock_141b7ee80() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Location_141b7ee80
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int DoCreateStream(const char* path, void* a, void* b, bool flag, uint64_t c);

    int CreateStream(const char* path, void* a, void* b, bool flag, uint64_t c)
    {
        if (path)
            return DoCreateStream(path, a, b, flag, c);
        return 2;
    }
};

// TCreateStreamFunctor<...>
struct Functor_141b7ee80
{
    int operator()(Location_141b7ee80* location, const char* path)
    {
        return location->CreateStream(path, a, b, flag, c);
    }

    void* a;            // 0x00
    void* b;            // 0x08
    uint64_t c;         // 0x10
    bool flag;          // 0x18
};

struct Node_141b7ee80
{
    Node_141b7ee80* next;           // 0x00
    Location_141b7ee80* location;   // 0x08
};

struct GlobalLocations_141b7ee80
{
    uint8_t pad00[0x14];
    BSSpinLock lock;            // 0x14
    Node_141b7ee80* head;       // 0x20

    int BSResource_GlobalLocations_Traverse(const char* apPath, Functor_141b7ee80& arFunctor);
};

// src: PC_PDB_2019 0x141b7ee80 (GlobalLocations::Traverse<TCreateStreamFunctor<...>>)
int GlobalLocations_141b7ee80::BSResource_GlobalLocations_Traverse(const char* apPath, Functor_141b7ee80& arFunctor)
{
    BSAutoLock_141b7ee80 guard(&lock);
    int result = 1;
    for (Node_141b7ee80* node = head; node && result; node = node->next)
        result = arFunctor(node->location, apPath);
    return result;
}
}   // namespace f4m_141b7ee80

// @f4 0x141b7f0e0
// BSResource::`anonymous namespace'::GlobalLocations::Traverse<BSResource::`anonymous namespace'::TCreateStreamFunctor<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> > >   bsresource.cpp:237
namespace f4m_141b7f0f0 {
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
enum ErrorCode {
    kErrorNone = 0,
    kErrorNotExist = 1,
    kErrorInvalidPath = 2
};

class Stream;
class LocationTraverser;

class Location {
public:
    virtual ~Location();
    virtual void Unknown08();  // slots +0x08 and +0x10 are not used here
    virtual void Unknown10();
    // Rejects a null path before asking the location.
    ErrorCode CreateStream(const char* apPath, BSTSmartPointer<Stream>& aspStream, Location*& aprLocation, bool abWritable, LocationTraverser* apTraverser)
    {
        return apPath ? DoCreateStream(apPath, aspStream, aprLocation, abWritable, apTraverser) : kErrorInvalidPath;
    }

    virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& aspStream, Location*& aprLocation, bool abWritable, LocationTraverser* apTraverser);  // +0x18
};

namespace {
// Opens a stream from the first location that has the path.
template <class T>
class TCreateStreamFunctor {
public:
    ErrorCode operator()(Location* apLocation, const char* apPath)
    {
        return apLocation->CreateStream(apPath, rspStream, rpLocation, bWritable, pTraverser);
    }

    T& rspStream;              // +0x00
    Location*& rpLocation;     // +0x08
    LocationTraverser* pTraverser;  // +0x10
    bool bWritable;            // +0x18
};

class GlobalLocations {
public:
    struct Node {
        Node* pNext;
        Location* pLocation;
    };

    template <class F>
    ErrorCode Traverse(const char* apPath, F& arFunctor);

    uint8_t auiData00[0x14];
    BSSpinLock kLock;  // +0x14
    uint32_t uiData1C;
    Node* pHead;       // +0x20
};
}

// src: PC_PDB_2019 0x141b7f0f0
template <>
ErrorCode GlobalLocations::Traverse<TCreateStreamFunctor<BSTSmartPointer<Stream> > >(const char* apPath, TCreateStreamFunctor<BSTSmartPointer<Stream> >& arFunctor)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    ErrorCode eResult = kErrorNotExist;
    for (Node* pNode = pHead; pNode && eResult != kErrorNone; pNode = pNode->pNext)
        eResult = arFunctor(pNode->pLocation, apPath);
    return eResult;
}
}
}   // namespace f4m_141b7f0f0

// @f4 0x141b7f4e0
// BSResource::`anonymous namespace'::GlobalLocations::Traverse<BSResource::`anonymous namespace'::GetInfoFunctor>   bsresource.cpp:237
namespace f4m_141b7f4f0 {
struct S_141b7f4f0_Arg3
{
    uint64_t m_o0;
    uint64_t m_o8;
};

struct S_141b7f4f0_Item
{
    virtual ~S_141b7f4f0_Item() {}
    virtual void VFunc1() {}
    virtual void VFunc2() {}
    virtual void VFunc3() {}
    virtual void VFunc4() {}
    virtual void VFunc5() {}
    virtual void VFunc6() {}
    virtual uint32_t VFunc7(void*, uint64_t, uint64_t) { return 0; }
};

struct S_141b7f4f0_Node
{
    S_141b7f4f0_Node* m_o0;
    S_141b7f4f0_Item* m_o8;
};

struct S_141b7f4f0_LockGuard
{
    BSSpinLock* target;

    S_141b7f4f0_LockGuard(BSSpinLock* lock) : target(lock)
    {
        target->Lock(nullptr);
    }

    ~S_141b7f4f0_LockGuard()
    {
        if (target)
            target->Unlock();
    }
};

struct S_141b7f4f0
{
    uint64_t m_o0;
    uint64_t m_o8;
    uint32_t m_o10;
    BSSpinLock m_o14;
    uint32_t m_o1c;
    S_141b7f4f0_Node* m_o20;
};

uint32_t BSResource_GlobalLocations_Traverse_2(S_141b7f4f0* self, void* arg2, S_141b7f4f0_Arg3* arg3)
{
    S_141b7f4f0_LockGuard guard(&self->m_o14);
    uint32_t result = 1;
    for (S_141b7f4f0_Node* node = self->m_o20; node && result; node = node->m_o0)
    {
        result = node->m_o8->VFunc7(arg2, arg3->m_o0, arg3->m_o8);
    }
    return result;
}
}   // namespace f4m_141b7f4f0

// @f4 0x141b7f860
// BSResource::`anonymous namespace'::GlobalLocations::Traverse<BSResource::`anonymous namespace'::TraversePrefixFunctor>   bsresource.cpp:237
namespace f4m_141b7f870 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem_141b7f870 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual uint32_t vf28(void* a, void* b);
};

struct Node_141b7f870 {
    Node_141b7f870* next;
    Elem_141b7f870* elem;
};

struct Obj_141b7f870 {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node_141b7f870* head;
};

uint32_t BSResource_GlobalLocations_Traverse_3(Obj_141b7f870* self, void* arg1, void** arg2) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node_141b7f870* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf28(arg1, *arg2);
    }
    return ok;
}
}   // namespace f4m_141b7f870

// @f4 0x141b7fa10
// BSResource::TraverseNameTextList<<lambda_6be0af57ac5281b78c979d0b38b3bdf5> >   bsresourceutil.h:156
namespace f4m_141b7fa20 {
extern "C" {
extern uint8_t DAT_142e138c8[];
extern uint8_t DAT_142e13ae8[];
extern uint8_t DAT_142e13828[];
extern uint8_t DAT_142c5bb68[];
extern void* DAT_145c07ec0;
extern void (__cdecl *DAT_142c5bb78)(void*);
void BSResource_RegisterPrefix(const char* prefix, void* a, void* b);
void BSResource_SDirectory2_GetWriter(void* outWriter);
void* BSTSingletonImplicit_QInstance();
void SDirectory2_HandlePolicy_ReleaseWriter(void* writer);
}

struct PrefixStream_141b7fa20 {
    void* vftable;
    uint8_t opened;
    uint8_t pad[7];
    void* context;
    void* allocator;

    PrefixStream_141b7fa20(void* ctx)
        : vftable(DAT_142e138c8), opened(0), context(ctx), allocator(DAT_145c07ec0) {}

    ~PrefixStream_141b7fa20() {
        vftable = DAT_142c5bb68;
        if (opened) {
            DAT_142c5bb78(this);
        }
    }

    void Process(const char* prefix, void* visitor) {
        typedef void (*ProcessFn)(PrefixStream_141b7fa20*, const char*, void*);
        ProcessFn* vt = reinterpret_cast<ProcessFn*>(vftable);
        vt[5](this, prefix, visitor);
    }
};

struct DirectoryVisitor_141b7fa20 {
    void* vftable;
    void* writer;
    void* target;
    void* remapTable;

    DirectoryVisitor_141b7fa20(void* targetPtr) : vftable(DAT_142e13ae8) {
        BSResource_SDirectory2_GetWriter(&writer);
        target = targetPtr;
        remapTable = BSTSingletonImplicit_QInstance();
    }

    ~DirectoryVisitor_141b7fa20() {
        vftable = DAT_142e13ae8;
        SDirectory2_HandlePolicy_ReleaseWriter(writer);
        vftable = DAT_142e13828;
    }
};

struct RegisterPrefixCtx_141b7fa20 {
    void* target;
    void* streamArg;
};

static __forceinline void ProcessFinalPrefix_141b7fa20(const char* prefix, RegisterPrefixCtx_141b7fa20* ctx) {
    void* target = ctx->target;
    PrefixStream_141b7fa20 stream(ctx->streamArg);
    DirectoryVisitor_141b7fa20 visitor(target);
    stream.Process(prefix, &visitor);
}

// Parses a comma-separated resource prefix list, registering intermediate prefixes and processing the final prefix.
// src: PC_PDB_2019 0x141b7fa20
void RegisterResourcePrefixes_141b7fa20(const char* str, RegisterPrefixCtx_141b7fa20* ctx) {
    char buf[260];
    char* out = nullptr;
    int ch = 0;
    int state = 0;
    while (state != 2) {
        switch (state) {
        case 0:
            ch = *str++;
            if (ch == 0) {
                state = 2;
            } else if (ch != '\t' && ch != ' ') {
                state = 1;
                out = buf;
            }
            break;
        case 1:
            switch (ch) {
            case 0:
                *out = 0;
                ProcessFinalPrefix_141b7fa20(buf, ctx);
                state = 2;
                break;
            case ',':
                *out = 0;
                BSResource_RegisterPrefix(buf, ctx->target, ctx->streamArg);
                state = 0;
                break;
            default:
                *out++ = static_cast<char>(ch);
                ch = *str++;
                break;
            }
            break;
        }
    }
}
}   // namespace f4m_141b7fa20

// @f4 0x141b7fb60
// BSResource::TraverseNameTextList<<lambda_b53adc3627b1b03517965ef1a2189f62> >   bsresourceutil.h:156
namespace f4m_141b7fb70 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    enum ErrorCode;
    class Location;
    class LocationTraverser;
    struct Info;
    class Stream;
    class AsyncStream;
    class ArchiveFoundStreamCB;

    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b6f6c0
        void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB);
    }
}

// a .data pointer with no name in the shared map: a Location* the game's LocationTree construction reads (src: PDB 1.10.155)
extern BSResource::Location* DAT_145c07ec0;

namespace BSResource
{
    // src: PDB 1.10.155 (the destructor, the constructors, virtual slots 1 to 11 (overload groups in descending slot order), methods operator= and Unmount, static members, the size, 0x10, the member bMounted at its offset)
    class Location
    {
    public:
        Location(const BSResource::Location&);
        Location() : bMounted(false) {}
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }
        BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
        virtual BSResource::ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
        uint8_t unknown009[0x7];
    };

    namespace
    {
        // src: PDB 1.10.155 (base, the constructor with its parameters apLhs and apRhs, the destructor, members at their offsets, the size, 0x20; virtual slots 0 to 11)
        struct LocationTree : public BSResource::Location
        {
            LocationTree(BSResource::Location* apLhs, BSResource::Location* apRhs) : pLhs(apLhs), pRhs(apRhs) {}
            virtual ~LocationTree() {}

            virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
            virtual BSResource::ErrorCode DoDelete(const char*);

            BSResource::Location* pLhs;
            BSResource::Location* pRhs;
        };
    }

    // src: PDB 1.10.155
    // @f4-second-body 0x140195650
    Location::~Location()
    {
        Unmount();
    }

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    // The function is BSResource::RegisterArchive2List.
    // src: PDB 1.10.155 (the lambda type and its captures)
    class lambda_b53adc3627b1b03517965ef1a2189f62
    {
    public:
        void operator()(const char* apPath) const
        {
            LocationTree locs(apOptionalStart, DAT_145c07ec0);
            Archive2::Register(apPath, &locs, apCB);
        }

        BSResource::Location* apOptionalStart;
        BSResource::ArchiveFoundStreamCB* apCB;
    };
}

// BSResource::TraverseNameTextList<lambda_b53adc3627b1b03517965ef1a2189f62> (src: PDB 1.10.155): a function-template instance over a lambda type, written under its address placeholder.
void BSResource_TraverseNameTextList(const char* apNameTextList, const BSResource::lambda_b53adc3627b1b03517965ef1a2189f62& arFunctor)
{
    char name[260];
    char* pNamePtr = 0;
    int cCurrent = 0;
    const char* pPtr = apNameTextList;
    enum
    {
        EATWHITE = 0,
        PARSENAME = 1,
        DONE = 2
    } eState = EATWHITE;

    while (eState != DONE)
    {
        switch (eState)
        {
        case PARSENAME:
            if (cCurrent && cCurrent != ',')
            {
                *pNamePtr++ = (char)cCurrent;
                cCurrent = *pPtr++;
                break;
            }
            if (!cCurrent)
            {
                *pNamePtr = '\0';
                arFunctor(name);
                eState = DONE;
                break;
            }
            *pNamePtr = '\0';
            arFunctor(name);
            eState = EATWHITE;
            break;
        case EATWHITE:
            cCurrent = *pPtr++;
            if (!cCurrent)
            {
                eState = DONE;
                break;
            }
            if (cCurrent == '\t' || cCurrent == ' ')
                break;
            eState = PARSENAME;
            pNamePtr = name;
            break;
        case DONE:
            break;
        }
    }
}
}   // namespace f4m_141b7fb70

// @f4 0x141b7fcb0
// BSResource::TraverseNameTextList<<lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62> >   bsresourceutil.h:156
namespace f4m_141b7fcc0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    enum ErrorCode;
    class Location;
    class LocationTraverser;
    struct Info;
    class Stream;
    class AsyncStream;
    class ArchiveFoundStreamCB;

    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b6f6c0
        void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB);
    }
}

// a .data pointer with no name in the shared map: a Location* the game's LocationTree construction reads (src: PDB 1.10.155)
extern BSResource::Location* DAT_145c07ec0;

namespace BSResource
{
    // src: PDB 1.10.155 (the destructor, the constructors, virtual slots 1 to 11 (overload groups in descending slot order), methods operator= and Unmount, static members, the size, 0x10, the member bMounted at its offset)
    class Location
    {
    public:
        Location(const BSResource::Location&);
        Location() : bMounted(false) {}
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }
        BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
        virtual BSResource::ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
        uint8_t unknown009[0x7];
    };

    namespace
    {
        // src: PDB 1.10.155 (base, the constructor with its parameters apLhs and apRhs, the destructor, members at their offsets, the size, 0x20; virtual slots 0 to 11)
        struct LocationTree : public BSResource::Location
        {
            LocationTree(BSResource::Location* apLhs, BSResource::Location* apRhs) : pLhs(apLhs), pRhs(apRhs) {}
            virtual ~LocationTree() {}

            virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
            virtual BSResource::ErrorCode DoDelete(const char*);

            BSResource::Location* pLhs;
            BSResource::Location* pRhs;
        };
    }

    // src: PDB 1.10.155
    // @f4-second-body 0x140195650
    Location::~Location()
    {
        Unmount();
    }

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    // It registers each non-empty archive name over a tree of the optional start location and the default one.
    // src: PDB 1.10.155 (the lambda type and its captures)
    class lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62
    {
    public:
        void operator()(const char* apPath) const
        {
            // Q14: local aggregate copy keeps load schedule before terminator
            lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62 a = { apOptionalStart, apCB };
            if (*apPath)
            {
                LocationTree locs(a.apOptionalStart, DAT_145c07ec0);
                Archive2::Register(apPath, &locs, a.apCB);
            }
        }

        BSResource::Location* apOptionalStart;
        BSResource::ArchiveFoundStreamCB* apCB;
    };
}

namespace BSResource
{
    template <class Fn>
    void TraverseNameTextList(const char* apNameTextList, const Fn& arFunctor);
}

// src: PC_PDB_2019 0x141b7fcc0
template <>
void BSResource::TraverseNameTextList<BSResource::lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62>(const char* apNameTextList, const BSResource::lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62& arFunctor)
{
    char name[260];
    char* pNamePtr = 0;
    int cCurrent = 0;
    const char* pPtr = apNameTextList;
    enum State { EATWHITE = 0, PARSENAME = 1, DONE = 2 };
    State eState = EATWHITE;

    while (eState != DONE)
    {
        switch (eState)
        {
        case PARSENAME:
            if (cCurrent && cCurrent != ',')
            {
                *pNamePtr++ = (char)cCurrent;
                cCurrent = *pPtr++;
                break;
            }
            if (!cCurrent)
            {
                *pNamePtr = '\0';
                arFunctor(name);
                eState = DONE;
                break;
            }
            *pNamePtr = '\0';
            arFunctor(name);
            eState = EATWHITE;
            break;
        case EATWHITE:
            cCurrent = *pPtr++;
            if (!cCurrent)
            {
                eState = DONE;
                break;
            }
            if (cCurrent == '\t' || cCurrent == ' ')
                break;
            eState = PARSENAME;
            pNamePtr = name;
            break;
        case DONE:
            break;
        }
    }
}
}   // namespace f4m_141b7fcc0

// @f4 0x141b80970
// BSResource::`anonymous namespace'::DevNull::~DevNull   bsresource.cpp:984
namespace f4m_141b80980 {
// src: PC_PDB_2019 0x141b80980
// BSResource::`anonymous namespace'::DevNull::~DevNull() (BSResource/BSResource.cpp): releases the two null streams,
// clears the singleton instance and unmounts the base location.

extern void* DAT_145c07ec8;   // DevNull's singleton instance pointer (src: PC_PDB_2019 data name)
extern const void* const DAT_142e13a58[];   // DevNull's vtable (anonymous-namespace name, not reproducible)

namespace BSResource
{
    struct Info;

    // src: PC_PDB_2019 (BSResource::StreamBase)
    class StreamBase
    {
    public:
        virtual ~StreamBase() throw();

        uint32_t DecRef()
        {
            uint32_t uiFlags = uiStreamFlags;
            uint32_t uiOld;
            uint32_t uiNew;
            do {
                uiOld = uiFlags;
                uiNew = uiOld - 0x1000;
                uiFlags = _InterlockedCompareExchange((long*)&uiStreamFlags, uiNew, uiOld);
            } while (uiFlags != uiOld);
            return uiNew & 0xFFFFF000;
        }

        uint32_t uiTotalSize;     // +08
        uint32_t uiStreamFlags;   // +0C
    };

    // src: PC_PDB_2019 (BSTSmartPointer<T>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        ~BSTSmartPointer()
        {
            T* pObj = pObject;
            if (pObj && pObj->DecRef() == 0) {
                delete pObj;
            }
        }

        T* pObject;
    };

    // src: PC_PDB_2019 (BSResource::Location)
    class Location
    {
    public:
        virtual ~Location()
        {
            if (bMounted)
                Unmount();
        }
        void Unmount() { DoUnmount(); }
        virtual int DoMount();
        virtual void DoUnmount() throw();

        bool bMounted;  // 08
    };

    namespace
    {
        // src: PC_PDB_2019 (BSTSingletonSDM traits and static buffer policies, empty)
        struct DevNullTraits
        {
        };

        struct DevNullBuffer
        {
        };

        // src: PC_PDB_2019 (BSTSingletonSDM<DevNull>, reduced to the instance it clears)
        struct DevNullSingleton : public DevNullTraits, public DevNullBuffer
        {
            ~DevNullSingleton() { DAT_145c07ec8 = 0; }
        };

        // src: PC_PDB_2019 (BSResource::`anonymous namespace'::DevNull)
        class __declspec(novtable) DevNull : public Location, public DevNullSingleton
        {
        public:
            virtual ~DevNull();

            BSTSmartPointer<StreamBase> spStream;        // 18
            BSTSmartPointer<StreamBase> spAsyncStream;   // 20
        };

        DevNull::~DevNull()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142e13a58;
        }
    }
}
}   // namespace f4m_141b80980

// @f4 0x141b81940
// BSResource::`anonymous namespace'::GlobalLocations::DoDelete   bsresource.cpp:404
namespace f4m_141b81950 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem_141b81950 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual uint32_t vf40(void* a);
};

struct Node_141b81950 {
    Node_141b81950* next;
    Elem_141b81950* elem;
};

struct Obj_141b81950 {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node_141b81950* head;
};

uint32_t BSResource_GlobalLocations_DoDelete(Obj_141b81950* self, void* arg1) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node_141b81950* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf40(arg1);
    }
    return ok;
}
}   // namespace f4m_141b81950

// @f4 0x141b81ad0
// BSResource::`anonymous namespace'::GlobalLocations::DoGetInfo   bsresource.cpp:374
namespace f4m_141b81ae0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

class EventSink {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint32_t ProcessEvent(void* event, void* source, void* extra);
};

struct SinkNode {
    SinkNode* next;
    EventSink* sink;
};

struct EventSource {
    uint32_t BSResource_GlobalLocations_DoGetInfo(void* event, void* source, void* extra);

    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint32_t unk1c;
    SinkNode* sinks;
};

// Dispatches the event to every sink until one stops it.
uint32_t EventSource::BSResource_GlobalLocations_DoGetInfo(void* event, void* source, void* extra) {
    LockGuard guard(&lock);
    uint32_t result = 1;
    for (SinkNode* node = sinks; node && result; node = node->next) {
        result = node->sink->ProcessEvent(event, source, extra);
    }
    return result;
}
}   // namespace f4m_141b81ae0

// @f4 0x141b81b80
// BSResource::`anonymous namespace'::GlobalLocations::DoGetInfo   bsresource.cpp:360
namespace f4m_141b81b90 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem_141b81b90 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual uint32_t vf38(void* a, void* b, void* c);
};

struct Node_141b81b90 {
    Node_141b81b90* next;
    Elem_141b81b90* elem;
};

struct Obj_141b81b90 {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node_141b81b90* head;
};

uint32_t BSResource_GlobalLocations_DoGetInfo_2(Obj_141b81b90* self, void* arg1, void* arg2, void* arg3) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node_141b81b90* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf38(arg1, arg2, arg3);
    }
    return ok;
}
}   // namespace f4m_141b81b90

// @f4 0x141b81d60
// BSResource::`anonymous namespace'::GlobalLocations::DoMount   bsresource.cpp:272
namespace f4m_141b81d70 {
// src: PC_PDB_2019 0x141b81d70

// A location that is mounted on demand: Mount() (virtual slot 1) returns non-zero while it cannot be mounted yet.
struct LocationItem_141b81d70
{
	virtual void vf00();
	virtual int Mount();
	bool mounted;  // 08
};

struct LocationNode_141b81d70
{
	LocationNode_141b81d70* next;    // 00
	LocationItem_141b81d70* item;    // 08
};

// The global locations set: pending nodes under a spin lock; nodes that fail to mount move to a second list.
struct GlobalLocations_141b81d70
{
	virtual void vf00();
	virtual int BSResource_GlobalLocations_DoMount();
	unsigned __int64 unk08;
	unsigned int unk10;
	BSSpinLock lock;                      // 14
	unsigned int unk1c;
	LocationNode_141b81d70* pending;      // 20
	unsigned __int64 unk28;
	LocationNode_141b81d70* retry;        // 30
};

int GlobalLocations_141b81d70::BSResource_GlobalLocations_DoMount()
{
	LocationNode_141b81d70** link = &pending;
	int result = 3;
	BSAutoLock<BSSpinLock> guard(lock);
	for (LocationNode_141b81d70* node = pending; node; node = *link) {
		LocationItem_141b81d70* item = node->item;
		if (!item->mounted) {
			if (item->Mount() == 0) {
				item->mounted = true;
			} else {
				*link = node->next;
				node->next = retry;
				retry = node;
				continue;
			}
		}
		link = &node->next;
	}
	if (pending)
		result = 0;
	return result;
}
}   // namespace f4m_141b81d70

// @f4 0x141b81e80
// BSResource::`anonymous namespace'::GlobalLocations::DoTraversePrefix   bsresource.cpp:385
namespace f4m_141b81e90 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem_141b81e90 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual uint32_t vf28(void* a, void* b);
};

struct Node_141b81e90 {
    Node_141b81e90* next;
    Elem_141b81e90* elem;
};

struct Obj_141b81e90 {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node_141b81e90* head;
};

uint32_t BSResource_GlobalLocations_DoTraversePrefix(Obj_141b81e90* self, void* arg1, void* arg2) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node_141b81e90* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf28(arg1, arg2);
    }
    return ok;
}
}   // namespace f4m_141b81e90

// @f4 0x141b81fb0
// BSResource::`anonymous namespace'::GlobalLocations::DoUnmount   bsresource.cpp:391
namespace f4m_141b81fc0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141b81fc0
{
    explicit BSAutoLock_141b81fc0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141b81fc0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Location_141b81fc0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char state;
};

struct LocationEntry_141b81fc0
{
    LocationEntry_141b81fc0* next;
    Location_141b81fc0* location;
};

class GlobalLocations_141b81fc0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void BSResource_GlobalLocations_DoUnmount();

    char pad[0x14 - 8];
    BSSpinLock lock;
    LocationEntry_141b81fc0* head;
};

void GlobalLocations_141b81fc0::BSResource_GlobalLocations_DoUnmount()
{
    BSAutoLock_141b81fc0 guard(&lock);
    for (LocationEntry_141b81fc0* e = head; e; e = e->next)
    {
        Location_141b81fc0* loc = e->location;
        if (loc->state)
            loc->Update();
    }
}
}   // namespace f4m_141b81fc0

// @f4 0x141b82030
// BSResource::`anonymous namespace'::GlobalLocations::FlushPendingMounts   bsresource.cpp:491
namespace f4m_141b82040 {
struct S_Node_141b82040 {
    S_Node_141b82040* m_o00;
    void* m_o08;
    uint32_t m_o10;
};

struct S_141b82040 {
    uint64_t m_o00;
    uint64_t m_o08;
    uint32_t m_o10;
    BSSpinLock m_o14;
    uint32_t m_o1c;
    uint64_t m_o20;
    S_Node_141b82040* m_o28;
    S_Node_141b82040* m_o30;
};

struct LockGuard_141b82040 {
    BSSpinLock* m_target;
    LockGuard_141b82040(BSSpinLock* target) : m_target(target) {
        m_target->Lock(nullptr);
    }
    ~LockGuard_141b82040() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

extern void BSResource_GlobalLocations_Insert(S_141b82040* a1, void* a2, uint32_t a3);

void BSResource_GlobalLocations_FlushPendingMounts(S_141b82040* a1) {
    if (!a1->m_o28) {
        return;
    }
    LockGuard_141b82040 guard(&a1->m_o14);
    S_Node_141b82040* node = a1->m_o28;
    a1->m_o28 = nullptr;
    while (node) {
        S_Node_141b82040* next = node->m_o00;
        node->m_o00 = a1->m_o30;
        a1->m_o30 = node;
        BSResource_GlobalLocations_Insert(a1, node->m_o08, node->m_o10);
        node = next;
    }
}
}   // namespace f4m_141b82040

// @f4 0x141b826b0
// BSResource::`anonymous namespace'::GlobalLocations::Insert   bsresource.cpp:412
namespace f4m_141b826c0 {
struct Val {
    virtual void V0();
    virtual int32_t V8();
    uint8_t m08;
};

struct Node {
    Node() : next(0), val(0), prio((uint32_t)-1) {}
    Node* next;
    Val* val;
    uint32_t prio;
};

struct Obj {
    uint64_t m00[2];
    uint32_t m10;
    BSSpinLock lock;
    uint32_t m1C;
    Node* head;
    Node* tail;
    Node* freeList;
};

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" Node* MemoryManager_Allocate(void* a, uint32_t sz, uint32_t align, uint32_t f);

void BSResource_GlobalLocations_Insert(Obj* self, Val* val, uint32_t prio) {
    BSAutoLock<BSSpinLock> g(self->lock);
    Node** prev = &self->head;
    Node* found = 0;
    Node* cur = self->head;
    while (cur && cur->prio < prio) {
        if (cur->val == val) {
            found = cur;
            *prev = cur->next;
        } else {
            prev = &cur->next;
        }
        cur = *prev;
    }
    Node** insertPos = prev;
    if (!found) {
        while (!found) {
            cur = *prev;
            if (!cur) {
                break;
            }
            if (cur->val == val) {
                found = cur;
                *prev = cur->next;
            } else {
                prev = &cur->next;
            }
        }
        if (!found) {
            found = self->freeList;
            if (found) {
                self->freeList = found->next;
            } else {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                Node* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
                found = mem ? new (mem) Node() : 0;
            }
            if (!found) {
                return;
            }
        }
    }
    if (!val->m08) {
        if (!val->V8()) {
            val->m08 = 1;
        } else {
            insertPos = &self->tail;
        }
    }
    found->val = val;
    found->prio = prio;
    found->next = *insertPos;
    *insertPos = found;
}
}   // namespace f4m_141b826c0

// @f4 0x141b83850
// BSResource::`anonymous namespace'::GlobalLocations::Unregister   bsresource.cpp:532
namespace f4m_141b83860 {
namespace BSResource
{
// src: PC_PDB_2019 (BSResource::Location, 0x10 bytes: vtable, bMounted); slots 1 and 2 named from the GlobalLocations
// vtable 0x142e13858 (DoMount 0x141b81d70, DoUnmount 0x141b81fc0)
class Location
{
public:
    virtual ~Location();
    virtual int DoMount();      // slot 1 (+0x08)
    virtual void DoUnmount();   // slot 2 (+0x10)

    bool bMounted;              // 0x08
};

namespace
{
// src: PC_PDB_2019 (GlobalLocations; the list node type is GlobalLocations::Entry, from ClearList 0x141b81540);
// only the members used here are named
class GlobalLocations : public Location
{
public:
    // src: reasoned layout (a registered location and the next entry)
    struct Entry
    {
        Entry* pNext;           // 0x00
        Location* pLocation;    // 0x08
    };

    void Unregister(Location* apLocation);

    unsigned char pad_0010[0x4];
    BSSpinLock kLock;           // 0x14
    unsigned char pad_001c[0x4];
    Entry* pEntries;            // 0x20 (reasoned name: the registered list)
    Entry* pPending;            // 0x28 (reasoned name)
    Entry* pFreeEntries;        // 0x30 (reasoned name: removed entries are kept for reuse)
};

// Removes a location from the registered list, keeps its entry on the free list and unmounts it when it is mounted.
// src: PC_PDB_2019 0x141b83860
void GlobalLocations::Unregister(Location* apLocation)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    // Q14: the done flag is tested first in the loop condition (keeps the game's top-tested walk)
    bool bDone = false;
    Entry** ppLink = &pEntries;
    while (!bDone && *ppLink)
    {
        Entry* pEntry = *ppLink;
        if (pEntry->pLocation == apLocation)
        {
            *ppLink = pEntry->pNext;
            pEntry->pNext = pFreeEntries;
            pFreeEntries = pEntry;
            if (pEntry->pLocation->bMounted)
                pEntry->pLocation->DoUnmount();
            bDone = true;
        }
        else
        {
            ppLink = &pEntry->pNext;
        }
    }
}
}
}
}   // namespace f4m_141b83860
