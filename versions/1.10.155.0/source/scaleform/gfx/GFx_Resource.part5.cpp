#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x142126550
// Scaleform::HashSet<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<Scal   sf_hash.h:933
namespace f4m_142126560 {
uint64_t ResourceNode_HashOp_op_call(void*, void*);
void Scaleform_HashSetBase_add(void*, void*, void*, uint64_t);

void Scaleform_HashSet_Add(void* apArg1, void* apArg2)
{
    uint64_t result;
    {
        int tmp;
        result = ResourceNode_HashOp_op_call(&tmp, apArg2);
    }
    return Scaleform_HashSetBase_add(apArg1, apArg1, apArg2, result);
}
}   // namespace f4m_142126560

// @f4 0x142126590
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:283
namespace f4m_1421265a0 {
uint64_t ResourceNode_HashOp_op_call(void*, void*, void*);
void Scaleform_HashSetBase_add(void*, void*, void*, uint64_t);

struct HashSetBase
{
    void Scaleform_HashSetBase_Add(void* pmemAddr, void* key);
};

void HashSetBase::Scaleform_HashSetBase_Add(void* pmemAddr, void* key)
{
    uint64_t hashValue;
    {
        int hashOp;
        hashValue = ResourceNode_HashOp_op_call(&hashOp, key, key);
    }
    return Scaleform_HashSetBase_add(this, pmemAddr, key, hashValue);
}
}   // namespace f4m_1421265a0

// @f4 0x142126cb0
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:700
namespace f4m_142126cc0 {
namespace Scaleform {
namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual void f0();
        virtual void f1();
        virtual void Release(void* data);
        virtual void f3();
        virtual void f4();
        virtual bool KeyEquals(void* data, const ResourceKey& key) const;
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class Resource {
public:
    virtual void f0();
    virtual ResourceKey* GetKey(ResourceKey* pkey);

    char pad[0x20];
    ResourceKey::KeyInterface* pKeyInterface;
    void* hKeyData;
};

namespace ResourceWeakLib {

struct ResourceNode {
    unsigned int keyType;
    unsigned int pad;
    Resource* pResource;

    bool operator==(const ResourceKey& key) const
    {
        bool result = false;
        if (keyType == 0)
        {
            ResourceKey resourceKey;
            ResourceKey* pkey = pResource->GetKey(&resourceKey);
            result = (pkey->pKeyInterface && key.pKeyInterface)
                ? pkey->pKeyInterface->KeyEquals(pkey->hKeyData, key) : false;
            if (resourceKey.pKeyInterface)
                resourceKey.pKeyInterface->Release(resourceKey.hKeyData);
        }
        else
        {
            bool r = (pResource->pKeyInterface && key.pKeyInterface)
                ? pResource->pKeyInterface->KeyEquals(pResource->hKeyData, key) : false;
            result = r;
        }
        return result;
    }

    struct HashOp {
    };
};

} // namespace ResourceWeakLib
} // namespace GFx

template <class T, int SID>
struct AllocatorGH {
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    TableType* pTable;

    const Entry& E(unsigned __int64 index) const
    {
        return ((const Entry*)(pTable + 1))[index];
    }

private:
    // src: PC_PDB_2019 0x142126cc0
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(
    const K& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const Entry* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;

    while (1)
    {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;

        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;

        e = &E(index);
    }
    return -1;
}

} // namespace Scaleform

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp HashOp;
typedef Scaleform::HashsetCachedEntry<ResourceNode, HashOp> Entry;
typedef Scaleform::AllocatorGH<ResourceNode, 2> TableAllocator;
typedef Scaleform::HashSetBase<ResourceNode, HashOp, HashOp, TableAllocator, Entry> Table;

// src: PC_PDB_2019 0x142126cc0
template __int64 Table::findIndexCore<Scaleform::GFx::ResourceKey>(
    const Scaleform::GFx::ResourceKey&, unsigned __int64) const;
}   // namespace f4m_142126cc0

// @f4 0x142126ff0
// Scaleform::GFx::ResourceFileInfo::ResourceFileInfo   gfx_resource.cpp:509
namespace f4m_142127000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142eb9d80[];
void Scaleform_String_ctor(void*, void*);

void* GFx_ResourceFileInfo_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142eb9d80;
    Scaleform_String_ctor(&apArg1->m20, &apArg2->m20);
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_142127000

// @f4 0x142127040
// Scaleform::GFx::ResourceFileInfo::ResourceFileInfo   gfx_resource.cpp:503
namespace f4m_142127050 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142eb9d80[];
void Scaleform_String_ctor_2(void*);

