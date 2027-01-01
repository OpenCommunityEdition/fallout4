#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1421271c0
// Scaleform::GFx::ResourceLib::ResourceSlot::ResourceSlot   gfx_resource.cpp:92
namespace f4m_1421271d0 {
// src: PDB name (Scaleform::GFx::ResourceLib::ResourceSlot::ResourceSlot), Scaleform SDK: a slot for a resource that is
// being resolved, keyed by the resource key and tied to the weak library that resolves it.

namespace Scaleform
{
    class RefCountVImpl;
}

// RefCountVImpl::AddRef / Release (not inlined in the game).
void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* object);
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* object);

extern const void* const DAT_142eb9dc0[];   // ResourceLib::ResourceSlot vtable

namespace Scaleform
{
    // src: Scaleform SDK
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform SDK
    class __declspec(novtable) RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: Scaleform SDK
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
        void Release() { Scaleform_RefCountImpl_Release(this); }
    };

    // src: Scaleform SDK (RefCountBase<C, StatType>: the counted base of a class C, reduced)
    template <class C, int StatType>
    class __declspec(novtable) RefCountBase : public RefCountImpl
    {
    public:
        RefCountBase() {}
    };

    // src: Scaleform SDK (smart pointer, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    // src: Scaleform SDK
    class String
    {
    public:
        String();

        void* pData;
    };

    // src: Scaleform SDK (Event, reduced: only its constructor is used here)
    class Event
    {
    public:
        Event(bool setInitially = 0, bool multiWait = 0);

        void* pImpl[4];
    };

    namespace GFx
    {
        class Resource;

        // src: Scaleform SDK
        class ResourceKey
        {
        public:
            typedef void* KeyHandle;

            class KeyInterface
            {
            public:
                virtual ~KeyInterface() {}
                virtual void AddRef(KeyHandle hdata) = 0;
                virtual void Release(KeyHandle hdata) = 0;
            };

            ResourceKey() : pKeyInterface(0), hKeyData(0) {}

            ResourceKey& operator=(const ResourceKey& src)
            {
                if (src.pKeyInterface)
                    src.pKeyInterface->AddRef(src.hKeyData);
                if (pKeyInterface)
                    pKeyInterface->Release(hKeyData);
                pKeyInterface = src.pKeyInterface;
                hKeyData = src.hKeyData;
                return *this;
            }

            KeyInterface* pKeyInterface;   // 00
            KeyHandle hKeyData;            // 08
        };

        // src: Scaleform SDK
        class ResourceWeakLib : public RefCountVImpl
        {
        };

        // src: Scaleform SDK
        class ResourceLib
        {
        public:
            class __declspec(novtable) ResourceSlot : public RefCountBase<ResourceSlot, 2>
            {
            public:
                enum ResolveState
                {
                    Resolve_InProgress,
                    Resolve_Success,
                    Resolve_Fail
                };

                ResourceSlot(ResourceWeakLib* plib, const ResourceKey& key);
                virtual ~ResourceSlot();

                Ptr<ResourceWeakLib> pLib;   // 10
                ResolveState State;          // 18
                Resource* pResource;         // 20
                ResourceKey Key;             // 28
                String ErrorMessage;         // 38
                Event ResolveComplete;       // 40
            };
        };

    }

    // The slot's own vtable is installed by its counted base.
    template <>
    inline RefCountBase<GFx::ResourceLib::ResourceSlot, 2>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142eb9dc0;
    }

    namespace GFx
    {
        ResourceLib::ResourceSlot::ResourceSlot(ResourceWeakLib* plib, const ResourceKey& key)
        {
            pLib = plib;
            State = Resolve_InProgress;
            pResource = 0;
            Key = key;
        }
    }
}
}   // namespace f4m_1421271d0

// @f4 0x1421277a0
// Scaleform::GFx::ResourceWeakLib::~ResourceWeakLib   gfx_resource.cpp:275
namespace f4m_1421277b0 {
// Scaleform::GFx::ResourceWeakLib vftable (no symbol-map name)
extern const void* const DAT_142eb9dd0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the free slot (0x60) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        ~RefCountImplCore() { Scaleform_RefCountImplCore_dtor(); }

