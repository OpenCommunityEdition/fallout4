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

// @f4 0x1421265e0
// Scaleform::HashSetBase<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>   sf_hash.h:355
namespace f4m_1421265f0 {
class Resource;

struct Entry_1421265f0
{
    int64_t nextInChain;            // 0x00
    Resource* value;                // 0x08
};

struct TableType_1421265f0
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_1421265f0 entries[1];     // 0x10
};

// Scaleform HashSetBase<Resource*, ResourcePtrHashFunc, ...>
class Set_1421265f0
{
public:
    int64_t Scaleform_HashSetBase_findIndexCore(Resource* const& key, uint64_t hashValue) const;     // findIndexCore
    Resource** Scaleform_HashSetBase_Get(Resource* const& key);                            // Get

    TableType_1421265f0* pTable;
};

// src: PC_PDB_2019 0x1421265f0
Resource** Set_1421265f0::Scaleform_HashSetBase_Get(Resource* const& key)
{
    TableType_1421265f0* table = pTable;
    if (table)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore(key, (((uint64_t)key >> 6) ^ (uint64_t)key) & table->sizeMask);
        if (index >= 0)
            return &table->entries[index].value;
    }
    return 0;
}
}   // namespace f4m_1421265f0

// @f4 0x142126620
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:355
namespace f4m_142126630 {
namespace Scaleform
{
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

class Resource;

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

        Entry& E(UPInt index) { return reinterpret_cast<Entry*>(this + 1)[index]; }
    };

    template <class K>
    C* Get(const K& key);

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;

    template <class K>
    SPInt findIndex(const K& key) const
    {
        if (pTable == 0)
        {
            return -1;
        }
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    TableType* pTable;
};

namespace GFx
{
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* data);
        virtual void Release(void* data);
        virtual int GetKeyType(void* data) const;
        virtual UPInt GetHashCode(void* data) const;
    };

    UPInt GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp
        {
            UPInt operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        int Type;
        Resource* pResource;
    };
};
}

typedef HashSetBase<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp,
                    GFx::ResourceWeakLib::ResourceNode::HashOp, AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
                    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp> >
    ResourceNodeHashSetBase;

// src: PC_PDB_2019 0x142126630
template <>
template <>
GFx::ResourceWeakLib::ResourceNode* ResourceNodeHashSetBase::Get<GFx::ResourceKey>(const GFx::ResourceKey& key)
{
    SPInt index = findIndex(key);
    if (index >= 0)
    {
        return &pTable->E(index).Value;
    }
    return 0;
}
}
}   // namespace f4m_142126630

// @f4 0x1421266b0
// Scaleform::HashSetBase<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>   sf_hash.h:291
namespace f4m_1421266c0 {
struct HashEntry_1421266c0
{
    uint64_t next;      
    uint64_t key;       
};

struct HashMap_1421266c0
{
    uint64_t count;     
    uint64_t mask;      
    HashEntry_1421266c0 entries[1];
};

void Scaleform_HashSetBase_RemoveAlt(HashMap_1421266c0** mapPtr, uint64_t* keyPtr)
{
    HashMap_1421266c0* map = *mapPtr;
    if (map == 0)
        return;

    uint64_t key = *keyPtr;
    uint64_t mask = map->mask;
    uint64_t bucket = (key ^ (key >> 6)) & mask;

    HashEntry_1421266c0* entry = &map->entries[bucket];
    if (entry->next == 0xFFFFFFFFFFFFFFFE)
        return;

    uint64_t entryHash = entry->key ^ (entry->key >> 6);
    if ((entryHash & mask) != bucket)
        return;

    uint64_t prev = 0xFFFFFFFFFFFFFFFF;
    uint64_t current = bucket;

    for (;;)
    {
        uint64_t entryKey = entry->key;
        uint64_t hash = (entryKey ^ (entryKey >> 6)) & mask;
        if (hash == current && entryKey == key)
            break;

        prev = bucket;
        bucket = entry->next;
        if (bucket == 0xFFFFFFFFFFFFFFFF)
            return;
        entry = &map->entries[bucket];
    }

    if (current == bucket)
    {
        uint64_t next = entry->next;
        if (next != 0xFFFFFFFFFFFFFFFF)
        {
            entry->next = 0xFFFFFFFFFFFFFFFE;
            HashEntry_1421266c0* nextEntry = &map->entries[next];
            entry->next = nextEntry->next;
            entry->key = nextEntry->key;
            entry = nextEntry;
        }
    }
    else
    {
        map->entries[prev].next = entry->next;
    }

    entry->next = 0xFFFFFFFFFFFFFFFE;
    --(*mapPtr)->count;
}
}   // namespace f4m_1421266c0