void* GFx_ResourceFileInfo_ctor_2(Object* apArg1)
{
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142eb9d80;
    Scaleform_String_ctor_2(&apArg1->m20);
    apArg1->m10 = 1;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_142127050

// @f4 0x142127080
// Scaleform::GFx::ResourceKey::ResourceKey   gfx_resource.cpp:535
namespace f4m_142127090 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* GFx_ResourceKey_ctor(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2->m8);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142127090

// @f4 0x1421270c0
// Scaleform::GFx::ResourceKey::ResourceKey   gfx_resource.cpp:527
namespace f4m_1421270d0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*, void*);
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* GFx_ResourceKey_ctor_2(Object2* apArg1, Object* apArg2, void* apArg3)
{
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg3, apArg3);
    }
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421270d0

// @f4 0x142127120
// Scaleform::GFx::ResourceLib::ResourceLib   gfx_resource.cpp:77
namespace f4m_142127130 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x142127130 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eb9dc8[];
uint8_t* GFx_ResourceWeakLib_ctor(uint8_t*, uint8_t*);

struct Vol142127130_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol142127130_18_uint64_t
{
    uint8_t pad0[0x18];
    uint64_t volatile f;
};

struct Vol142127130_20_uint8_t
{
    uint8_t pad0[0x20];
    uint8_t volatile f;
};

uint64_t GFx_ResourceLib_ctor(uint8_t* a0, uint8_t a1)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint8_t* r4;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol142127130_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eb9dc8;
    ((Vol142127130_18_uint64_t*)(a0))->f = (uint64_t)0;
    ((Vol142127130_20_uint8_t*)(a0))->f = a1;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x50, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        r4 = GFx_ResourceWeakLib_ctor((uint8_t*)r2, a0);
        *(uint64_t*)(a0 + 0x10) = (uint64_t)r4;
        return (uint64_t)a0;
    } else {
        *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
        return (uint64_t)a0;
    }
}
}   // namespace f4m_142127130

// @f4 0x142127290
// Scaleform::GFx::ResourceWeakLib::ResourceWeakLib   gfx_resource.cpp:254
namespace f4m_1421272a0 {
// src: PC_PDB_2019 0x1421272a0 (Scaleform/GFx/GFx_Resource.cpp)

// Scaleform::GFx::ResourceWeakLib's virtual function table (no name in the shared map).
extern const void* const DAT_142eb9dd0[];
// The name of the image heap: "_ResourceLib_Images".
extern const char DAT_142eb9df0[];

namespace Scaleform {

typedef size_t UPInt;

// src: Scaleform (Lock)
class Lock
{
public:
    Lock(unsigned spinCount = 0);

    void* cs[5];
};

// src: Scaleform (MemoryHeap, reduced to the virtual functions used here)
class MemoryHeap
{
public:
    enum HeapFlags
    {
        Heap_FixedGranularity = 0x4,
        Heap_UserDebug = 0x1000
    };

    struct HeapDesc
    {
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                 UPInt reserve = 0, UPInt threshold = ~UPInt(0), UPInt limit = 0,
                 UPInt heapId = 0, UPInt arena = 0)
        {
            Arena = arena;
            Flags = flags;
            MinAlign = minAlign;
            Granularity = granularity;
            Reserve = reserve;
            Threshold = threshold;
            Limit = limit;
            HeapId = heapId;
        }

        unsigned Flags;
        UPInt    MinAlign;
        UPInt    Granularity;
        UPInt    Reserve;
        UPInt    Threshold;
        UPInt    Limit;
        UPInt    HeapId;
        UPInt    Arena;
    };

    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

// src: Scaleform (HeapId)
enum HeapId
{
    HeapId_Images = 5
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

// src: Scaleform (Ptr<C>, reduced)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}

    // Takes over the reference the object comes with.
    const Ptr<C>& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }

    C* pObject;
};

// src: Scaleform (RefCountImplCore)
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile int RefCount;      // 08
};

namespace GFx {

class ResourceWeakLib;

// src: PC_PDB_2019 (Scaleform::GFx::ResourceLib)
class ResourceLib : public RefCountImplCore
{
public:
    bool IsDebugHeap() const { return DebugFlag; }

    ResourceWeakLib* pWeakLib;  // 10
    void* PinSet;               // 18
    bool DebugFlag;             // 20
};

// src: PC_PDB_2019 (Scaleform::GFx::ResourceLibBase)
class __declspec(novtable) ResourceLibBase : public RefCountImplCore
{
public:
    // The derived library passes its own vtable.
    ResourceLibBase(const void* const* apVtable) { *reinterpret_cast<const void* const**>(this) = apVtable; }
};

// src: PC_PDB_2019 (HashSet: a single table pointer)
class ResourceNodeHashSet
{
public:
    ResourceNodeHashSet() : pTable(0) {}

    void* pTable;
};

// src: PC_PDB_2019 (Scaleform::GFx::ResourceWeakLib)
class __declspec(novtable) ResourceWeakLib : public ResourceLibBase
{
public:
    ResourceWeakLib(ResourceLib* pstrongLib) throw();