        // RefCountImplCore's destructor has no symbol-map name
        void Scaleform_RefCountImplCore_dtor();

        const void* const* vfptr;
        volatile int RefCount;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        ~Lock();
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class ResourceLib;

        // stand-in: only the owner pointer is reached here
        class Resource
        {
        public:
            void SetOwnerResourceLib(ResourceLib* plib) { pLib = plib; }

            const void* const* vfptr;
            volatile int RefCount;
            ResourceLib* pLib;
        };

        // stand-in: only the virtual release (slot 8) is reached here
        class ResourceBinding
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void Release();
        };

        // stand-in: a cached-entry hash of resource keys to resources
        class ResourceHash
        {
        public:
            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                void Clear() { NextInChain = -2; }

                SPInt NextInChain;
                UPInt HashValue;
                void* Key;
                Resource* pResource;
            };

            struct TableType
            {
                UPInt EntryCount;
                UPInt SizeMask;
                Entry Entries[1];
            };

            class ConstIterator
            {
            public:
                ConstIterator() : pHash(0), Index(0) {}
                ConstIterator(const ResourceHash* phash, SPInt index) : pHash(phash), Index(index) {}

                bool IsEnd() const { return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask; }
                const Entry& operator*() const { return pHash->E(Index); }
                void operator++()
                {
                    if (Index <= (SPInt)pHash->pTable->SizeMask)
                    {
                        Index++;
                        while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                            Index++;
                    }
                }

                const ResourceHash* pHash;
                SPInt Index;
            };

            ~ResourceHash() { Clear(); }

            Entry& E(UPInt index) const { return pTable->Entries[index]; }

            ConstIterator Begin() const
            {
                if (pTable == 0)
                    return ConstIterator(0, 0);
                UPInt i = 0;
                while (i <= pTable->SizeMask && E(i).IsEmpty())
                    ++i;
                return ConstIterator(this, i);
            }

            void Clear()
            {
                if (pTable)
                {
                    for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
                    {
                        Entry* e = &E(i);
                        if (!e->IsEmpty())
                            e->Clear();
                    }
                    if (pTable)
                        Scaleform_Memory_pGlobalHeap->Free(pTable);
                    pTable = 0;
                }
            }

            TableType* pTable;
        };

        class ResourceWeakLib : public RefCountImplCore
        {
        public:
            ~ResourceWeakLib();

            void* pStrongLib;
            Lock ResourceLock;
            ResourceHash Resources;
            Ptr<ResourceBinding> pBinding;
        };

        // src: PC_PDB_2019 0x1421277b0
        ResourceWeakLib::~ResourceWeakLib()
        {
            vfptr = DAT_142eb9dd0;
            Lock::Locker lock(&ResourceLock);
            ResourceHash::ConstIterator it;
            it = Resources.Begin();
            for (; !it.IsEnd(); ++it)
                (*it).pResource->SetOwnerResourceLib(0);
        }
    }
}
}   // namespace f4m_1421277b0

// @f4 0x142127d40
// Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp::operator()   gfx_resource.h:841
namespace f4m_142127d50 {
// src: PC_PDB_2019 0x142127d50

namespace Scaleform {
namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* data) = 0;
        virtual void Release(void* data) = 0;
        virtual int GetKeyType(void* data) const = 0;
        virtual unsigned __int64 GetHashCode(void* data) const = 0;
        virtual bool KeyEquals(void* data, const ResourceKey& other) = 0;
    };

    class HashOp {
    public:
        unsigned __int64 operator()(const ResourceKey& key) const
        {
            return key.iface ? key.iface->GetHashCode(key.data) : 0;
        }
    };

    ResourceKey() : iface(0), data(0) {}
    ResourceKey(const ResourceKey& other)
    {
        if (other.iface) other.iface->AddRef(other.data);
        iface = other.iface;
        data = other.data;
    }
    ~ResourceKey()
    {
        if (iface) iface->Release(data);
    }

    KeyInterface* iface;
    void* data;
};

class Resource {
public:
    virtual ~Resource();
    virtual ResourceKey GetKey();
};

class ResourceSlot {
public:
    const ResourceKey& GetKey() const { return key; }

    unsigned char pad[0x28];
    ResourceKey key;
};