// @f4 0x1421267b0
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:291
namespace f4m_1421267c0 {
// src: PC_PDB_2019

namespace Scaleform {

template <class T, int SID>
struct AllocatorGH {};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
    void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }
    void Clear() {
        NextInChain = -2;
    }
    void Free() { Clear(); }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;

    Entry& E(unsigned __int64 index) {
        return *(((Entry*)(pTable + 1)) + index);
    }

    template <class K>
    void RemoveAlt(const K& key);
};

namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void* hdata) {}
        virtual void Release(void* hdata) {}
        virtual int GetKeyType(void* hdata) const { return 0; }
        virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;

    unsigned __int64 CalcHash() const {
        return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0;
    }
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        void* pResource;
        void* pResolver;

        bool operator==(const ResourceKey& key) const;

        struct HashOp {
            unsigned __int64 operator()(const ResourceKey& key) const {
                return key.CalcHash();
            }
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::RemoveAlt(const K& key)
{
    if (!pTable)
        return;

    unsigned __int64 hashValue = AltHashF()(key);
    unsigned __int64 index = hashValue & pTable->SizeMask;

    Entry* pe = &E(index);

    if (pe->IsEmpty() || (pe->GetCachedHash(pTable->SizeMask) != index))
        return;

    unsigned __int64 naturalIndex = index;
    unsigned __int64 prevIndex = (unsigned __int64)-1;

    while (1)
    {
        if ((pe->GetCachedHash(pTable->SizeMask) == naturalIndex) && (pe->Value == key))
            break;

        prevIndex = index;
        index = pe->NextInChain;
        if (index == (unsigned __int64)-1)
            return;
        pe = &E(index);
    }

    if (naturalIndex == index)
    {
        unsigned __int64 next = pe->NextInChain;
        if (next != (unsigned __int64)-1)
        {
            Entry* pnext = &E(next);
            pe->Clear();
            *pe = *pnext;
            pe = pnext;
        }
        pe->Clear();
        --pTable->EntryCount;
    }
    else
    {
        E(prevIndex).NextInChain = pe->NextInChain;
        pe->Clear();
        --pTable->EntryCount;
    }
}

} // namespace Scaleform

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode Node;
typedef Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp HashOp;

template void Scaleform::HashSetBase<
    Node,
    HashOp,
    HashOp,
    Scaleform::AllocatorGH<Node, 2>,
    Scaleform::HashsetCachedEntry<Node, HashOp>
>::RemoveAlt<Scaleform::GFx::ResourceKey>(const Scaleform::GFx::ResourceKey&);
}   // namespace f4m_1421267c0