    ResourceLib* pStrongLib;            // 10
    Lock ResourceLock;                  // 18
    ResourceNodeHashSet Resources;      // 40
    Ptr<MemoryHeap> pImageHeap;         // 48
};

ResourceWeakLib::ResourceWeakLib(ResourceLib* pstrongLib) throw()
    : ResourceLibBase(DAT_142eb9dd0)
{
    pStrongLib = pstrongLib;

    unsigned flags = (pstrongLib && pstrongLib->IsDebugHeap()) ? MemoryHeap::Heap_UserDebug : 0;
    MemoryHeap::HeapDesc desc(flags | MemoryHeap::Heap_FixedGranularity, 64, 4096);
    desc.HeapId = HeapId_Images;
    pImageHeap = *Scaleform_Memory_pGlobalHeap->CreateHeap(DAT_142eb9df0, desc);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421272a0

// @f4 0x1421275d0
// Scaleform::GFx::ResourceFileInfo::~ResourceFileInfo
namespace f4m_1421275e0 {
struct RefCountedBlock_1421275e0
{
    uint64_t unk00;
    long refCount;
};

struct Owner_1421275e0
{
    uint8_t unk00[0x20];
    uintptr_t block;
};

struct Object_1421275e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object_1421275e0* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImplCore_dtor(Owner_1421275e0* owner);

void GFx_ResourceFileInfo_dtor(Owner_1421275e0* owner)
{
    RefCountedBlock_1421275e0* block = (RefCountedBlock_1421275e0*)(owner->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    Scaleform_RefCountNTSImplCore_dtor(owner);
}
}   // namespace f4m_1421275e0

// @f4 0x142127610
// Scaleform::GFx::ResourceLib::~ResourceLib   gfx_resource.cpp:82
namespace f4m_142127620 {
struct Object_1421275e0;

class Manager_142127620
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object_1421275e0* Scaleform_Memory_pGlobalHeap;

struct TableEntry_142127620
{
    int64_t key;            
    uint64_t unk08;         
};

struct Table_142127620
{
    uint64_t unk00;                      
    uint64_t lastIndex;                  
    TableEntry_142127620 entries[1];     
};

struct TableRef_142127620
{
    Table_142127620* table;              

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry_142127620* entries = table->entries;
                if (entries[index].key != -2)
                    entries[index].key = -2;
            }
            if (table)
                ((Manager_142127620*)(*reinterpret_cast<void**>(&Scaleform_Memory_pGlobalHeap)))->unk60(table);
            table = 0;
        }
    }
};

struct Object_142127620
{
    const void* vtable;                  
    uint64_t unk08;                      
    void* member10;                      
    TableRef_142127620 tableRef;         
};

extern const char DAT_142eb9dc8;

void GFx_ResourceWeakLib_UnpinAll(void* member);
void Scaleform_RefCountImpl_Release(void* member);
void Scaleform_RefCountImplCore_dtor(void* object);

void GFx_ResourceLib_dtor(Object_142127620* object)
{
    object->vtable = &DAT_142eb9dc8;

    if (object->member10)
    {
        GFx_ResourceWeakLib_UnpinAll(object->member10);
        Scaleform_RefCountImpl_Release(object->member10);
    }

    object->tableRef.Clear();

    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace f4m_142127620

// @f4 0x1421276b0
// Scaleform::GFx::ResourceLib::ResourceSlot::~ResourceSlot   gfx_resource.cpp:101
namespace f4m_1421276c0 {
// Scaleform::GFx::ResourceLib::ResourceSlot's virtual table (it has no name in the shared symbol map)
extern const void* const DAT_142eb9dc0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // Scaleform's typed atomic operations (SF_Atomic.h): the raw 4-byte operation behind them
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* p, T val)
        {
            return _InterlockedExchangeAdd(p, val);
        }
    };

    template <int Size>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
    {
    };

    // Q14: the value goes to the raw type and back through a union, as the SDK does it; this spelling of the
    // string data's reference drop is what gives the game's choice of the saved registers
    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(C)> Ops;
        typedef typename Ops::T T;
        typedef volatile T* PT;

        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // Stand-in for Scaleform::MemoryHeap: only the free slot (0x60) is reached here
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
    // Q14: the virtual table pointer is a plain first member, so that ResourceSlot's destructor below can store the
    // table itself; the destructor of the base is called by its address (no name in the shared symbol map)
    class RefCountImplCore
    {
    public:
        void Scaleform_RefCountImplCore_dtor();

        const void* const* vfptr;
        volatile int RefCount;
    };

    class RefCountVImpl
    {
    public:
        // RefCountVImpl::Release (called by its address: no name in the shared symbol map)
        void Scaleform_RefCountImpl_Release();