namespace ResourceWeakLib {

struct ResourceNode {
    enum NodeType { kResource, kResolver };
    NodeType type;
    union {
        ResourceSlot* resolver;
        Resource* resource;
    };

    struct HashOp {
        unsigned __int64 operator()(const ResourceNode& node) const;
    };
};

} // namespace ResourceWeakLib
} // namespace GFx
} // namespace Scaleform

unsigned __int64 Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp::operator()(
    const Scaleform::GFx::ResourceWeakLib::ResourceNode& node) const
{
    Scaleform::GFx::ResourceKey key =
        (node.type == Scaleform::GFx::ResourceWeakLib::ResourceNode::kResource)
            ? node.resource->GetKey()
            : node.resolver->GetKey();
    return Scaleform::GFx::ResourceKey::HashOp()(key);
}
}   // namespace f4m_142127d50

// @f4 0x1421283c0
// Scaleform::GFx::ResourceLib::ResourceSlot::CancelResolve   gfx_resource.cpp:185
namespace f4m_1421283d0 {
// src: PC_PDB_2019 0x1421283d0
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

namespace Scaleform {

class Mutex
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
    char cs[0x28];
};

class String
{
public:
    void operator=(const char* pstr);
    void* pData;
};

class Event
{
public:
    void SetEvent();
};

namespace GFx {

class ResourceKey { public: void* pKeyInterface; void* hKeyData; };

struct ResourceSet_1421283d0
{
    void Scaleform_HashSetBase_RemoveAlt(const ResourceKey& key); // HashSetBase<ResourceNode,...>::RemoveAlt<ResourceKey>
};

class ResourceWeakLib
{
public:
    char pad[0x18];
    Mutex ResourceLock;            // 0x18
    ResourceSet_1421283d0 ResourceSet; // 0x40
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        enum ResolveState { Resolve_InProgress, Resolve_Success, Resolve_Fail };
        void CancelResolve(const char* perrorMessage);
        char pad[0x10];
        ResourceWeakLib* pLib; // 0x10
        ResolveState State;    // 0x18
        char pad1c[0xc];
        ResourceKey Key;       // 0x28
        String ErrorMessage;   // 0x38
        Event ResolveComplete; // 0x40
    };
};

void ResourceLib::ResourceSlot::CancelResolve(const char* perrorMessage)
{
    Mutex::Locker lock(&pLib->ResourceLock);
    State = Resolve_Fail;
    ErrorMessage = perrorMessage;
    pLib->ResourceSet.Scaleform_HashSetBase_RemoveAlt(Key);
    ResolveComplete.SetEvent();
}

} }
}   // namespace f4m_1421283d0