// @f4 0x1421268e0
// Scaleform::HashSetBase<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>   sf_hash.h:741
namespace f4m_1421268f0 {
extern void Scaleform_HashSetBase_setRawCapacity(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {



struct Entry_1421268f0 {
    intptr_t NextInChain;
    uint64_t Value;
    Entry_1421268f0(const Entry_1421268f0& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType_1421268f0 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_1421268f0 {
    TableType_1421268f0* pTable;
    Entry_1421268f0& E(size_t index) { return ((Entry_1421268f0*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x1421268f0
void HashSetBase_1421268f0::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1421268f0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1421268f0* pblank = &E(blankIndex);
        size_t naturalIndex = (((size_t)pe->Value >> 6) ^ (size_t)pe->Value) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1421268f0(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1421268f0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1421268f0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_1421268f0

// @f4 0x142126a20
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:741
namespace f4m_142126a30 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    T Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedEntry(const T& key, SPInt next)
        : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { (void)maskValue; return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
};

namespace GFx {

class Resource;

class ResourceLib {
public:
    class ResourceSlot;
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        enum NodeType {
            Node_Resolver,
            Node_Resource
        };

        struct HashOp {};

        NodeType Type;
        union {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
    enum { HashMinSize = 8 };

    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    TableType* pTable;

    Entry& E(UPInt index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void setRawCapacity(void* pmemAddr, UPInt newSize);

    void checkExpand(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, HashMinSize);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    // src: PC_PDB_2019 0x142126a30
    template <class K>
    void add(void* pmemAddr, const K& key, UPInt hashValue) {
        checkExpand(pmemAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        SPInt index = hashValue;
        Entry* naturalEntry = &E(index);

        if (naturalEntry->IsEmpty()) {
            naturalEntry->NextInChain = -1;
            naturalEntry->Value = key;
        } else {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while (!E(blankIndex).IsEmpty());

            Entry* blankEntry = &E(blankIndex);

            if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<UPInt>(index)) {
                ::new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value = key;
                naturalEntry->NextInChain = blankIndex;
            } else {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;) {
                    Entry* e = &E(collidedIndex);
                    if (e->NextInChain == index) {
                        ::new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }

                naturalEntry->Value = key;
                naturalEntry->NextInChain = -1;
            }
        }

        naturalEntry->SetCachedHash(hashValue);
    }
};

template void HashSetBase<
    GFx::ResourceWeakLib::ResourceNode,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp>
>::add<GFx::ResourceWeakLib::ResourceNode>(
    void* pmemAddr,
    const GFx::ResourceWeakLib::ResourceNode& key,
    UPInt hashValue);

} // namespace Scaleform
}   // namespace f4m_142126a30

// @f4 0x142126bc0
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:681
namespace f4m_142126bd0 {
// src: PC_PDB_2019 0x142126bd0
// Scaleform HashSetBase<ResourceWeakLib::ResourceNode>::findIndex<ResourceKey> (const): -1 when the table is empty;
// otherwise hashes the resource key through its key interface (0 without one) and searches the bucket chain.

namespace Scaleform
{
namespace GFx
{
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
        virtual int GetKeyType(void* hdata) const = 0;
        virtual void* GetFileInfo(void* hdata) const = 0;
        virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
    };

    unsigned __int64 GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp
        {
            unsigned __int64 operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        int Type;
        void* pResource;
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    template <class K>
    __int64 findIndex(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef GFx::ResourceWeakLib::ResourceNode WeakNode;

template <>
template <>
__int64 HashSetBase<WeakNode, WeakNode::HashOp, WeakNode::HashOp, AllocatorGH<WeakNode, 2>,
                    HashsetCachedEntry<WeakNode, WeakNode::HashOp> >::findIndex<GFx::ResourceKey>(
    const GFx::ResourceKey& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = WeakNode::HashOp()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace f4m_142126bd0

// @f4 0x142126c20
// Scaleform::HashSetBase<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>   sf_hash.h:700
namespace f4m_142126c30 {
// src: PC_PDB_2019 0x142126c30
// Scaleform HashSetBase<GFx::Resource*>::findIndexCore<Resource*>: walks the natural bucket chain (pointer hashes
// recomputed) and returns the entry index of the resource, or -1.

namespace Scaleform
{
namespace GFx
{
class Resource;

class ResourceLib
{
public:
    struct ResourcePtrHashFunc
    {
        unsigned __int64 operator()(Resource* const& ptr) const
        {
            unsigned __int64 p = (unsigned __int64)ptr;
            return (p >> 6) ^ p;
        }
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::Resource* ResourcePtr;
typedef GFx::ResourceLib::ResourcePtrHashFunc ResourceHash;
typedef HashsetEntry<ResourcePtr, ResourceHash> ResourceEntry;

template <>
template <>
__int64 HashSetBase<ResourcePtr, ResourceHash, ResourceHash, AllocatorGH<ResourcePtr, 2>, ResourceEntry>::findIndexCore<
    ResourcePtr>(const ResourcePtr& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const ResourceEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    for (;;)
    {
        if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
            return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}
}   // namespace f4m_142126c30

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

// @f4 0x142127110
// Scaleform::GFx::ResourceKey::ResourceKey   gfx_resource.cpp:521
namespace f4m_142127120 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* GFx_ResourceKey_ctor_3(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_142127120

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

// @f4 0x142127370
// Scaleform::HashSet<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>,Sca   sf_hash.h:919
namespace f4m_142127380 {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142127380

// @f4 0x1421273d0
// Scaleform::HashSet<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<Scal   sf_hash.h:919
namespace f4m_1421273e0 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Memory
{
public:
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, int Id>
struct AllocatorGH {};

template <class C, class H>
struct HashsetCachedEntry
{
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    void Clear() { NextInChain = (int64_t)-2; }

    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

namespace GFx {
class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp {};
        void* pLib;
        void* pResource;
    };
};
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    ~HashSet();
};

typedef GFx::ResourceWeakLib::ResourceNode Node;
typedef GFx::ResourceWeakLib::ResourceNode::HashOp NodeHash;

// src: PC_PDB_2019 0x1421273e0
template <>
HashSet<Node, NodeHash, NodeHash, AllocatorGH<Node, 2>, HashsetCachedEntry<Node, NodeHash> >::~HashSet()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            HashsetCachedEntry<Node, NodeHash>* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        Memory::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1421273e0

// @f4 0x142127430
// Scaleform::HashSetBase<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>   sf_hash.h:202
namespace f4m_142127440 {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142127440

// @f4 0x142127490
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:202
namespace f4m_1421274a0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace ResourceWeakLib
{
struct ResourceNode
{
    struct HashOp;

    void* m_links[2];
};
}
}

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp ResourceHashOp;
typedef HashsetCachedEntry<ResourceNode, ResourceHashOp> ResourceEntry;

// src: PC_PDB_2019 0x1421274a0
template <>
HashSetBase<ResourceNode, ResourceHashOp, ResourceHashOp,
             AllocatorGH<ResourceNode, 2>, ResourceEntry>::~HashSetBase()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ResourceNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1421274a0

// @f4 0x1421274f0
// Scaleform::HashSetUncached<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource    sf_hash.h:1059
namespace f4m_142127500 {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetUncached_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142127500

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

// @f4 0x142127930
// Scaleform::Ptr<Scaleform::MemoryHeap>::operator=   sf_refcount.h:462
namespace f4m_142127940 {
struct RefCounted_142127940 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
};

struct Holder_142127940 {
    RefCounted_142127940* ptr;
};

Holder_142127940* Scaleform_Ptr_op_assign(Holder_142127940* holder, RefCounted_142127940* value)
{
    RefCounted_142127940* current = holder->ptr;
    if (current)
        current->unk40();
    holder->ptr = value;
    return holder;
}
}   // namespace f4m_142127940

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

// @f4 0x142127f00
// Scaleform::RefCountBase<Scaleform::GFx::ResourceLib,2>::`scalar deleting destructor'
namespace f4m_142127f10 {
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

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127f10

// @f4 0x142127f40
// Scaleform::RefCountBase<Scaleform::GFx::ResourceLibBase,2>::`scalar deleting destructor'
namespace f4m_142127f50 {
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

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127f50

// @f4 0x142127f80
// Scaleform::RefCountBase<Scaleform::GFx::ResourceLib::ResourceSlot,2>::`scalar deleting destructor'
namespace f4m_142127f90 {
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

void* Scaleform_RefCountBase_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127f90

// @f4 0x142127fc0
// Scaleform::RefCountBaseNTS<Scaleform::GFx::ResourceFileInfo,2>::`scalar deleting destructor'
namespace f4m_142127fd0 {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142127fd0

// @f4 0x142128000
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl,2>::`scalar deleting destructor'
namespace f4m_142128010 {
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
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142128010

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

// @f4 0x1421281e0
// Scaleform::HashSetBase<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>   sf_hash.h:637
namespace f4m_1421281f0 {
// src: reasoned
struct Entry { int64_t NextInChain; int64_t data; };
struct Table { int64_t EntryCount; int64_t SizeMask; };
struct Iterator { void* pHash; int64_t Index; };
struct HashSet { Table* pTable; Iterator Scaleform_HashSetBase_Begin(); };
Iterator HashSet::Scaleform_HashSetBase_Begin()
{
    Iterator it;
    HashSet* self = this;
    int64_t i = 0;
    Table* t = self->pTable;
    if (!t) {
        it.pHash = 0;
        it.Index = i;
        return it;
    }
    int64_t mask = t->SizeMask;
    Entry* e = reinterpret_cast<Entry*>(t + 1);
    do {
        if (e->NextInChain != -2)
            break;
        i++;
        e++;
    } while ((uint64_t)i <= (uint64_t)mask);
    it.pHash = self;
    it.Index = i;
    return it;
}
}   // namespace f4m_1421281f0

// @f4 0x142128220
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:637
namespace f4m_142128230 {
// src: reasoned
struct Entry { int64_t NextInChain; int64_t data[3]; };
struct Table { int64_t EntryCount; int64_t SizeMask; };
struct Iterator { void* pHash; int64_t Index; };
struct HashSet { Table* pTable; Iterator Scaleform_HashSetBase_Begin_2(); };
Iterator HashSet::Scaleform_HashSetBase_Begin_2()
{
    Iterator it;
    HashSet* self = this;
    int64_t i = 0;
    Table* t = self->pTable;
    if (!t) {
        it.pHash = 0;
        it.Index = i;
        return it;
    }
    int64_t mask = t->SizeMask;
    Entry* e = reinterpret_cast<Entry*>(t + 1);
    do {
        if (e->NextInChain != -2)
            break;
        i++;
        e++;
    } while ((uint64_t)i <= (uint64_t)mask);
    it.pHash = self;
    it.Index = i;
    return it;
}
}   // namespace f4m_142128230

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

// @f4 0x1421284d0
// Scaleform::HashSetBase<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>   sf_hash.h:236
namespace f4m_1421284e0 {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421284e0

// @f4 0x142128530
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:236
namespace f4m_142128540 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace ResourceWeakLib
{
struct ResourceNode
{
    struct HashOp;

    void* m_links[2];
};
}
}

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp ResourceHashOp;
typedef HashsetCachedEntry<ResourceNode, ResourceHashOp> ResourceEntry;

// src: PC_PDB_2019 0x142128540
template <>
void HashSetBase<ResourceNode, ResourceHashOp, ResourceHashOp,
                 AllocatorGH<ResourceNode, 2>, ResourceEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ResourceNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142128540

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

// @f4 0x142128f70
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::Resource>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142128f80 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class Resource;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142128f80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::Resource>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::Resource>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::Resource>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::Resource>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::Resource>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142128f80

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

// @f4 0x1421294c0
// Scaleform::HashSetBase<Scaleform::GFx::Resource *,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::GFx::ResourceLib::ResourcePtrHashFunc,Scaleform::AllocatorGH<Scaleform::GFx::Resource *,2>   sf_hash.h:829
namespace f4m_1421294d0 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx {
class Resource {};
class ResourceLib {
public:
    struct ResourcePtrHashFunc {
        __forceinline uint64_t operator()(Resource* const& p) const {
            uint64_t v = reinterpret_cast<uint64_t>(p);
            return (v >> 6) ^ v;
        }
    };
};
}

typedef GFx::Resource* ValT;
typedef GFx::ResourceLib::ResourcePtrHashFunc HashT;
typedef HashsetEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421294d0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421294d0

// @f4 0x1421295f0
// Scaleform::HashSetBase<Scaleform::GFx::ResourceWeakLib::ResourceNode,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp,Scaleform::AllocatorGH<   sf_hash.h:829
namespace f4m_142129600 {
namespace Scaleform {

// src: reasoned name (Scaleform Kernel AllocInfo; release build keeps only the stat id)
struct AllocInfo
{
    unsigned StatId;

    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

// src: PC_PDB_2019 vtable order of Scaleform::MemoryHeap (the two Alloc overloads are laid out in reverse)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, void* psysAlloc);
    virtual void DestroyArena(uint64_t arena);
    virtual bool ArenaIsEmpty(uint64_t arena);
    virtual MemoryHeap* CreateHeap(const char* pname, const void* pdesc);
    virtual void SetLimitHandler(void* phandler);
    virtual void SetLimit(uint64_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, uint64_t newSize);
    virtual void Free(void* ptr);
};

namespace Alg {
unsigned char UpperBit(uint64_t val);
}

template <class T, class HashF>
class HashsetCachedEntry
{
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, int SID>
struct AllocatorGH
{
};

namespace GFx {

class Resource;

namespace ResourceLib {
class ResourceSlot;
}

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
            uint64_t operator()(const ResourceNode& node) const;
        };

        NodeType Type;
        union
        {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;   // Q14: no default constructor here; setRawCapacity stores pTable = 0 itself, where the game does


    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key)
    {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef GFx::ResourceWeakLib::ResourceNode ValT;
typedef GFx::ResourceWeakLib::ResourceNode::HashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x142129600
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    TargetHashSet newHash;
    {   // Q14: AllocInfo scope opened at the top so its slot is zeroed first and reused after the allocation, as in the game
    AllocInfo info;
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    newHash.pTable = 0;
    info.StatId = 2;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    }
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_142129600