        const void* const* vfptr;
        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            void Unlock() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    class String
    {
    public:
        // Q14: the reference count drops through the typed atomic helper; the result tells whether it reached zero
        struct DataDesc
        {
            bool Release()
            {
                return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
            }

            UPInt Size;
            volatile unsigned long RefCount;
        };

        // The two low bits of the data pointer carry the heap type
        DataDesc* GetData() const { return (DataDesc*)(pData & ~(UPInt)3); }

        UPInt pData;
    };

    // Stand-in for Scaleform::Event: only its destructor is reached here (called by its address)
    class Event
    {
    public:
        void Scaleform_Event_dtor();
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        template <class K>
        void RemoveAlt(const K& key);

        void* pTable;
    };

    namespace GFx
    {
        class Resource;

        // Stand-in for the library base of a resource: only the release notification (slot 1) is reached here
        class ResourceLibBase
        {
        public:
            virtual void vf00();
            virtual void RemoveResourceOnRelease(Resource* pres);
        };

        class Resource
        {
        public:
            virtual ~Resource();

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

            volatile long RefCount;
            ResourceLibBase* pLib;
        };

        class ResourceKey
        {
        public:
            typedef void* KeyHandle;

            // Stand-in for the key's interface: only the handle release (slot 2) is reached here
            class KeyInterface
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void Release(KeyHandle hdata);
            };

            KeyInterface* pKeyInterface;
            KeyHandle hKeyData;
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        public:
            struct ResourceNode
            {
                struct HashOp
                {
                };
            };

            void* pStrongLib;
            Lock ResourceLock;
            HashSetBase<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
        };

        class ResourceLib
        {
        public:
            enum ResolveState
            {
                RS_Unbound,
                RS_Waiting,
                RS_Available,
                RS_Error
            };

            class ResourceSlot : public RefCountImplCore
            {
            public:
                ~ResourceSlot();

                Ptr<ResourceWeakLib> pLib;
                volatile ResolveState State;
                Resource* volatile pResource;
                ResourceKey Key;
                String ErrorMessage;
                Event ResolveComplete;
            };
        };

        // src: PC_PDB_2019 0x1421276c0
        // Drops the slot's resource or its table entry under the library's lock, then destroys the members in
        // reverse order (event, error message, key, library pointer) and the base.
        ResourceLib::ResourceSlot::~ResourceSlot()
        {
            // Q14: a virtual destructor begins by storing its own virtual table; the table has no name in the
            // shared symbol map, so the destructor is declared without the compiler's own store and writes it itself
            vfptr = DAT_142eb9dc0;

            {
                Lock::Locker lock(&pLib->ResourceLock);

                if (State == RS_Unbound)
                {
                    pLib->Resources.RemoveAlt(Key);
                }
                else if (pResource)
                {
                    pResource->Release();
                }

                lock.Unlock();
            }

            ResolveComplete.Scaleform_Event_dtor();

            String::DataDesc* pdesc = ErrorMessage.GetData();
            if (pdesc->Release())
                Scaleform_Memory_pGlobalHeap->Free(pdesc);

            if (Key.pKeyInterface)
                Key.pKeyInterface->Release(Key.hKeyData);

            if (pLib.pObject)
                pLib.pObject->Scaleform_RefCountImpl_Release();

            RefCountImplCore::Scaleform_RefCountImplCore_dtor();
        }
    }
}
}   // namespace f4m_1421276c0

// @f4 0x142127970
// Scaleform::GFx::ResourceKey::operator=   gfx_resource.cpp:544
namespace f4m_142127980 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};


void* GFx_ResourceKey_op_assign(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2->m8);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2(apArg1->m8);
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_142127980

// @f4 0x142127a90
// Scaleform::GFx::ResourceWeakLib::ResourceNode::operator==   gfx_resource.h:825
namespace f4m_142127aa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    Object2* m8;
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(void*);
    uint8_t pad8[0x20];
    Object7* m28;
    void* m30;
};

struct Object3
{
    Object5* m0;
    void* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual bool vf5(void*, void*);
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual bool vf5(void*, void*);
};

struct StackObj20
{
    Object6* m0;
    void* m8;
};

bool ResourceWeakLib_ResourceNode_op_equals(Object* node, Object4* key)
{
    if (node->m0 == 0)
    {
        StackObj20 tmp;
        Object3* r = (Object3*)node->m8->vf1(&tmp);
        bool result;
        if (r->m0 != 0 && key->m0 != 0)
            result = r->m0->vf5(r->m8, key);
        else
            result = false;
        if (tmp.m0 != 0)
            tmp.m0->vf2(tmp.m8);
        return result;
    }
    else
    {
        Object7* res = node->m8->m28;
        if (res != 0 && key->m0 != 0)
            return res->vf5(node->m8->m30, key);
        return false;
    }
}
}   // namespace f4m_142127aa0

// @f4 0x142127e90
// Scaleform::Ptr<Scaleform::GFx::Resource>::`scalar deleting destructor'
namespace f4m_142127ea0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
    uint8_t padc[0x4];
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*);
};