// @f4 0x1421288d0
// Scaleform::GFx::ResourceWeakLib::GetResource   gfx_resource.cpp:295
namespace f4m_1421288e0 {
// EnterCriticalSection / LeaveCriticalSection import slots
extern "C" void(__stdcall* imp_EnterCriticalSection)(CRITICAL_SECTION*);
extern "C" void(__stdcall* imp_LeaveCriticalSection)(CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the layout is reached here
    class RefCountImplCore
    {
    public:
        virtual void vf00();

        volatile int RefCount;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { imp_EnterCriticalSection(&cs); }
        void Unlock() { imp_LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index) const { return *(((Entry*)(pTable + 1)) + index); }

        template <class K>
        C* Get(const K& key)
        {
            SPInt index = findIndex(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        template <class K>
        SPInt findIndex(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

    private:
        template <class K>
        __declspec(noalias) SPInt findIndexCore(const K& key, UPInt hashValue) const;

    public:
        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
    {
    };

    namespace GFx
    {
        // stand-in: only the hash code (slot 4) is reached here
        class ResourceKeyInterface
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual UPInt GetHashCode(void* hdata) const;
        };

        class ResourceKey
        {
        public:
            UPInt GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

            ResourceKeyInterface* pKeyInterface;
            void* hKeyData;
        };

        class Resource
        {
        public:
            virtual ~Resource();

            bool AddRef_NotZero()
            {
                while (1)
                {
                    long refCount = RefCount;
                    if (refCount == 0)
                        return 0;
                    if (_InterlockedCompareExchange(&RefCount, refCount + 1, refCount) == refCount)
                        break;
                }
                return 1;
            }

            volatile long RefCount;
        };

        class ResourceLib;

        class ResourceWeakLib : public RefCountImplCore
        {
        public:
            struct ResourceNode
            {
                enum NodeType
                {
                    Node_Resource,
                    Node_Loading
                };

                struct HashOp
                {
                    UPInt operator()(const ResourceNode& node) const;
                    UPInt operator()(const ResourceKey& k) const { return k.GetHashCode(); }
                };

                NodeType Type;
                Resource* pResource;
            };

            Resource* GetResource(const ResourceKey& k);

            ResourceLib* pStrongLib;
            Lock ResourceLock;
            HashSet<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
        };

        // src: PC_PDB_2019 0x1421288e0
        Resource* ResourceWeakLib::GetResource(const ResourceKey& k)
        {
            Lock::Locker lock(&ResourceLock);

            ResourceNode* pnode = Resources.Get(k);
            if (pnode && pnode->Type == ResourceNode::Node_Resource)
            {
                if (pnode->pResource->AddRef_NotZero())
                    return pnode->pResource;
            }
            return 0;
        }
    }
}
}   // namespace f4m_1421288e0

// @f4 0x142128e60
// Scaleform::GFx::ResourceWeakLib::RemoveResourceOnRelease   gfx_resource.cpp:454
namespace f4m_142128e70 {
// src: PC_PDB_2019 0x142128e70 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, DoLock, Unlock, Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class T, int Id> struct AllocatorGH;

    // src: PDB 1.10.155 (members)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, Get, Remove, findIndex, findIndexCore, RemoveAlt)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        Element& E(unsigned __int64 index) { return reinterpret_cast<Element*>(pTable + 1)[index]; }

        template <class Key>
        T* Get(const Key& key)
        {
            __int64 index = findIndex(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        template <class Key>
        void Remove(const Key& key) { RemoveAlt(key); }

        template <class Key>
        void RemoveAlt(const Key& key);

        TableType* pTable;

    private:
        template <class Key>
        __int64 findIndex(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = Hasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 hashValue) const;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, Element>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, destructor, KeyInterface slots)
        class ResourceKey
        {
        public:
            class KeyInterface
            {
            public:
                virtual ~KeyInterface();
                virtual void AddRef(void* hdata) = 0;
                virtual void Release(void* hdata) = 0;
                virtual int GetKeyType(void* hdata) const = 0;
                virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
            };

            ~ResourceKey()
            {
                if (pKeyInterface)
                {
                    pKeyInterface->Release(hKeyData);
                }
            }

            // src: PDB 1.10.155 (HashOp)
            class HashOp
            {
            public:
                unsigned __int64 operator()(const ResourceKey& key)
                {
                    return key.pKeyInterface ? key.pKeyInterface->GetHashCode(key.hKeyData) : 0;
                }
            };

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (virtual slots)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual ResourceKey GetKey();
        };

        // src: PDB 1.10.155 (members, virtual slots, ResourceNode and its HashOp)
        class ResourceWeakLib
        {
        public:
            struct ResourceNode
            {
                enum NodeType
                {
                    Node_Resource = 0,
                    Node_Resolver = 1
                };

                struct HashOp
                {
                    unsigned __int64 operator()(const ResourceKey& key) const { return ResourceKey::HashOp()(key); }
                };

                NodeType Type;
                union
                {
                    Resource* pResource;
                    uint8_t unknown008[0x8];
                };
            };

            virtual ~ResourceWeakLib();
            virtual void RemoveResourceOnRelease(Resource* pres);

            uint8_t unknown008[0x10];
            Lock ResourceLock;
            HashSet<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>,
                    HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
        };
    }

    namespace GFx
    {
        void ResourceWeakLib::RemoveResourceOnRelease(Resource* pres)
        {
            Lock::Locker guard(&ResourceLock);

            // the entry may already be gone or point at a replacement by now
            ResourceNode* node = Resources.Get(pres->GetKey());
            if (node && node->Type == ResourceNode::Node_Resource && node->pResource == pres)
            {
                Resources.Remove(pres->GetKey());
            }
        }
    }
}
}   // namespace f4m_142128e70

// @f4 0x1421290b0
// Scaleform::GFx::ResourceLib::ResourceSlot::Resolve   gfx_resource.cpp:155
namespace f4m_1421290c0 {
// Win32 (declared by hand: the build has no Windows SDK headers)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

// src: PC_PDB_2019 0x1421290c0 (Scaleform/GFx/GFx_Resource.cpp)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (Win32 Mutex: a critical section)
class Mutex
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }

        Mutex* pMutex;
    };