void op_delete(Object*);

Object* Scaleform_Ptr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            if (value->m10 != 0)
            {
                value->m10->vf1(value);
                value->m10 = 0;
            }
            value->vf0(1);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127ea0

// @f4 0x142128040
// Scaleform::GFx::ResourceFileInfo::`scalar deleting destructor'
namespace f4m_142128050 {
struct Object_1421275e0;
struct Owner_1421275e0;

struct Allocator_142128050
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* block);
};

extern Object_1421275e0* Scaleform_Memory_pGlobalHeap;

struct Object_142128050
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};
void Scaleform_RefCountNTSImplCore_dtor(Owner_1421275e0*);

Object_142128050* GFx_ResourceFileInfo_scalar_deleting_destructor(Object_142128050* object, int flags)
{
    uint32_t* refCount = (uint32_t*)(object->unk20 & ~(uint64_t)3);
    if (_InterlockedDecrement((long*)(refCount + 2)) == 0)
        (*reinterpret_cast<Allocator_142128050**>(&Scaleform_Memory_pGlobalHeap))->Free(refCount);

    Scaleform_RefCountNTSImplCore_dtor(reinterpret_cast<Owner_1421275e0*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator_142128050**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace f4m_142128050

// @f4 0x1421280a0
// Scaleform::GFx::ResourceLib::`scalar deleting destructor'
namespace f4m_1421280b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_ResourceLib_dtor(void*, int);

void* GFx_ResourceLib_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_ResourceLib_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421280b0

// @f4 0x1421280e0
// Scaleform::GFx::ResourceLibBase::`scalar deleting destructor'
namespace f4m_1421280f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* GFx_ResourceLibBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421280f0

// @f4 0x142128120
// Scaleform::GFx::ResourceLib::ResourceSlot::`scalar deleting destructor'
namespace f4m_142128130 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void ResourceLib_ResourceSlot_dtor(void*, int);

void* ResourceLib_ResourceSlot_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ResourceLib_ResourceSlot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142128130

// @f4 0x142128160
// Scaleform::GFx::ResourceWeakLib::`scalar deleting destructor'
namespace f4m_142128170 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_ResourceWeakLib_dtor(void*, int);

void* GFx_ResourceWeakLib_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_ResourceWeakLib_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142128170

// @f4 0x1421281a0
// Scaleform::GFx::Resource::AddRef   gfx_resource.cpp:30
namespace f4m_1421281b0 {
struct RefCounted_1421281b0 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

int GFx_Resource_AddRef(RefCounted_1421281b0* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}
}   // namespace f4m_1421281b0

// @f4 0x1421281b0
// Scaleform::GFx::Resource::AddRef_NotZero   gfx_resource.cpp:56
namespace f4m_1421281c0 {
// src: PC_PDB_2019 0x1421281c0

namespace Scaleform
{
template <class Item>
class AtomicInt
{
public:
    volatile Item Value;
};

namespace GFx
{
class ResourceLibBase;

// A GFx resource: the reference count and the library that owns it.
class Resource
{
public:
    virtual void V0();
    virtual void V1();

    AtomicInt<long> RefCount;   // +0x08
    ResourceLibBase* pLib;      // +0x10

    bool AddRef_NotZero();
};
}
}

bool Scaleform::GFx::Resource::AddRef_NotZero()
{
    for (;;)
    {
        long oldValue = RefCount.Value;
        if (oldValue == 0)
            return false;
        if (_InterlockedCompareExchange(&RefCount.Value, oldValue + 1, oldValue) == oldValue)
            return true;
    }
}
}   // namespace f4m_1421281c0

// @f4 0x142128260
// Scaleform::GFx::ResourceWeakLib::BindResourceKey   gfx_resource.cpp:313
namespace f4m_142128270 {
struct WL { CRITICAL_SECTION* p; };

struct Pending_142128270 { uint32_t state; uint32_t unk04; void* object; };
struct SharedObject_142128270 { uint64_t unk00; long refCount; };
struct Entry_142128270 { uint32_t state; uint32_t unk04; SharedObject_142128270* object; uint64_t unk10; uint64_t unk18; };
struct Table_142128270 { uint64_t unk00; uint64_t mask; uint64_t unk10; uint64_t unk18; Entry_142128270 entries[1]; };
struct QueryObject_142128270 { virtual uint64_t unk00()=0; virtual uint64_t unk08()=0; virtual uint64_t unk10()=0; virtual uint64_t unk18()=0; virtual uint64_t computeHash(void* value)=0; };
struct Key_142128270 { QueryObject_142128270* object; void* value; };
struct Result_142128270 { uint32_t code; uint32_t unk04; void* object; };
struct Allocator_142128270 { virtual void unk00()=0; virtual void unk08()=0; virtual void unk10()=0; virtual void unk18()=0; virtual void unk20()=0; virtual void unk28()=0; virtual void unk30()=0; virtual void unk38()=0; virtual void unk40()=0; virtual void unk48()=0; virtual void* allocate(uint32_t size, uint32_t flags)=0; };
struct Cache_142128270 { uint64_t unk00; uint64_t unk08; uint64_t unk10; CRITICAL_SECTION section; Table_142128270* table; };
struct WorkItem_142128270 { void* unk00; };

extern Allocator_142128270* Scaleform_Memory_pGlobalHeap;
int64_t Scaleform_HashSetBase_findIndexCore_2(Table_142128270** table, Key_142128270* key, uint64_t mask);
void Scaleform_HashSetBase_RemoveAlt_2(Table_142128270** table, Key_142128270* key);
SharedObject_142128270* ResourceLib_ResourceSlot_ctor(void* memory, Cache_142128270* cache, Key_142128270* key);
void* ResourceNode_HashOp_op_call(WorkItem_142128270* work, Pending_142128270* pending);
void Scaleform_HashSetBase_add(Table_142128270** table, Table_142128270** tableAgain, Pending_142128270* pending, void* item);
void Scaleform_RefCountImpl_AddRef(SharedObject_142128270* object);

int GFx_ResourceWeakLib_BindResourceKey(Cache_142128270* cache, Result_142128270* out, Key_142128270* key)
{
    WL _sec = { &cache->section };
    EnterCriticalSection(_sec.p);
    Table_142128270** _res = &cache->table;
    int status;
    if (*_res != 0)
    {
        uint64_t hash = (uint64_t)(uintptr_t)key->object;
        if (hash != 0) hash = ((QueryObject_142128270*)(uintptr_t)hash)->computeHash(key->value);
        int64_t index = Scaleform_HashSetBase_findIndexCore_2(_res, key, hash & (*_res)->mask);
        if (index >= 0)
        {
            Entry_142128270* entry = &(*_res)->entries[index];
            if (entry != 0)
            {
                if (entry->state == 0)
                {
                    SharedObject_142128270* object = entry->object;
                    long refs = object->refCount;
                    while (refs != 0)
                    {
                        if (_InterlockedCompareExchange(&object->refCount, refs + 1, refs) == refs)
                        {
                            out->object = entry->object;
                            status = 1;
                            out->code = status;
                            goto finish;
                        }
                        refs = object->refCount;
                    }
                    Scaleform_HashSetBase_RemoveAlt_2(_res, key);
                }
                else
                {
                    SharedObject_142128270* object = entry->object;
                    out->code = 2;
                    out->object = object;
                    Scaleform_RefCountImpl_AddRef(object);
                    status = out->code;
                    goto finish;
                }
            }
        }
    }

    void* memory = Scaleform_Memory_pGlobalHeap->allocate(0x98, 0);
    if (memory != 0)
    {
        SharedObject_142128270* created = ResourceLib_ResourceSlot_ctor(memory, cache, key);
        if (created != 0)
        {
            Pending_142128270 pending;
            WorkItem_142128270 work;
            status = 1;
            pending.state = status;
            pending.object = created;
            void* item = ResourceNode_HashOp_op_call(&work, &pending);
            Scaleform_HashSetBase_add(_res, _res, &pending, item);
            status = 3;
            out->object = created;
            out->code = status;
            goto finish;
        }
    }
    status = 4;

finish:
    LeaveCriticalSection(_sec.p);
    return status;
}
}   // namespace f4m_142128270

// @f4 0x1421285f0
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::Resource> >::Destruct   sf_allocator.h:359
namespace f4m_142128600 {
namespace Scaleform {

namespace GFx {

    class Resource;

    class ResourceWeakLib {
    public:
        virtual ~ResourceWeakLib();
        virtual void RemoveResource(Resource* pres);
    };

    class Resource {
    public:
        virtual ~Resource();

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0) {
                if (pLib) {
                    pLib->RemoveResource(this);
                    pLib = 0;
                }
                delete this;
            }
        }

        long RefCount;
        ResourceWeakLib* pLib;
    };

}  // namespace GFx

template <class C>
class Ptr {
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov {
    static void Destruct(T* p);
};

// src: PC_PDB_2019 0x142128600
template <>
void ConstructorMov<Ptr<GFx::Resource> >::Destruct(Ptr<GFx::Resource>* p)
{
    p->~Ptr();
}

}  // namespace Scaleform
}   // namespace f4m_142128600

// @f4 0x142128640
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::Resource> >::DestructArray   sf_allocator.h:365
namespace f4m_142128650 {
// src: PC_PDB_2019 0x142128650
// Scaleform ConstructorMov<Ptr<GFx::Resource>>::DestructArray: drops count resource references, last first; a resource
// whose count reaches zero is removed from its library and deleted.

namespace Scaleform
{
namespace GFx
{
class Resource;

class ResourceLib
{
public:
    virtual void v00();
    virtual void RemoveResource(Resource* pres);
};

class Resource
{
public:
    virtual ~Resource();

    void Release()
    {
        if (_InterlockedDecrement(&RefCount) == 0)
        {
            if (pLib)
            {
                pLib->RemoveResource(this);
                pLib = 0;
            }
            delete this;
        }
    }

    volatile long RefCount;
    ResourceLib* pLib;
};
}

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

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<Ptr<GFx::Resource>>::DestructArray(Ptr<GFx::Resource>* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Ptr();
}
}
}   // namespace f4m_142128650

// @f4 0x142128850
// Scaleform::GFx::ResourceLib::ResourceSlot::GetError   gfx_resource.cpp:141
namespace f4m_142128860 {
struct UnkObject_142128860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

uint64_t ResourceLib_ResourceSlot_GetError(UnkObject_142128860* obj)
{
    return (obj->unk38 & ~(uint64_t)3) + 0xc;
}
}   // namespace f4m_142128860

// @f4 0x142128860
// Scaleform::GFx::ResourceFileInfo::GetHashCode   gfx_resource.cpp:515
namespace f4m_142128870 {
extern uint64_t Scaleform_String_BernsteinHashFunction(uint64_t, uint64_t, uint64_t);

uint64_t GFx_ResourceFileInfo_GetHashCode(int64_t argument1)
{
  uint64_t value1;
  uint64_t *value2;

  value2 = (uint64_t *)(*(uint64_t *)(argument1 + 0x20) & 0xfffffffffffffffc);
  value1 = Scaleform_String_BernsteinHashFunction((uint64_t)((int64_t)value2 + 0xc), (uint64_t)(*value2 & 0x7fffffffffffffff), (uint64_t)(0x1505));
  return value1 ^ (int64_t)*(int *)(argument1 + 0x10);
}
}   // namespace f4m_142128870

// @f4 0x142128bc0
// Scaleform::GFx::ResourceWeakLib::IsPinned   gfx_resource.cpp:394
namespace f4m_142128bd0 {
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
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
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
class Lock : public Mutex
{
};
template <class C, int SID> struct AllocatorGH {};
template <class C, class HashF>
class HashsetEntry
{
public:
    SPInt NextInChain;
    C Value;
};
// src: Scaleform GFx SDK (Kernel/SF_Hash.h)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    template <class K> C* Get(const K& key)
    {
        TableType* table = pTable;
        SPInt index = findIndex(key);
        if (index >= 0)
            return &((Entry*)(table + 1))[index].Value;
        return 0;
    }
private:
    // findIndexCore only reads the table and the key
    template <class K> __declspec(noalias) SPInt findIndexCore(const K& key, UPInt hashValue) const throw();
    template <class K> SPInt findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        UPInt hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }
    TableType* pTable;
};
namespace GFx {
class ResourceLibBase;
class Resource;
// src: Scaleform GFx SDK (GFx/GFx_Resource.h)
class ResourceLib
{
public:
    struct ResourcePtrHashFunc
    {
        UPInt operator()(const Resource* ptr) const { return (((UPInt)ptr) >> 6) ^ (UPInt)ptr; }
    };
    typedef HashSetBase<Resource*, ResourcePtrHashFunc, ResourcePtrHashFunc, AllocatorGH<Resource*, 2>,
                        HashsetEntry<Resource*, ResourcePtrHashFunc> > PinSetType;
    void* vtable;
    volatile long RefCount;
    void* pWeakLib;
    PinSetType PinSet;   // 18
};
// src: PC_PDB_2019 0x142128bd0 (Scaleform/GFx/GFx_Resource.cpp)
class ResourceWeakLib
{
public:
    bool IsPinned(Resource* pres);
    void* vtable;
    volatile long RefCount;
    ResourceLib* pStrongLib;   // 10
    Lock ResourceLock;         // 18
};
// src: PC_PDB_2019 0x142128bd0
bool ResourceWeakLib::IsPinned(Resource* pres)
{
    Lock::Locker lock(&ResourceLock);
    if (pStrongLib && pStrongLib->PinSet.Get(pres))
        return true;
    return false;
}
}
}
}   // namespace f4m_142128bd0

// @f4 0x142128c50
// Scaleform::GFx::ResourceLib::ResourceSlot::IsResolved   gfx_resource.cpp:147
namespace f4m_142128c60 {
// src: PC_PDB_2019 0x142128c60
namespace Scaleform
{
namespace GFx
{

class ResourceWeakLib;

// Owner lock guarding a slot's state; the critical section sits at +0x18 of the weak library.
class SlotLock
{
public:
    class Locker
    {
    public:
        explicit Locker(SlotLock* pLock) : m_pLock(pLock)
        {
            EnterCriticalSection(&m_pLock->m_CriticalSection);
        }
        ~Locker()
        {
            LeaveCriticalSection(&m_pLock->m_CriticalSection);
        }

    private:
        SlotLock* m_pLock;
    };

    CRITICAL_SECTION m_CriticalSection;      // 0x00
};

class ResourceWeakLib
{
public:
    uint8_t unk00[0x18];
    SlotLock OwnerLock;                      // 0x18
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        enum ResolveState
        {
            Resolved_Unresolved = 0,
            Resolved_Resolving,
            Resolved_Resolved
        };

        bool IsResolved() const;

        uint8_t unk00[0x10];
        ResourceWeakLib* pLib;               // 0x10
        volatile ResolveState State;         // 0x18
    };
};

} // namespace GFx
} // namespace Scaleform