    CRITICAL_SECTION cs;
};

class Event
{
public:
    void SetEvent() throw();
};

template <class T, int SID> struct AllocatorGH {};

// src: Scaleform SDK (HashsetCachedEntry: chain link, cached hash, value)
template <class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

// src: Scaleform SDK (HashSetBase, reduced to the lookup this function uses)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    template <class K> C* GetAlt(const K& key)
    {
        SPInt index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

private:
    template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const throw();

    template <class K> SPInt findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }

    TableType* pTable;
};

namespace GFx {

class ResourceLibBase;

class Resource
{
public:
    virtual ~Resource();

    void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
    void SetOwnerResourceLib(ResourceLibBase* plib) { pLib = plib; }

    volatile long RefCount;
    ResourceLibBase* pLib;
};

class ResourceKey
{
public:
    typedef void* KeyHandle;

    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(KeyHandle hdata);
        virtual void Release(KeyHandle hdata);
        virtual const char* GetKeyType(KeyHandle hdata) const;
        virtual UPInt GetHashCode(KeyHandle hdata) const throw();
    };

    UPInt GetHashCode() const
    {
        return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0;
    }

    KeyInterface* pKeyInterface;
    KeyHandle hKeyData;
};

class ResourceLib;

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        enum NodeType { Node_Resource, Node_Slot };

        struct HashOp
        {
            UPInt operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        NodeType Type;
        union
        {
            Resource* pResource;
            void* pResolver;
        };
    };

    void* vtable;
    volatile long RefCount;
    ResourceLibBase* pStrongLib;
    Mutex ResourceLock;
    HashSetBase<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        enum ResolveState { Resolve_InProgress, Resolve_Success, Resolve_Fail };

        void Resolve(Resource* pres);

        void* vtable;
        volatile long RefCount;
        ResourceWeakLib* pLib;
        volatile ResolveState State;
        Resource* pResource;
        ResourceKey Key;
        void* ErrorMessage;
        Event ResolveComplete;
    };
};

void ResourceLib::ResourceSlot::Resolve(Resource* pres)
{
    Mutex::Locker lock(&pLib->ResourceLock);

    pres->AddRef();
    pResource = pres;
    State = Resolve_Success;

    ResourceWeakLib::ResourceNode* pnode = pLib->Resources.GetAlt(Key);
    pnode->pResource = pres;
    pnode->Type = ResourceWeakLib::ResourceNode::Node_Resource;
    pres->SetOwnerResourceLib((ResourceLibBase*)pLib);

    ResolveComplete.SetEvent();
}

}
}
}   // namespace f4m_1421290c0

// @f4 0x142129340
// Scaleform::GFx::ResourceWeakLib::UnpinResource   gfx_resource.cpp:420
namespace f4m_142129350 {
// EnterCriticalSection / LeaveCriticalSection import slots
extern "C" void(__stdcall* imp_EnterCriticalSection)(CRITICAL_SECTION*);
extern "C" void(__stdcall* imp_LeaveCriticalSection)(CRITICAL_SECTION*);

// Scaleform::GFx::ResourceWeakLib vftable (no symbol-map name)
extern const void* const DAT_142eb9dd0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the free slot (0x60) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    // stand-in: only the layout is reached here
    class RefCountImplCore
    {
    public:
        virtual void vf00();

        volatile int RefCount;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        ~Lock();
        void DoLock() { imp_EnterCriticalSection(&cs); }
        void Unlock() { imp_LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct EntryType
        {
            SPInt NextInChain;
            C Value;
        };

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
            EntryType Entries[1];
        };

        template <class K>
        __declspec(noalias) void RemoveAlt(const K& key) throw();

        template <class K>
        const C* Get(const K& key) const
        {
            const SPInt index = findIndex(key);
            if (index >= 0)
                return &pTable->Entries[index].Value;
            return 0;
        }