bool Scaleform::GFx::ResourceLib::ResourceSlot::IsResolved() const
{
    SlotLock::Locker locker(&pLib->OwnerLock);
    return State != Resolved_Unresolved;
}
}   // namespace f4m_142128c60

// @f4 0x142128d50
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::Resource>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>,2>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_142128d60 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
_InterlockedExchangeAdd((long *)(value1), 1);
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_142128d60

// @f4 0x142128db0
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::Resource>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142128dc0 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
_InterlockedExchangeAdd((long *)(value1), 1);
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace f4m_142128dc0

// @f4 0x142128e10
// Scaleform::GFx::Resource::Release   gfx_resource.cpp:37
namespace f4m_142128e20 {
struct RefCounted_142128e20
{
    virtual void unk00(int flags);
    virtual void unk08(RefCounted_142128e20* self);

    long refCount;                          
    uint32_t unk0c;                         
    RefCounted_142128e20* linked;           
};

void GFx_Resource_Release(RefCounted_142128e20* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        RefCounted_142128e20* linked = object->linked;
        if (linked)
        {
            linked->unk08(object);
            object->linked = 0;
        }
        object->unk00(1);
    }
}
}   // namespace f4m_142128e20

// @f4 0x142129010
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::Resource>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_142129020 {
namespace Scaleform {

template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { class Resource; }

template<class T> class Ptr { public: T* pObject; };

template<class T> struct ConstructorMov
{
    static void DestructArray(T* p, size_t count);
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x142129020
template<>
void ArrayDataBase<Ptr<GFx::Resource>, AllocatorGH<Ptr<GFx::Resource>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        ConstructorMov<Ptr<GFx::Resource> >::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_142129020

// @f4 0x1421293d0
// Scaleform::GFx::ResourceLib::BindHandle::WaitForResolve   gfx_resource.cpp:207
namespace f4m_1421293e0 {
void Scaleform_Event_Wait(void*, int);
extern "C" void Scaleform_RefCountImpl_Release(void* slot);

namespace Scaleform
{
namespace GFx
{
struct Resource
{
    uint8_t pad0[0x8];
    long RefCount;

    void AddRef()
    {
        _InterlockedExchangeAdd(&RefCount, 1);
    }
};

struct ResourceSlot
{
    uint8_t pad0[0x8];
    long RefCount;
    uint8_t pad1[0x14];
    Resource* volatile pResource;
    uint8_t pad2[0x18];
    uint8_t Event[0x10];
};

namespace ResourceLib
{
class BindHandle
{
public:
    Resource* ResourceLib_BindHandle_WaitForResolve();

private:
    int State;
    union
    {
        Resource* volatile pResource;
        ResourceSlot* volatile pSlot;
    };
};

Resource* BindHandle::ResourceLib_BindHandle_WaitForResolve()
{
    if (State == 1)
    {
        pResource->AddRef();
        return pResource;
    }
    if (State == 4)
        return 0;

    ResourceSlot* slot = pSlot;
    Scaleform_Event_Wait(&slot->Event, -1);

    if (slot->pResource)
        slot->pResource->AddRef();

    Resource* resolved = slot->pResource;
    if (resolved)
    {
        State = 1;
        pResource = resolved;
        resolved->AddRef();
        Scaleform_RefCountImpl_Release(slot);
        return resolved;
    }

    State = 4;
    return 0;
}
}
}
}
}   // namespace f4m_1421293e0

// @f4 0x142129480
// Scaleform::GFx::ResourceLib::ResourceSlot::WaitForResolve   gfx_resource.cpp:115
namespace f4m_142129490 {
namespace Scaleform {
class Event { public: bool Wait(unsigned delay); };
namespace GFx {
class Resource {
public:
    virtual ~Resource();
    void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
    volatile long RefCount;   // 08
};
class ResourceLib {
public:
    class ResourceSlot {
    public:
        Resource* WaitForResolve();
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        Resource* volatile pResource;   // 20
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        Event ResolveComplete; // 40
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x142129490
Resource* ResourceLib::ResourceSlot::WaitForResolve() {
    ResolveComplete.Wait(0xffffffff);
    if (pResource)
        pResource->AddRef();
    return pResource;
}
}   // namespace f4m_142129490