        template <class K>
        SPInt findIndex(const K& key) const
        {
            if (!pTable)
                return -1;
            const UPInt hashValue = HashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            const UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

    private:
        template <class K>
        __declspec(noalias) SPInt findIndexCore(const K& key, UPInt hashValue) const;
        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

    public:
        TableType* pTable;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class ResourceLib;
        class Resource;

        // stand-in: only the release notification (slot 1) is reached here
        class ResourceLibBase
        {
        public:
            virtual void vf00();
            virtual void RemoveResourceOnRelease(Resource* pres) throw();
        };

        class Resource
        {
        public:
            virtual ~Resource() throw();

            void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    if (pLib)
                    {
                        pLib->RemoveResourceOnRelease(this);
                        pLib = 0;
                    }
                    delete this;
                }
            }

            void Destroy()
            {
                if (pLib)
                {
                    pLib->RemoveResourceOnRelease(this);
                    pLib = 0;
                }
                delete this;
            }

            volatile long RefCount;
            ResourceLibBase* pLib;
        };


        // stand-in: only the virtual release (slot 8) is reached here
        class ResourceBinding
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void Release();
        };

        // stand-in: a cached-entry hash of resource keys to resources
        class ResourceHash
        {
        public:
            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                void Clear() { NextInChain = -2; }

                SPInt NextInChain;
                UPInt HashValue;
                void* Key;
                Resource* pResource;
            };

            struct TableType
            {
                UPInt EntryCount;
                UPInt SizeMask;
                Entry Entries[1];
            };

            class ConstIterator
            {
            public:
                ConstIterator() : pHash(0), Index(0) {}
                ConstIterator(const ResourceHash* phash, SPInt index) : pHash(phash), Index(index) {}

                bool IsEnd() const { return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask; }
                const Entry& operator*() const { return pHash->E(Index); }
                void operator++()
                {
                    if (Index <= (SPInt)pHash->pTable->SizeMask)
                    {
                        Index++;
                        while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                            Index++;
                    }
                }

                const ResourceHash* pHash;
                SPInt Index;
            };

            ~ResourceHash() { Clear(); }

            Entry& E(UPInt index) const { return pTable->Entries[index]; }

            ConstIterator Begin() const
            {
                if (pTable == 0)
                    return ConstIterator(0, 0);
                UPInt i = 0;
                while (i <= pTable->SizeMask && E(i).IsEmpty())
                    ++i;
                return ConstIterator(this, i);
            }

            void Clear()
            {
                if (pTable)
                {
                    for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
                    {
                        Entry* e = &E(i);
                        if (!e->IsEmpty())
                            e->Clear();
                    }
                    if (pTable)
                        Scaleform_Memory_pGlobalHeap->Free(pTable);
                    pTable = 0;
                }
            }

            TableType* pTable;
        };

        class ResourceLib;
    }



    namespace GFx
    {
        class ResourceLib : public RefCountImplCore
        {
        public:
            struct ResourcePtrHashFunc
            {
                UPInt operator()(const Resource* p) const { return (((UPInt)p) >> 6) ^ (UPInt)p; }
            };

            void* pWeakLib;
            HashSetBase<Resource*, ResourcePtrHashFunc, ResourcePtrHashFunc, AllocatorGH<Resource*, 2>, HashsetEntry<Resource*, ResourcePtrHashFunc> > PinSet;
        };

        class ResourceWeakLib : public RefCountImplCore
        {
        public:
            virtual void PinResource(Resource* pres);
            virtual void UnpinResource(Resource* pres);

            ResourceLib* pStrongLib;
            Lock ResourceLock;
            ResourceHash Resources;
            Ptr<ResourceBinding> pBinding;
        };

        // src: PC_PDB_2019 0x142129350
        void ResourceWeakLib::UnpinResource(Resource* pres)
        {
            Lock::Locker lock(&ResourceLock);
            if (pStrongLib)
            {
                Resource* p = pres;
                pStrongLib->PinSet.RemoveAlt(pres);
                if (_InterlockedDecrement(&p->RefCount) == 0)
                    pres->Destroy();
            }
        }
    }
}
}   // namespace f4m_142129350
