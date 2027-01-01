#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include <stddef.h>

// @f4 0x1421b4d50
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:374
namespace f4m_1421b4d60 {
struct Container_1421b4d60 {
    uint8_t* data; 
};

int64_t Scaleform_HashSetBase_findIndexAlt(Container_1421b4d60* self);

void* Scaleform_HashSetBase_GetAlt(Container_1421b4d60* self)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt(self);
    if (index >= 0)
        return self->data + (index * 5) * 8 + 0x20;
    return 0;
}
}   // namespace f4m_1421b4d60

// @f4 0x1421b4d80
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:741
namespace f4m_1421b4d90 {
// src: PC_PDB_2019 0x1421b4d90

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class StringDataPtr
{
public:
    const char* pData;
    UPInt       Size;
};

template<class C>
class FixedSizeHash
{
public:
    UPInt operator()(const C& data) const;
};

template<class C, int SID>
struct AllocatorGH
{
    enum { StatId = SID };

    static void* Alloc(UPInt size);
    static void  Free(void* ptr);
};

// Node for Hash - necessary so that Hash can delegate its implementation
// to HashSet.
template<class C, class U, class HashF>
struct HashNode
{
    typedef HashNode<C, U, HashF>   SelfType;
    typedef C                       FirstType;
    typedef U                       SecondType;

    C   First;
    U   Second;

    // NodeRef is used to allow passing of elements into HashSet
    // without using a temporary object.
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        NodeRef(const NodeRef& src)     : pFirst(src.pFirst), pSecond(src.pSecond) { }

        // Enable computation of ghash_node_hashf.
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
        // Necessary conversion to allow HashNode::operator == to work.
        operator const C& () const              { return *pFirst; }
    };

     HashNode(const HashNode& src) : First(src.First), Second(src.Second)    { }
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    void operator = (const NodeRef& src)  { First  = *src.pFirst; Second = *src.pSecond; }

    template<class K>
    bool operator == (const K& src) const   { return (First == src); }

    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    inline UPInt GetHash() const           { return HashF()(First); }

    // Hash functors used with this node. A separate functor is used for
    // alternative key lookup so that it does not need to access the
    // '.First' element.
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};

// Hash table Entry type that caches the Entry hash value for nodes, so that it
// does not need to be re-computed during access.
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    // Internal chaining for collisions.
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;

    HashsetCachedNodeEntry()
        : NextInChain(-2) { }
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) { }
    HashsetCachedNodeEntry(const C& key, SPInt next)
        : NextInChain(next), Value(key) { }
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, SPInt next)
        : NextInChain(next), Value(keyRef) { }

    bool    IsEmpty() const            { return NextInChain == -2;  }
    bool    IsEndOfChain() const       { return NextInChain == -1;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { return HashValue; }
    void    SetCachedHash(UPInt hashValue)        { HashValue = hashValue; }

    void    Clear()
    {
        Value.~C();
        NextInChain = -2;
    }
    // Free is only used from dtor of hash; Clear is used during regular operations.
    void    Free() { Clear(); }
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    enum { HashMinSize = 8 };

    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;

    HashSetBase() : pTable(0)                       {   }

    // Resize the HashSet table to fit one more Entry.  Often this
    // doesn't involve any action.
    void CheckExpand(void* pmemAddr);

private:
    // Add a new value to the HashSet table, under the specified key.
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

public:

    // Index access helpers.
    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows this structure
        // in memory.
    };
    TableType*  pTable;
};

// Add a new value to the HashSet table, under the specified key.
template<class C, class HashF, class AltHashF, class Allocator, class Entry>
template<class CRef>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::add(void* pmemAddr, const CRef& key, UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    UPInt   index        = hashValue;
    Entry*  naturalEntry = &E(index);

    if (naturalEntry->IsEmpty())
    {
        // Put the new Entry in.
        new (naturalEntry) Entry(key, -1);
    }
    else
    {
        // Find a blank spot.
        UPInt blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while(!E(blankIndex).IsEmpty());

        Entry*  blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index)
        {
            // Collision.  Link into this chain.

            // Move existing list head.
            new (blankEntry) Entry(*naturalEntry);    // placement new, copy ctor

            // Put the new info in the natural Entry.
            naturalEntry->Value       = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            // Existing Entry does not naturally
            // belong in this slot.  Existing
            // Entry must be moved.

            // Find natural location of collided element (i.e. root of chain)
            SPInt collidedIndex = (SPInt)naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                Entry*  e = &E(collidedIndex);
                if (e->NextInChain == (SPInt)index)
                {
                    // Here's where we need to splice.
                    new (blankEntry) Entry(*naturalEntry);
                    e->NextInChain = (SPInt)blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }

            // Put the new data in the natural Entry.
            naturalEntry->Value       = key;
            naturalEntry->NextInChain = -1;
        }
    }

    // Record hash value: has effect only if cached node is used.
    naturalEntry->SetCachedHash(hashValue);
}

typedef Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> > NodeType;
typedef Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF>                    NodeEntryType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF,
                               Scaleform::AllocatorGH<int, 2>, NodeEntryType>               NodeSetBaseType;

template void NodeSetBaseType::add<NodeType>(void* pmemAddr, const NodeType& key, Scaleform::UPInt hashValue);

} // namespace Scaleform
}   // namespace f4m_1421b4d90

// @f4 0x1421b4ef0
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:741
namespace f4m_1421b4f00 {
// src: PC_PDB_2019 0x1421b4f00
// Scaleform/Kernel/SF_MsgFormat.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };
}

typedef Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorGH<int, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType::NodeRef KeyType;

template <>
inline void HashSetType::CheckExpand(void* pmemAddr)
{
    if (pTable == 0)
    {
        setRawCapacity(pmemAddr, 8);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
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
}   // namespace f4m_1421b4f00

// @f4 0x1421b50b0
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:690
namespace f4m_1421b50c0 {
// src: PC_PDB_2019 0x1421b50c0
namespace Scaleform {
class StringDataPtr { char pad_[0x10]; };
template <class K> class FixedSizeHash {
public:
    size_t operator()(K const& data) const {
        size_t i = sizeof(K);
        size_t hash = 0x1505;
        unsigned char const* bytes = (unsigned char const*)&data;
        do { --i; size_t product = hash * 0x1003f; hash = bytes[i] + product; } while (i);
        return hash;
    }
};
template <class C, class U, class H> struct HashNode {
    C First; U Second;
    template <class K> bool operator==(K const& src) const { return First == src; }
    template <class K> static unsigned __int64 CalcHash(K const& data) { return H()(data); }
    unsigned __int64 GetHash() const { return H()(First); }
    struct NodeHashF { template <class K> unsigned __int64 operator()(K const& data) const { return data.GetHash(); } };
    struct NodeAltHashF { template <class K> unsigned __int64 operator()(K const& data) const { return HashNode::CalcHash(data); } };
};
template <class T, int SID> struct AllocatorGH {};
template <class C, class HashF> class HashsetCachedNodeEntry {
public:
    size_t NextInChain; size_t CachedHash; C Value;
    bool IsEmpty() const { return NextInChain == (size_t)-2; }
    size_t GetCachedHash(size_t) const { return CachedHash; }
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    typedef struct { size_t EntryCount; size_t SizeMask; } TableType;
    TableType* pTable;
    const Entry& E(size_t index) const { return *(((const Entry*)(pTable + 1)) + index); }
private:
    template <class K> __int64 findIndexAlt(const K& key) const;
        template <class K> __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    TableType* const tbl = pTable;
    if (!tbl) return -1;
    unsigned __int64 hashValue = AltHashF()(key) & tbl->SizeMask;
    return findIndexCore(key, hashValue);

}
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(const K& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const Entry* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index) return -1;
    while (1) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1) return -1;
        e = &E(index);
    }
}
} // namespace Scaleform
typedef Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> > IntNode;
template __int64 Scaleform::HashSetBase<IntNode, IntNode::NodeHashF, IntNode::NodeAltHashF, Scaleform::AllocatorGH<int,2>, Scaleform::HashsetCachedNodeEntry<IntNode, IntNode::NodeHashF> >::findIndexAlt<int>(int const&) const;
}   // namespace f4m_1421b50c0

// @f4 0x1421b5140
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:700
namespace f4m_1421b5150 {
struct Node_1421b5150 {
    int64_t next;     
    uint64_t key;     
    uint32_t value;   
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
};

int64_t Scaleform_HashSetBase_findIndexCore(void** containerPtr, uint32_t* keyPtr, uint64_t index)
{
    Node_1421b5150* nodes = (Node_1421b5150*)*containerPtr;
    int64_t result = index;

    Node_1421b5150* node = (Node_1421b5150*)((uint8_t*)nodes + (result * 5 + 2) * 8);
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index && node->value == *keyPtr)
                return result;

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node_1421b5150*)((uint8_t*)nodes + (result * 5 + 2) * 8);
        }
    }

    return -1;
}
}   // namespace f4m_1421b5150

// @f4 0x1421b51a0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy> >::ArrayBase<Scaleform::ArrayDa   sf_array.h:430
namespace f4m_1421b51b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayBase_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421b51b0

// @f4 0x1421b51c0
// Scaleform::ArrayData<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy>::ArrayData<Scaleform::MsgFormat::fmt_record,Scalefor   sf_array.h:219
namespace f4m_1421b51d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayData_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421b51d0

// @f4 0x1421b51e0
// Scaleform::ArrayDataBase<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy>::ArrayDataBase<Scaleform::MsgFormat::fmt_record,   sf_array.h:88
namespace f4m_1421b51f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayDataBase_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421b51f0

// @f4 0x1421b5200
// Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record,2,Scaleform::ArrayDefaultPolicy>::ArrayPOD<Scaleform::MsgFormat::fmt_record,2,Scaleform::ArrayDefaultPolicy>   sf_array.h:827
namespace f4m_1421b5210 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* Scaleform_ArrayPOD_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5210

// @f4 0x1421b5220
// Scaleform::Hash<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int>,Scaleform::AllocatorGH<int,2>,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::Has   sf_hash.h:1279
namespace f4m_1421b5230 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_Hash_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5230

// @f4 0x1421b5230
// Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >   sf_hash.h:1147
namespace f4m_1421b5240 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};


Object2* Scaleform_HashNode_ctor(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1421b5240

// @f4 0x1421b5250
// Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >   sf_hash.h:1148
namespace f4m_1421b5260 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object3* Scaleform_HashNode_ctor_2(Object3* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0->m0;
    Object4* value3 = apArg2->m8;
    apArg1->m8 = apArg2->m8->m0;
    apArg1->m10 = value3->m8;
    return apArg1;
}
}   // namespace f4m_1421b5260

// @f4 0x1421b5270
// Scaleform::HashSet<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scalefor   sf_hash.h:914
namespace f4m_1421b5280 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_HashSet_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5280

// @f4 0x1421b5280
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:196
namespace f4m_1421b5290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* Scaleform_HashSetBase_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5290

// @f4 0x1421b5290
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::Nod   sf_hash.h:1234
namespace f4m_1421b52a0 {
uint64_t * Scaleform_HashsetCachedNodeEntry_ctor(uint64_t *argument1,uint32_t *argument2,uint64_t argument3)
{
  *argument1 = argument3;
  *(uint32_t *)(argument1 + 2) = *argument2;
  argument1[3] = *(uint64_t *)(argument2 + 2);
  argument1[4] = *(uint64_t *)(argument2 + 4);
  return argument1;
}
}   // namespace f4m_1421b52a0

// @f4 0x1421b52b0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::Nod   sf_hash.h:1236
namespace f4m_1421b52c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_HashsetCachedNodeEntry_ctor_2(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m10 = apArg2->m0->m0;
    Object4* value3 = apArg2->m8;
    apArg1->m18 = apArg2->m8->m0;
    apArg1->m20 = value3->m8;
    return apArg1;
}
}   // namespace f4m_1421b52c0

// @f4 0x1421b52e0
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::Nod   sf_hash.h:1232
namespace f4m_1421b52f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};


Object2* Scaleform_HashsetCachedNodeEntry_ctor_3(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace f4m_1421b52f0

// @f4 0x1421b5310
// Scaleform::MsgFormat::StackArray<Scaleform::MsgFormat::fmt_record,16,Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record,2,Scaleform::ArrayDefaultPolicy> >::StackArray<Scaleform::MsgFormat::fmt_recor   sf_msgformat.h:1128
namespace f4m_1421b5320 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


Object* MsgFormat_StackArray_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5320

// @f4 0x1421b5330
// Scaleform::StackMemPool<512,8,Scaleform::MemPoolImmediateFree>::StackMemPool<512,8,Scaleform::MemPoolImmediateFree>   sf_stackmempool.h:94
namespace f4m_1421b5340 {
struct InlineStorage {
    void* allocator;
    char reserved[0x200];
    void* inlineBuffer;
    void* capacity;
};

struct Offset {
    uint64_t value;
    uint64_t operator-(uint64_t base) const { return base - value; }
};

InlineStorage* Scaleform_StackMemPool_ctor(InlineStorage* self, void* allocator)
{
    self->allocator = allocator;
    Offset buffer = { (((uint64_t)self + 7) & ~7ULL) + 8 };
    self->inlineBuffer = (void*)buffer.value;
    self->capacity = (void*)(buffer - (uint64_t)self + 0x208);
    return self;
}
}   // namespace f4m_1421b5340

// @f4 0x1421b5360
// Scaleform::FormatterFactory::Args::Args   sf_msgformat.h:874
namespace f4m_1421b5370 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FormatterFactory_Args_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->m10 = apArg4;
    return apArg1;
}
}   // namespace f4m_1421b5370

// @f4 0x1421b5370
// Scaleform::BoolFormatter::BoolFormatter   sf_msgformat.cpp:319
namespace f4m_1421b5380 {
extern void* const DAT_142ec4090[];

struct ObjectState_1421b5380
{
    void* vfptr;        
    void* value;        
    uint8_t unk10;      
    uint8_t unk11;      
    uint16_t unk12;     
    uint32_t unk14;     
    uint8_t flags;      
    uint8_t unk19;      
    uint16_t unk1a;     
    uint32_t unk1c;     
    uint64_t unk20;     
    uint64_t unk28;     
};

ObjectState_1421b5380* Scaleform_BoolFormatter_ctor(ObjectState_1421b5380* self, void* value, uint8_t flag)
{
    self->value = value;
    (&self->unk10)[0] = 0;
    self->vfptr = (void*)DAT_142ec4090;
    (&self->flags)[0] = (self->flags & 0xfc) | (flag & 1);
    self->unk20 = 0;
    self->unk28 = 0;
    return self;
}
}   // namespace f4m_1421b5380

// @f4 0x1421b53a0
// Scaleform::DoubleFormatter::DoubleFormatter   sf_msgformat.cpp:985
namespace f4m_1421b53b0 {
namespace Scaleform
{
    class MsgFormat;

    // Vftables of the formatter classes; the shared map does not name them, so they are addressed by their place.
    extern unsigned char DAT_142ec3f90[]; // ??_7Formatter@Scaleform@@6B@, stored by the base constructor
    extern unsigned char DAT_142ec41a0[]; // DoubleFormatter's table for its Formatter subobject
    extern unsigned char DAT_142ec4220[]; // DoubleFormatter's table for its String::InitStruct subobject

    // Last byte of the text buffer: the place the empty text's terminator goes.
    struct DoubleFormatterBufferEnd
    {
        unsigned char Null; // +0x00
    };

    class DoubleFormatter
    {
    public:
        DoubleFormatter(MsgFormat& f, double v);

        void* VTable;              // +0x00
        MsgFormat* pMsgFormat;     // +0x08
        unsigned char Flag;        // +0x10
        uint8_t unk11[0x7];        // +0x11
        void* InitStructVTable;    // +0x18
        int Flags;                 // +0x20
        unsigned char Kind;        // +0x24
        unsigned char Align;       // +0x25
        unsigned char Style;       // +0x26
        uint8_t unk27[0x1];        // +0x27
        void* pText;               // +0x28
        int Type;                  // +0x30
        uint8_t unk34[0x4];        // +0x34
        double Value;              // +0x38
        void* Len;                 // +0x40
        uint8_t unk48[0x15b];      // +0x48
        unsigned char Buff;        // +0x1a3
    };

    // src: PC_PDB_2019 0x1421b53b0
    DoubleFormatter::DoubleFormatter(MsgFormat& f, double v)
    {
        // Q14: the Formatter table is stored through an alias-free view of the object, as the game's unit does
        unsigned char* __restrict base = (unsigned char*)this;
        pMsgFormat = &f; Flag = 0; VTable = DAT_142ec3f90;
        int value = (&Style)[0];
        Flags &= -0x3df;
        (&Kind)[0] &= -0x60;
        Flags |= 0x21;
        Kind |= 0x20;
        (&Align)[0] = 0;
        Style = (unsigned char)((value & 0xf1) | 1);
        (&Value)[0] = v;
        (&Type)[0] = 0;
        *(void**)(base) = DAT_142ec41a0;
        (&Len)[0] = 0;
        InitStructVTable = DAT_142ec4220;
        pText = &Buff;
        DoubleFormatterBufferEnd* sub = (DoubleFormatterBufferEnd*)&Buff;
        sub->Null = 0;
        Flags &= -0x1a;
        Flags |= 6;
    }
}
}   // namespace f4m_1421b53b0

// @f4 0x1421b5410
// Scaleform::DoubleFormatter::DoubleFormatter   sf_msgformat.cpp:973
namespace f4m_1421b5420 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    double m38; // +0x38
    void* m40; // +0x40
    uint8_t pad48[0x15b];
    unsigned char m1a3; // +0x1a3
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec41a0[];
extern unsigned char DAT_142ec4220[];

Object* Scaleform_DoubleFormatter_ctor(Object* apArg1, double apArg2)
{
    apArg1->m0 = DAT_142ec3f90;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    (&apArg1->m24)[0] &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    apArg1->m26 = (value & 0xf1) | 1;
    (&apArg1->m30)[0] = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m38)[0] = apArg2;
    apArg1->m0 = DAT_142ec41a0;
    apArg1->m18 = DAT_142ec4220;
    apArg1->m28 = &apArg1->m1a3;
    Object2* sub = (Object2*)&apArg1->m1a3;
    sub->m0 = 0;
    apArg1->m20 &= -0x1a;
    apArg1->m20 |= 6;
    return apArg1;
}
}   // namespace f4m_1421b5420

// @f4 0x1421b5480
// Scaleform::FmtResource::FmtResource
namespace f4m_1421b5490 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];

Object* Scaleform_FmtResource_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3f78;
    return apArg1;
}
}   // namespace f4m_1421b5490

// @f4 0x1421b5490
// Scaleform::Formatter::Formatter   sf_msgformat.h:117
namespace f4m_1421b54a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ec3f90[];

Object* Scaleform_Formatter_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    return apArg1;
}
}   // namespace f4m_1421b54a0

// @f4 0x1421b54b0
// Scaleform::Formatter::Formatter   sf_msgformat.h:112
namespace f4m_1421b54c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ec3f90[];

Object* Scaleform_Formatter_ctor_2(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    return apArg1;
}
}   // namespace f4m_1421b54c0

// @f4 0x1421b54d0
// Scaleform::String::InitStruct::InitStruct
namespace f4m_1421b54e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eaf310[];

Object* String_InitStruct_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142eaf310;
    return apArg1;
}
}   // namespace f4m_1421b54e0

// @f4 0x1421b54e0
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:672
namespace f4m_1421b54f0 {
// src: Scaleform/Kernel/SF_MsgFormat.cpp
namespace Scaleform
{
    // vtables in the game's read-only data
    extern const void* DAT_142ec3f90;   // Formatter
    extern const void* DAT_142ec4110;   // LongFormatter
    extern const void* DAT_142ec4190;   // String::InitStruct

    class MsgFormat
    {
    public:
        MsgFormat() {}
    };

    class Formatter
    {
    public:
        Formatter(const MsgFormat& f)
        {
            pVTable = &DAT_142ec3f90;
            pFormat = &f;
            bFlag = 0;
        }

        const void* pVTable;          // 0
        const MsgFormat* pFormat;     // 8
        unsigned char bFlag;          // 0x10
    };

    class String
    {
    public:
        class InitStruct
        {
        public:
            InitStruct()
            {
                // vtable set by the derived constructor
            }

            const void* pInitStructVTable;   // 0 (at 0x18 in LongFormatter)
        };
    };

    class NumericBase
    {
    public:
        NumericBase()
        {
            m_f2 = 0;
            m_g2 = 0;
            m_f1 = 0x21;
            m_g1 = 0x20;
            b25 = 0;
            pszBuff = 0;
            m_h1 = 1;
            m_h2 = 0;
        }

        unsigned int m_f1 : 6;        // 0x20 bits 0-5
        unsigned int m_f2 : 4;        // bits 6-9
        unsigned int m_f3 : 22;       // bits 10-31
        unsigned char m_g1 : 6;       // 0x24 bits 0-5
        unsigned char m_g2 : 1;       // bit 6
        unsigned char m_g3 : 1;       // bit 7
        unsigned char b25;            // 0x25
        unsigned char m_h1 : 1;       // 0x26 bit 0
        unsigned char m_h2 : 3;       // bits 1-3
        unsigned char m_h3 : 4;       // bits 4-7
        char* pszBuff;                // 0x28
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(const MsgFormat& f, int v);

        unsigned int Base : 5;        // 0x30
        unsigned int nPad30 : 27;
        const bool SignedValue : 1;   // 0x34 bit 0
        bool IsLongLong : 1;          // bit 1
        bool nPad34 : 6;              // bits 2-7
        __int64 Value;                // 0x38
        char Buff[29];                // 0x40
    };
}

// src: PC_PDB_2019 0x1421b54f0
Scaleform::LongFormatter::LongFormatter(const MsgFormat& f, int v) :
    Formatter(f), InitStruct(), NumericBase(), SignedValue(true)
{
    Base = 10;
    pVTable = &DAT_142ec4110;
    pInitStructVTable = &DAT_142ec4190;
    IsLongLong = false;
    Value = v;
    pszBuff = &Buff[28];
    *pszBuff = 0;
}
}   // namespace f4m_1421b54f0

// @f4 0x1421b5560
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:683
namespace f4m_1421b5570 {
// src: Scaleform/Kernel/SF_MsgFormat.cpp
namespace Scaleform
{
    // vtables in the game's read-only data
    extern const void* DAT_142ec3f90;   // Formatter
    extern const void* DAT_142ec4110;   // LongFormatter
    extern const void* DAT_142ec4190;   // String::InitStruct

    class MsgFormat
    {
    public:
        MsgFormat() {}
    };

    class Formatter
    {
    public:
        Formatter(const MsgFormat& f)
        {
            pVTable = &DAT_142ec3f90;
            pFormat = &f;
            bFlag = 0;
        }

        const void* pVTable;          // 0
        const MsgFormat* pFormat;     // 8
        unsigned char bFlag;          // 0x10
    };

    class String
    {
    public:
        class InitStruct
        {
        public:
            InitStruct()
            {
                // vtable set by the derived constructor
            }

            const void* pInitStructVTable;   // 0 (at 0x18 in LongFormatter)
        };
    };

    class NumericBase
    {
    public:
        NumericBase()
        {
            m_f2 = 0;
            m_g2 = 0;
            m_f1 = 0x21;
            m_g1 = 0x20;
            b25 = 0;
            pszBuff = 0;
            m_h1 = 1;
            m_h2 = 0;
        }

        unsigned int m_f1 : 6;        // 0x20 bits 0-5
        unsigned int m_f2 : 4;        // bits 6-9
        unsigned int m_f3 : 22;       // bits 10-31
        unsigned char m_g1 : 6;       // 0x24 bits 0-5
        unsigned char m_g2 : 1;       // bit 6
        unsigned char m_g3 : 1;       // bit 7
        unsigned char b25;            // 0x25
        unsigned char m_h1 : 1;       // 0x26 bit 0
        unsigned char m_h2 : 3;       // bits 1-3
        unsigned char m_h3 : 4;       // bits 4-7
        char* pszBuff;                // 0x28
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(const MsgFormat& f, unsigned int v);

        unsigned int Base : 5;        // 0x30
        unsigned int nPad30 : 27;
        const bool SignedValue : 1;   // 0x34 bit 0
        bool IsLongLong : 1;          // bit 1
        bool nPad34 : 6;              // bits 2-7
        __int64 Value;                // 0x38
        char Buff[29];                // 0x40
    };
}

// src: PC_PDB_2019 0x1421b5570
Scaleform::LongFormatter::LongFormatter(const MsgFormat& f, unsigned int v) :
    Formatter(f), InitStruct(), NumericBase(), SignedValue(false)
{
    Base = 10;
    IsLongLong = false;
    pVTable = &DAT_142ec4110;
    pInitStructVTable = &DAT_142ec4190;
    Value = v;
    pszBuff = &Buff[28];
    *pszBuff = 0;
}
}   // namespace f4m_1421b5570

// @f4 0x1421b55e0
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:694
namespace f4m_1421b55f0 {
// Scaleform::LongFormatter::LongFormatter(Scaleform::MsgFormat& f, long v)
// Initialises the formatter bases and stores the sign-extended value.
extern "C" {
extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];
}

struct MsgFormat;
struct Bits34 { unsigned char b0 : 1; unsigned char b1 : 1; };

struct LongFormatterLayout {
    void* volatile Vtbl0;        // 0x00
    MsgFormat*  pFormat;         // 0x08
    unsigned char Flags10;       // 0x10
    unsigned char Pad11[7];      // 0x11
    void*       Vtbl18;          // 0x18
    unsigned int volatile F20;   // 0x20
    unsigned char F24;           // 0x24
    unsigned char B25;           // 0x25
    unsigned char F26;           // 0x26
    unsigned char Pad27;         // 0x27
    char* volatile pStr;         // 0x28
    unsigned int volatile Base;  // 0x30
    Bits34        F34;           // 0x34
    unsigned char Pad35[3];      // 0x35
    long long     Value;         // 0x38
    char          Buff[29];      // 0x40
};

// src: PC_PDB_2019 0x1421b55f0
LongFormatterLayout* Scaleform_LongFormatter_ctor(LongFormatterLayout* p, MsgFormat* f, long v)
{
    p->pFormat = f;
    p->Flags10 = 0;
    p->Vtbl0 = (void*)DAT_142ec3f90;

    unsigned char c = p->F26;
    p->F20 &= 0xfffffc21u;
    p->F24 &= 0xa0;
    p->F20 |= 0x21u;
    p->F24 |= 0x20;
    c = (unsigned char)(c & 0xf1);
    p->B25 = 0;
    p->pStr = 0;
    c = (unsigned char)(c | 1);
    p->F26 = c;

    p->Base &= 0xffffffeau;
    p->Base |= 0xau;

    p->Vtbl0 = (void*)DAT_142ec4110;
    p->Vtbl18 = (void*)DAT_142ec4190;

    p->F34.b0 = 1;
    p->F34.b1 = 0;

    p->Value = v;

    char* str = &p->Buff[28];
    p->pStr = str;
    *str = 0;

    return p;
}
}   // namespace f4m_1421b55f0

// @f4 0x1421b5660
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:705
namespace f4m_1421b5670 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    void* m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* Scaleform_LongFormatter_ctor_2(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    apArg1->m30 |= 0xa;
    apArg1->m34 &= -4;
    apArg1->m0 = DAT_142ec4110;
    apArg1->m18 = DAT_142ec4190;
    apArg1->m38 = (void*)(unsigned __int64)(unsigned int)apArg3;
    apArg1->m28 = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5670

// @f4 0x1421b56e0
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:717
namespace f4m_1421b56f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    void* m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* Scaleform_LongFormatter_ctor_3(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    apArg1->m30 |= 0xa;
    apArg1->m34 |= 3;
    apArg1->m38 = apArg3;
    apArg1->m0 = DAT_142ec4110;
    apArg1->m18 = DAT_142ec4190;
    apArg1->m28 = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b56f0

// @f4 0x1421b5750
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:728
namespace f4m_1421b5760 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    void* m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* Scaleform_LongFormatter_ctor_4(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ec3f90;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    apArg1->m34 &= -2;
    apArg1->m30 |= 0xa;
    apArg1->m34 |= 2;
    apArg1->m0 = DAT_142ec4110;
    apArg1->m38 = apArg3;
    apArg1->m18 = DAT_142ec4190;
    apArg1->m28 = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5760

// @f4 0x1421b57d0
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:609
namespace f4m_1421b57e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    uint8_t pad35[0x3];
    __int64 m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* Scaleform_LongFormatter_ctor_5(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec3f90;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    apArg1->m25 = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    apArg1->m30 |= 0xa;
    apArg1->m0 = DAT_142ec4110;
    apArg1->m18 = DAT_142ec4190;
    (&apArg1->m34)[0] = (apArg1->m34 & 0xfd) | 1;
    apArg1->m38 = (__int64)apArg2;
    apArg1->m28 = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b57e0

// @f4 0x1421b5850
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:619
namespace f4m_1421b5860 {
// src: Scaleform/Kernel/SF_MsgFormat.cpp
namespace Scaleform
{
    // vtables in the game's read-only data
    extern const void* DAT_142ec3f90;   // Formatter
    extern const void* DAT_142ec4110;   // LongFormatter
    extern const void* DAT_142ec4190;   // String::InitStruct

    class MsgFormat
    {
    public:
        MsgFormat() {}
    };

    class Formatter
    {
    public:
        Formatter()
        {
            pFormat = 0;
            bFlag = 0;
            pVTable = &DAT_142ec3f90;
        }

        const void* pVTable;          // 0
        const MsgFormat* pFormat;     // 8
        unsigned char bFlag;          // 0x10
    };

    class String
    {
    public:
        class InitStruct
        {
        public:
            InitStruct()
            {
                // vtable set by the derived constructor
            }

            const void* pInitStructVTable;   // 0 (at 0x18 in LongFormatter)
        };
    };

    class NumericBase
    {
    public:
        NumericBase()
        {
            m_f2 = 0;
            m_g2 = 0;
            m_f1 = 0x21;
            m_g1 = 0x20;
            b25 = 0;
            pszBuff = 0;
            m_h1 = 1;
            m_h2 = 0;
        }

        unsigned int m_f1 : 6;        // 0x20 bits 0-5
        unsigned int m_f2 : 4;        // bits 6-9
        unsigned int m_f3 : 22;       // bits 10-31
        unsigned char m_g1 : 6;       // 0x24 bits 0-5
        unsigned char m_g2 : 1;       // bit 6
        unsigned char m_g3 : 1;       // bit 7
        unsigned char b25;            // 0x25
        unsigned char m_h1 : 1;       // 0x26 bit 0
        unsigned char m_h2 : 3;       // bits 1-3
        unsigned char m_h3 : 4;       // bits 4-7
        char* pszBuff;                // 0x28
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned int v);

        unsigned int Base : 5;        // 0x30
        unsigned int nPad30 : 27;
        const bool SignedValue : 1;   // 0x34 bit 0
        bool IsLongLong : 1;          // bit 1
        bool nPad34 : 6;              // bits 2-7
        __int64 Value;                // 0x38
        char Buff[29];                // 0x40
    };
}

// src: PC_PDB_2019 0x1421b5860
Scaleform::LongFormatter::LongFormatter(unsigned int v) :
    Formatter(), InitStruct(), NumericBase(), SignedValue(false)
{
    Base = 10;
    IsLongLong = false;
    pVTable = &DAT_142ec4110;
    pInitStructVTable = &DAT_142ec4190;
    Value = v;
    pszBuff = &Buff[28];
    *pszBuff = 0;
}
}   // namespace f4m_1421b5860

// @f4 0x1421b58d0
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:629
namespace f4m_1421b58e0 {
// src: PC_PDB_2019 0x1421b58e0

extern "C" char DAT_142ec3f90[];
extern "C" char DAT_142ec4110[];
extern "C" char DAT_142ec4190[];

union Bits26 {
    uint8_t raw;
    struct { uint8_t bit0 : 1; uint8_t bits1_3 : 3; uint8_t bits4_7 : 4; } bits;
};

union Bits34 {
    uint8_t raw;
    struct { uint8_t bit0 : 1; uint8_t bit1 : 1; uint8_t bits2_7 : 6; } bits;
};

struct LongFormatterLayout {
    void* volatile vptr;           // 0x00
    uint64_t volatile reserved08;  // 0x08
    uint8_t volatile reserved10;   // 0x10
    uint8_t pad11[7];              // 0x11
    void* stringVptr;              // 0x18
    uint32_t volatile flags20;     // 0x20
    uint8_t field24;               // 0x24
    uint8_t field25;               // 0x25
    uint8_t volatile field26;      // 0x26
    uint8_t pad27;                 // 0x27
    void* volatile bufferPtr;      // 0x28
    uint32_t volatile flags30;     // 0x30
    uint8_t volatile field34;      // 0x34
    uint8_t pad35[3];              // 0x35
    int64_t Value;                 // 0x38
    char Buff[29];                 // 0x40
};

LongFormatterLayout* Scaleform_LongFormatter_ctor_6(LongFormatterLayout* self, long v)
{
    self->vptr = DAT_142ec3f90;
    self->reserved08 = 0;
    self->reserved10 = 0;

    Bits26 b26;
    b26.raw = self->field26;

    self->flags20 &= 0xfffffc21u;
    self->field24 &= 0xa0;
    self->flags20 |= 0x21u;
    self->field24 |= 0x20;
    b26.bits.bits1_3 = 0;
    b26.bits.bit0 = 1;

    self->field25 = 0;
    self->bufferPtr = NULL;
    self->field26 = b26.raw;

    self->flags30 &= 0xffffffea;
    self->flags30 |= 0x0a;

    self->vptr = DAT_142ec4110;
    self->stringVptr = DAT_142ec4190;

    Bits34 b34;
    b34.raw = self->field34;
    b34.bits.bit1 = 0;
    b34.bits.bit0 = 1;
    self->field34 = b34.raw;

    self->Value = static_cast<int64_t>(static_cast<int32_t>(v));

    char* const end = &self->Buff[28];
    self->bufferPtr = end;
    *end = 0;
    return self;
}
}   // namespace f4m_1421b58e0

// @f4 0x1421b5950
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:639
namespace f4m_1421b5960 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: Scaleform/Kernel/SF_MsgFormat.cpp
namespace Scaleform
{
    // vtables in the game's read-only data
    extern const void* DAT_142ec3f90;   // Formatter
    extern const void* DAT_142ec4110;   // LongFormatter_1421b5960
    extern const void* DAT_142ec4190;   // String::InitStruct

    class MsgFormat
    {
    public:
        MsgFormat() {}
    };

    class Formatter
    {
    public:
        Formatter()
        {
            pFormat = 0;
            bFlag = 0;
            pVTable = &DAT_142ec3f90;
        }

        const void* pVTable;          // 0
        const MsgFormat* pFormat;     // 8
        unsigned char bFlag;          // 0x10
    };

    class String
    {
    public:
        class InitStruct
        {
        public:
            InitStruct()
            {
                // vtable set by the derived constructor
            }

            const void* pInitStructVTable;   // 0 (at 0x18 in LongFormatter_1421b5960)
        };
    };

    class NumericBase
    {
    public:
        NumericBase()
        {
            m_f2 = 0;
            m_g2 = 0;
            m_f1 = 0x21;
            m_g1 = 0x20;
            b25 = 0;
            pszBuff = 0;
            m_h1 = 1;
            m_h2 = 0;
        }

        unsigned int m_f1 : 6;        // 0x20 bits 0-5
        unsigned int m_f2 : 4;        // bits 6-9
        unsigned int m_f3 : 22;       // bits 10-31
        unsigned char m_g1 : 6;       // 0x24 bits 0-5
        unsigned char m_g2 : 1;       // bit 6
        unsigned char m_g3 : 1;       // bit 7
        unsigned char b25;            // 0x25
        unsigned char m_h1 : 1;       // 0x26 bit 0
        unsigned char m_h2 : 3;       // bits 1-3
        unsigned char m_h3 : 4;       // bits 4-7
        char* pszBuff;                // 0x28
    };

    class LongFormatter_1421b5960 : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter_1421b5960(unsigned int v);

        unsigned int Base : 5;        // 0x30
        unsigned int nPad30 : 27;
        const bool SignedValue : 1;   // 0x34 bit 0
        bool IsLongLong : 1;          // bit 1
        bool nPad34 : 6;              // bits 2-7
        __int64 Value;                // 0x38
        char Buff[29];                // 0x40
    };
}

// src: PC_PDB_2019 0x1421b5960
Scaleform::LongFormatter_1421b5960::LongFormatter_1421b5960(unsigned int v) :
    Formatter(), InitStruct(), NumericBase(), SignedValue(false)
{
    Base = 10;
    IsLongLong = false;
    pVTable = &DAT_142ec4110;
    pInitStructVTable = &DAT_142ec4190;
    Value = v;
    pszBuff = &Buff[28];
    *pszBuff = 0;
}
}   // namespace f4m_1421b5960

// @f4 0x1421b59d0
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:650
namespace f4m_1421b59e0 {
extern const void* DAT_142ec3f90;
extern const void* DAT_142ec4110;
extern const void* DAT_142ec4190;

namespace Scaleform
{

class MsgFormat;

class Formatter
{
public:
    Formatter()
        : vftable(&DAT_142ec3f90)
        , pMsgFormat(0)
        , Converted(0)
    {
    }

    const void* vftable;
    MsgFormat* pMsgFormat;
    uint8_t Converted;
};

class String
{
public:
    struct InitStruct
    {
        const void* vftable;
    };
};

class NumericBase
{
public:
    NumericBase()
        : Precision(1)
        , Width(1)
        , Flags24(0x20)
        , PrefixChar(0)
        , R0(1)
        , R1(0)
        , R2(0)
        , R3(0)
        , ValueStr(0)
    {
    }

    uint32_t Precision : 5;
    uint32_t Width : 5;
    uint32_t Unused0 : 22;
    uint8_t Flags24 : 7;
    uint8_t Unused1 : 1;
    uint8_t PrefixChar;
    bool R0 : 1;
    bool R1 : 1;
    bool R2 : 1;
    bool R3 : 1;
    char* ValueStr;
};

class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
{
public:
    LongFormatter(__int64 v);

    unsigned int Base : 5;
    unsigned int Unused5 : 27;
    const bool SignedValue : 1;
    bool IsLongLong : 1;
    const __int64 Value;
    char Buff[29];
};

// src: PC_PDB_2019 0x1421b59e0
LongFormatter::LongFormatter(__int64 v)
    : Base(10)
    , SignedValue(true)
    , IsLongLong(true)
    , Value(v)
{
    Formatter::vftable = &DAT_142ec4110;
    String::InitStruct::vftable = &DAT_142ec4190;
    ValueStr = &Buff[sizeof(Buff) - 1];
    *ValueStr = '\0';
}

}
}   // namespace f4m_1421b59e0

// @f4 0x1421b5a40
// Scaleform::LongFormatter::LongFormatter   sf_msgformat.cpp:660
namespace f4m_1421b5a50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int32_t m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    unsigned char m26; // +0x26
    uint8_t pad27[0x1];
    void* m28; // +0x28
    int m30; // +0x30
    unsigned char m34; // +0x34
    char pad35[0x3];
    void* m38; // +0x38
    uint8_t pad40[0x1c];
    unsigned char m5c; // +0x5c
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_142ec3f90[];
extern unsigned char DAT_142ec4110[];
extern unsigned char DAT_142ec4190[];

Object* Scaleform_LongFormatter_ctor_7(Object* apArg1, void* apArg2)
{
    apArg1->m0 = DAT_142ec3f90;
    (&apArg1->m8)[0] = 0;
    apArg1->m10 = 0;
    int value = (&apArg1->m26)[0];
    apArg1->m20 &= -0x3df;
    apArg1->m24 &= -0x60;
    apArg1->m20 |= 0x21;
    apArg1->m24 |= 0x20;
    (&apArg1->m25)[0] = 0;
    apArg1->m28 = 0;
    (&apArg1->m26)[0] = (value & 0xf1) | 1;
    apArg1->m30 &= -0x16;
    (&apArg1->m34)[0] &= -2;
    apArg1->m30 |= 0xa;
    apArg1->m34 |= 2;
    (&apArg1->m0)[0] = DAT_142ec4110;
    (&apArg1->m38)[0] = apArg2;
    apArg1->m18 = DAT_142ec4190;
    (&apArg1->m28)[0] = &apArg1->m5c;
    Object2* sub = (Object2*)&apArg1->m5c;
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5a50

// @f4 0x1421b5ac0
// Scaleform::MemPoolImmediateFree::MemPoolImmediateFree   sf_stackmempool.h:36
namespace f4m_1421b5ad0 {
// src: PC_PDB_2019 0x1421b5ad0

namespace Scaleform
{

class MemoryHeap;

struct MemPoolImmediateFree
{
    MemPoolImmediateFree(MemoryHeap *pheap);

    MemoryHeap *pHeap;   // 0x00
};

MemPoolImmediateFree::MemPoolImmediateFree(MemoryHeap *pheap)
    : pHeap(pheap)
{
}

}   // namespace Scaleform
}   // namespace f4m_1421b5ad0

// @f4 0x1421b5ad0
// Scaleform::MsgFormat::MsgFormat   sf_msgformat.cpp:1531
namespace f4m_1421b5ae0 {
// Scaleform::MsgFormat vftable
extern const void* const DAT_142ec42b0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;
    class LocaleProvider;

    class String
    {
    public:
        class InitStruct
        {
        public:
            virtual ~InitStruct();
        };
    };

    class MemPoolImmediateFree
    {
    public:
        MemPoolImmediateFree(MemoryHeap* pheap = 0) : pHeap(pheap) {}

        MemoryHeap* pHeap;
    };

    template <UPInt N, UPInt Align, class Base>
    class StackMemPool : public Base
    {
    public:
        StackMemPool(MemoryHeap* pheap = 0) : Base(pheap)
        {
            BuffPtr = (char*)((((UPInt)Buff - 1) & ~(Align - 1)) + Align);
            BuffSize = Buff + sizeof(Buff) - BuffPtr;
        }

        char Buff[N];
        char* BuffPtr;
        UPInt BuffSize;
    };

    template <class T>
    class ArrayPOD
    {
    public:
        ArrayPOD() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // The game's MsgFormat vftable (DAT_142ec42b0) has no symbol-map name, so the ctors store it by hand.
    class __declspec(novtable) MsgFormat : public String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr
            };

            DataType Type;
            struct SinkDataType
            {
                void* p0;
                void* p1;
            } SinkData;
        };

        struct fmt_record
        {
            void* p0;
            void* p1;
            void* p2;
        };

        template <class T, int N, class D>
        class StackArray
        {
        public:
            StackArray() : Size(0) {}

            UPInt Size;
            D Values;
            T Static[N];
        };

        MsgFormat(const Sink& r);
        MsgFormat(const Sink& r, const LocaleProvider& loc);

        unsigned char EscapeChar;
        unsigned char FirstArgNum;
        unsigned short NonPosParamNum;
        unsigned short UnboundFmtrInd;
        UPInt StrSize;
        __int64 DataInd;
        const LocaleProvider* pLocaleProvider;
        const Sink Result;
        StackArray<fmt_record, 16, ArrayPOD<fmt_record> > Data;
        StackMemPool<512, 8, MemPoolImmediateFree> MemPool;
    };

    // src: PC_PDB_2019 0x1421b5ae0
    MsgFormat::MsgFormat(const Sink& r)
        : EscapeChar('%'), FirstArgNum((*reinterpret_cast<const void* const**>(this) = DAT_142ec42b0, 0)), NonPosParamNum(0), UnboundFmtrInd((unsigned short)-1),
          StrSize(0), pLocaleProvider(0), Result(r)
    {
    }
}
}   // namespace f4m_1421b5ae0

// @f4 0x1421b5b60
// Scaleform::MsgFormat::MsgFormat   sf_msgformat.cpp:1537
namespace f4m_1421b5b70 {
// Scaleform::MsgFormat vftable
extern const void* const DAT_142ec42b0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;
    class LocaleProvider;

    class String
    {
    public:
        class InitStruct
        {
        public:
            virtual ~InitStruct();
        };
    };

    class MemPoolImmediateFree
    {
    public:
        MemPoolImmediateFree(MemoryHeap* pheap = 0) : pHeap(pheap) {}

        MemoryHeap* pHeap;
    };

    template <UPInt N, UPInt Align, class Base>
    class StackMemPool : public Base
    {
    public:
        StackMemPool(MemoryHeap* pheap = 0) : Base(pheap)
        {
            BuffPtr = (char*)((((UPInt)Buff - 1) & ~(Align - 1)) + Align);
            BuffSize = Buff + sizeof(Buff) - BuffPtr;
        }

        char Buff[N];
        char* BuffPtr;
        UPInt BuffSize;
    };

    template <class T>
    class ArrayPOD
    {
    public:
        ArrayPOD() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // The game's MsgFormat vftable (DAT_142ec42b0) has no symbol-map name, so the ctors store it by hand.
    class __declspec(novtable) MsgFormat : public String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr
            };

            DataType Type;
            struct SinkDataType
            {
                void* p0;
                void* p1;
            } SinkData;
        };

        struct fmt_record
        {
            void* p0;
            void* p1;
            void* p2;
        };

        template <class T, int N, class D>
        class StackArray
        {
        public:
            StackArray() : Size(0) {}

            UPInt Size;
            D Values;
            T Static[N];
        };

        MsgFormat(const Sink& r);
        MsgFormat(const Sink& r, const LocaleProvider& loc);

        unsigned char EscapeChar;
        unsigned char FirstArgNum;
        unsigned short NonPosParamNum;
        unsigned short UnboundFmtrInd;
        UPInt StrSize;
        __int64 DataInd;
        const LocaleProvider* pLocaleProvider;
        const Sink Result;
        StackArray<fmt_record, 16, ArrayPOD<fmt_record> > Data;
        StackMemPool<512, 8, MemPoolImmediateFree> MemPool;
    };

    // src: PC_PDB_2019 0x1421b5b70
    MsgFormat::MsgFormat(const Sink& r, const LocaleProvider& loc)
        : EscapeChar('%'), FirstArgNum((*reinterpret_cast<const void* const**>(this) = DAT_142ec42b0, 0)), NonPosParamNum(0), UnboundFmtrInd((unsigned short)-1),
          StrSize(0), pLocaleProvider(&loc), Result(r)
    {
    }
}
}   // namespace f4m_1421b5b70

// @f4 0x1421b5bf0
// Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeRef::NodeRef   sf_hash.h:1137
namespace f4m_1421b5c00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* HashNode_NodeRef_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_1421b5c00

// @f4 0x1421b5c00
// Scaleform::NumericBase::NumericBase   sf_msgformat.cpp:429
namespace f4m_1421b5c10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{

class NumericBase
{
public:
    unsigned int Precision : 5;
    unsigned int Width : 5;
    char PrefixChar : 7;
    char SeparatorChar : 7;
    bool ShowSign : 1;
    bool BigLetters : 1;
    bool BlankPrefix : 1;
    bool AlignLeft : 1;
    bool SharpSign : 1;
    char* ValueStr;
};

}

Scaleform::NumericBase* Scaleform_NumericBase_ctor(Scaleform::NumericBase* object)
{
    object->Precision = 1;
    object->Width = 1;
    object->PrefixChar = 32;
    object->SeparatorChar = 0;
    object->ShowSign = false;
    object->BigLetters = true;
    object->BlankPrefix = false;
    object->AlignLeft = false;
    object->SharpSign = false;
    object->ValueStr = nullptr;
    return object;
}
}   // namespace f4m_1421b5c10

// @f4 0x1421b5c30
// Scaleform::ResourceFormatter::ResourceFormatter   sf_msgformat.cpp:1446
namespace f4m_1421b5c40 {
extern uint8_t DAT_142ec4230;

struct Source_1421b5c40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Provider_1421b5c40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18();
};

struct Owner_1421b5c40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Provider_1421b5c40* provider;
};

struct Result_1421b5c40 {
    void* vtable;
    void* unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* value;
    uint64_t unk38;
    uint64_t unk40;
};

Result_1421b5c40* Scaleform_ResourceFormatter_ctor(Result_1421b5c40* result, Owner_1421b5c40* owner, Source_1421b5c40* source)
{
    result->unk08 = owner;
    result->unk10 = 0;
    result->vtable = &DAT_142ec4230;
    result->unk18 = source->unk00;
    result->unk20 = source->unk08;
    result->unk28 = source->unk10;
    result->value = 0;
    result->unk38 = 0;
    result->unk40 = 0;
    result->value = (void*)source->unk10;
    if (result->value == 0)
    {
        Provider_1421b5c40* provider = owner->provider;
        if (provider != 0)
            result->value = provider->unk18();
    }
    return result;
}
}   // namespace f4m_1421b5c40

// @f4 0x1421b5ca0
// Scaleform::StrFormatter::StrFormatter   sf_msgformat.cpp:259
namespace f4m_1421b5cb0 {
extern uint8_t DAT_142ec4010[];

uint64_t * Scaleform_StrFormatter_ctor(uint64_t *argument1,uint64_t argument2,uint64_t *argument3)
{
  argument1[1] = argument2;
  *(uint8_t *)(argument1 + 2) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec4010);
  argument1[3] = (*argument3 & 0xfffffffffffffffc) + 0xc;
  argument1[4] = *(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff;
  return argument1;
}
}   // namespace f4m_1421b5cb0

// @f4 0x1421b5ce0
// Scaleform::StrFormatter::StrFormatter   sf_msgformat.cpp:253
namespace f4m_1421b5cf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
    void* m20;
};

struct Object2
{
    void* m0;
    void* m8;
};

extern void* DAT_142ec4010;

Object* Scaleform_StrFormatter_ctor_2(Object* apArg1, Object2* apArg2, Object2* apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    ((void**)apArg1)[0] = &DAT_142ec4010;
    apArg1->m18 = apArg3->m0;
    apArg1->m20 = apArg3->m8;
    return apArg1;
}
}   // namespace f4m_1421b5cf0

// @f4 0x1421b5d10
// Scaleform::StrFormatter::StrFormatter   sf_msgformat.cpp:247
namespace f4m_1421b5d20 {
extern "C" uint8_t DAT_142ec4010;

struct String_1421b5d20
{
    void* vtable;        
    void* unk08;         
    uint8_t unk10;       
    uint8_t unk11[7];    
    const char* text;    
    uint64_t length;     
};

String_1421b5d20* Scaleform_StrFormatter_ctor_3(String_1421b5d20* self, void* arg, const char* text)
{
    self->vtable = &DAT_142ec4010;
    self->unk08 = arg;
    self->unk10 = 0;
    (&self->text)[0] = text;

    if (text != 0)
    {
        self->length = strlen(text);
    }
    else
    {
        self->length = 0;
    }

    return self;
}
}   // namespace f4m_1421b5d20

// @f4 0x1421b5d50
// Scaleform::StrFormatter::StrFormatter   sf_msgformat.cpp:241
namespace f4m_1421b5d60 {
extern uint8_t DAT_142ec4010[];

uint64_t * Scaleform_StrFormatter_ctor_4(uint64_t *argument1,uint64_t *argument2)
{
  argument1[1] = 0;
  *(uint8_t *)(argument1 + 2) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec4010);
  argument1[3] = (*argument2 & 0xfffffffffffffffc) + 0xc;
  argument1[4] = *(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff;
  return argument1;
}
}   // namespace f4m_1421b5d60

// @f4 0x1421b5da0
// Scaleform::StrFormatter::StrFormatter   sf_msgformat.cpp:236
namespace f4m_1421b5db0 {
struct StringDataPtr;

struct StringDataPtr
{
    uint64_t ptr;
    uint64_t ptr2;
};

struct StrFormatter;

struct StrFormatter
{
    uint64_t m0;
    uint64_t m8;
    uint8_t m10;
    uint8_t pad11[0x7];
    uint64_t m18;
    uint64_t m20;
};

extern uint64_t DAT_142ec4010;

StrFormatter* Scaleform_StrFormatter_ctor_5(StrFormatter* apArg1, const StringDataPtr& apArg2)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    ((void**)apArg1)[0] = &DAT_142ec4010;
    apArg1->m18 = apArg2.ptr;
    apArg1->m20 = apArg2.ptr2;
    return apArg1;
}
}   // namespace f4m_1421b5db0

// @f4 0x1421b5dd0
// Scaleform::StrFormatter::StrFormatter   sf_msgformat.cpp:231
namespace f4m_1421b5de0 {
struct StrFormatter;

struct StrFormatter
{
    void* m0;
    void* m8;
    unsigned char m10;
    uint8_t pad11[0x7];
    const char* m18;
    __int64 m20;
};

extern unsigned char DAT_142ec4010[];
extern "C" unsigned __int64 __cdecl strlen(const char*);

StrFormatter* Scaleform_StrFormatter_ctor_6(StrFormatter* apThis, const char* v)
{
    apThis->m8 = 0;
    apThis->m0 = DAT_142ec4010;
    apThis->m10 = 0;
    (&apThis->m18)[0] = v;
    apThis->m20 = v ? (__int64)strlen(v) : 0;
    return apThis;
}
}   // namespace f4m_1421b5de0

// @f4 0x1421b5e10
// Scaleform::SwitchFormatter::SwitchFormatter   sf_msgformat.cpp:91
namespace f4m_1421b5e20 {
extern uint8_t DAT_142ec42c0;

struct Object1421b5e20_1421b5e20
{
    void* vtable;            
    void* owner;             
    uint8_t flag;            
    uint32_t unk14;          
    uint32_t value;          
    uint64_t slots[5];       
};

Object1421b5e20_1421b5e20* Scaleform_SwitchFormatter_ctor(Object1421b5e20_1421b5e20* object, void* owner, uint32_t* source)
{
    object->owner = owner;
    object->flag = 0;
    object->vtable = &DAT_142ec42c0;
    object->value = *source;
    for (uint32_t i = 0; i < 5; ++i)
        object->slots[i] = 0;
    return object;
}
}   // namespace f4m_1421b5e20

// @f4 0x1421b5e50
// Scaleform::FmtResource::TAttrs::TAttrs   sf_msgformat.h:67
namespace f4m_1421b5e60 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};


Object* FmtResource_TAttrs_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1421b5e60

// @f4 0x1421b5e60
// Scaleform::ResourceFormatter::ValueType::ValueType   sf_msgformat.cpp:1416
namespace f4m_1421b5e70 {
// src: PC_PDB_2019 0x1421b5e70 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct Scaleform_ResourceFormatter_ValueType_ResourceTy_ce9c
{
    uint64_t unk00;   // 00
};

namespace Scaleform {
namespace ResourceFormatter {
class ValueType
{
public:
    ValueType(int);

    Scaleform_ResourceFormatter_ValueType_ResourceTy_ce9c Resource;   // 00 Scaleform::ResourceFormatter::ValueType::ResourceType
    bool IsString;   // 08
    void* RC_Provider;   // 10 const Scaleform::ResouceProvider*
};
}
}


Scaleform::ResourceFormatter::ValueType::ValueType(int rc)
    : IsString(true)
{
    RC_Provider = 0;
    Resource.unk00 = (uint64_t)rc;
}
}   // namespace f4m_1421b5e70

// @f4 0x1421b5e80
// Scaleform::ResourceFormatter::ValueType::ValueType   sf_msgformat.cpp:1423
namespace f4m_1421b5e90 {
// src: PC_PDB_2019 0x1421b5e90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { class ResouceProvider; }

struct Scaleform_ResourceFormatter_ValueType_ResourceTy_5e0
{
    uint64_t unk00;   // 00
};

namespace Scaleform {
namespace ResourceFormatter {
class ValueType
{
public:
    ValueType(int, Scaleform::ResouceProvider const&);

    Scaleform_ResourceFormatter_ValueType_ResourceTy_5e0 Resource;   // 00 Scaleform::ResourceFormatter::ValueType::ResourceType
    bool IsString;   // 08
    void* RC_Provider;   // 10 const Scaleform::ResouceProvider*
};
}
}


Scaleform::ResourceFormatter::ValueType::ValueType(int rc, Scaleform::ResouceProvider const& provider)
    : IsString(true)
{
    RC_Provider = (void*)&provider;
    Resource.unk00 = (uint64_t)rc;
}
}   // namespace f4m_1421b5e90

// @f4 0x1421b5ea0
// Scaleform::ResourceFormatter::ValueType::ValueType   sf_msgformat.cpp:1430
namespace f4m_1421b5eb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class ResouceProvider;

namespace ResourceFormatter {

class ValueType
{
public:
    typedef const char* ResourceType;

    ResourceType Resource;
    bool IsString;
    const ResouceProvider* RC_Provider;
};

}

}

Scaleform::ResourceFormatter::ValueType* ResourceFormatter_ValueType_ctor(
    Scaleform::ResourceFormatter::ValueType* const object,
    const char* rc)
{
    object->IsString = true;
    object->RC_Provider = nullptr;
    object->Resource = rc;
    return object;
}
}   // namespace f4m_1421b5eb0

// @f4 0x1421b5ec0
// Scaleform::ResourceFormatter::ValueType::ValueType   sf_msgformat.cpp:1437
namespace f4m_1421b5ed0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


Object* ResourceFormatter_ValueType_ctor_2(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = 1;
    apArg1->m10 = apArg3;
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421b5ed0

// @f4 0x1421b5ed0
// Scaleform::ResourceFormatter::ValueType::ValueType   sf_msgformat.cpp:1402
namespace f4m_1421b5ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


Object* ResourceFormatter_ValueType_ctor_3(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421b5ee0

// @f4 0x1421b5ef0
// Scaleform::ResourceFormatter::ValueType::ValueType   sf_msgformat.cpp:1409
namespace f4m_1421b5f00 {
// src: PC_PDB_2019 0x1421b5f00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { class ResouceProvider; }

struct Scaleform_ResourceFormatter_ValueType_ResourceTy_ed65
{
    uint64_t unk00;   // 00
};

namespace Scaleform {
namespace ResourceFormatter {
class ValueType
{
public:
    ValueType(unsigned __int64, Scaleform::ResouceProvider const&);

    Scaleform_ResourceFormatter_ValueType_ResourceTy_ed65 Resource;   // 00 Scaleform::ResourceFormatter::ValueType::ResourceType
    bool IsString;   // 08
    void* RC_Provider;   // 10 const Scaleform::ResouceProvider*
};
}
}


Scaleform::ResourceFormatter::ValueType::ValueType(unsigned __int64 rc, Scaleform::ResouceProvider const& provider)
    : IsString(false)
{
    RC_Provider = (void*)&provider;
    Resource.unk00 = (uint64_t)rc;
}
}   // namespace f4m_1421b5f00

// @f4 0x1421b5f00
// Scaleform::SwitchFormatter::ValueType::ValueType   sf_msgformat.cpp:57
namespace f4m_1421b5f10 {
namespace Scaleform {
namespace SwitchFormatter {

class ValueType {
public:
    int Value;

    ValueType(int value);
};

} // namespace SwitchFormatter
} // namespace Scaleform

// src: PC_PDB_2019 0x1421b5f10
Scaleform::SwitchFormatter::ValueType::ValueType(int value)
    : Value(value)
{
}
}   // namespace f4m_1421b5f10

// @f4 0x1421b5f10
// Scaleform::MsgFormat::fmt_record::fmt_record   sf_msgformat.h:1080
namespace f4m_1421b5f20 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* MsgFormat_fmt_record_ctor(Object* apArg1, int apArg2, Object2* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3->m0;
    apArg1->m10 = apArg3->m8;
    return apArg1;
}
}   // namespace f4m_1421b5f20

// @f4 0x1421b5f30
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Scaleform::ArrayD
namespace f4m_1421b5f40 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        Scaleform_Memory_pGlobalHeap->unknown060(data);
}
}   // namespace f4m_1421b5f40

// @f4 0x1421b5f50
// Scaleform::ArrayData<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::MsgFormat::fmt_record,Scalefo
namespace f4m_1421b5f60 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        Scaleform_Memory_pGlobalHeap->unknown060(data);
}
}   // namespace f4m_1421b5f60

// @f4 0x1421b5f70
// Scaleform::ArrayDataBase<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::MsgFormat::fmt_record   sf_array.h:94
namespace f4m_1421b5f80 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        Scaleform_Memory_pGlobalHeap->unknown060(data);
}
}   // namespace f4m_1421b5f80

// @f4 0x1421b5f90
// Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record,2,Scaleform::ArrayDefaultPolicy>::~ArrayPOD<Scaleform::MsgFormat::fmt_record,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_1421b5fa0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(char* data);
};

struct StringBuffer
{
    char* pData;
    uint64_t Size;
    uint64_t BufferSize;
    uint64_t GrowSize;
    bool LengthIsSize;
    uint8_t unknown021[0x07];
    MemoryHeap* pHeap;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayPOD_dtor(StringBuffer* const object)
{
    char* data = object->pData;
    if (data != 0)
        Scaleform_Memory_pGlobalHeap->unknown060(data);
}
}   // namespace f4m_1421b5fa0

// @f4 0x1421b5fb0
// Scaleform::Hash<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int>,Scaleform::AllocatorGH<int,2>,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::Has   sf_hash.h:1284
namespace f4m_1421b5fc0 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x10];
};

struct Object
{
    Entry* buffer;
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
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421b5fc0

// @f4 0x1421b6010
// Scaleform::HashSet<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scalefor   sf_hash.h:919
namespace f4m_1421b6020 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x10];
};

struct Object
{
    Entry* buffer;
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
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421b6020

// @f4 0x1421b6070
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:202
namespace f4m_1421b6080 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x10];
};

struct Object
{
    Entry* buffer;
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
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421b6080

// @f4 0x1421b6110
// Scaleform::Formatter::~Formatter   sf_msgformat.cpp:171
namespace f4m_1421b6120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];

void* Scaleform_Formatter_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3f78;
    return DAT_142ec3f78;
}
}   // namespace f4m_1421b6120

// @f4 0x1421b6230
// Scaleform::SwitchFormatter::~SwitchFormatter
namespace f4m_1421b6240 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x10];
};

struct Object
{
    unsigned char* unknown000;
    uint8_t unknown008[0x18];
    Element* buffer;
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
    virtual void unknown060(Element* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec3f78[];

void Scaleform_SwitchFormatter_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
        object->unknown000 = DAT_142ec3f78;
    }
    else
    {
        object->unknown000 = DAT_142ec3f78;
    }
}
}   // namespace f4m_1421b6240

// @f4 0x1421b63b0
// Scaleform::BoolFormatter::`scalar deleting destructor'
namespace f4m_1421b63c0 {
void op_delete(void *object);

extern void *DAT_142ec3f78;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_BoolFormatter_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ec3f78;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1421b63c0

// @f4 0x1421b63e0
// Scaleform::DoubleFormatter::`scalar deleting destructor'
namespace f4m_1421b63f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char DAT_142eaf310[];
extern unsigned char DAT_142ec3f78[];
void op_delete(Object*, unsigned char);

void* Scaleform_DoubleFormatter_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = DAT_142eaf310;
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b63f0

// @f4 0x1421b6420
// Scaleform::FmtResource::`scalar deleting destructor'
namespace f4m_1421b6430 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];
void op_delete(Object*, unsigned char);

void* Scaleform_FmtResource_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6430

// @f4 0x1421b6450
// Scaleform::Formatter::`scalar deleting destructor'
namespace f4m_1421b6460 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];
void op_delete(Object*, unsigned char);

void* Scaleform_Formatter_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6460

// @f4 0x1421b6480
// Scaleform::LongFormatter::`scalar deleting destructor'
namespace f4m_1421b6490 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char DAT_142eaf310[];
extern unsigned char DAT_142ec3f78[];
void op_delete(Object*, unsigned char);

void* Scaleform_LongFormatter_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = DAT_142eaf310;
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6490

// @f4 0x1421b64c0
// Scaleform::MsgFormat::`scalar deleting destructor'
namespace f4m_1421b64d0 {
void op_delete(void*);
void Scaleform_MsgFormat_dtor(void*, int);

void* Scaleform_MsgFormat_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_MsgFormat_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421b64d0

// @f4 0x1421b64f0
// Scaleform::ResourceFormatter::`scalar deleting destructor'
namespace f4m_1421b6500 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];
void op_delete(Object*, unsigned char);

void* Scaleform_ResourceFormatter_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6500

// @f4 0x1421b6520
// Scaleform::StrFormatter::`scalar deleting destructor'
namespace f4m_1421b6530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];
void op_delete(Object*, unsigned char);

void* Scaleform_StrFormatter_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6530

// @f4 0x1421b6550
// Scaleform::SwitchFormatter::`scalar deleting destructor'
namespace f4m_1421b6560 {
void op_delete(void*);
void Scaleform_SwitchFormatter_dtor(void*, int);

void* Scaleform_SwitchFormatter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_SwitchFormatter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421b6560

// @f4 0x1421b6580
// Scaleform::Hash<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int>,Scaleform::AllocatorGH<int,2>,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::Has   sf_hash.h:1300
namespace f4m_1421b6590 {
namespace Scaleform
{
	class StringDataPtr { public: const char* pStr; size_t Size; };

	template <class C>
	class FixedSizeHash
	{
	public:
		static size_t SDBM_Hash(const void* data_in, size_t size, size_t seed = 5381)
		{
			const uint8_t* data = static_cast<const uint8_t*>(data_in);
			size_t h = seed;
			while (size > 0) {
				--size;
				h = (h * 65599) + data[size];
			}
			return h;
		}
		size_t operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
	};

	template <class T, int SID> struct AllocatorGH {};

	template <class C, class U, class HashF>
	struct HashNode
	{
		struct NodeRef
		{
			NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
			const C* pFirst;
			const U* pSecond;
		};
		struct NodeHashF {};
		struct NodeAltHashF {};
	};

	template <class N, class HashF> class HashsetCachedNodeEntry {};

	template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container> class Hash;

	template <class C, class HashF, class AltHashF, class Allocator, class Entry>
	class HashSetBase
	{
		template <class C1, class U1, class H1, class A1, class N1, class E1, class S1> friend class Hash;

	private:
		template <class CRef> void add(void* pheapAddr, const CRef& key, size_t hashValue);

	public:
		void* pTable;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry>
	class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {};

	template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
	class Hash
	{
	public:
		typedef HashNodeT NodeType;
		void Add(const C& key, const U& value);
		Container mHash;
	};

	typedef HashNode<int, StringDataPtr, FixedSizeHash<int> > IntStrNode;
	typedef HashsetCachedNodeEntry<IntStrNode, IntStrNode::NodeHashF> IntStrEntry;
	typedef HashSet<IntStrNode, IntStrNode::NodeHashF, IntStrNode::NodeAltHashF, AllocatorGH<int, 2>, IntStrEntry> IntStrSet;

	// src: PC_PDB_2019 0x1421b6590
	template <>
	void Hash<int, StringDataPtr, FixedSizeHash<int>, AllocatorGH<int, 2>, IntStrNode, IntStrEntry, IntStrSet>::Add(const int& key, const StringDataPtr& value)
	{
		IntStrNode::NodeRef e(key, value);
		mHash.add(this, e, FixedSizeHash<int>()(key));
	}
}
}   // namespace f4m_1421b6590

// @f4 0x1421b65d0
// Scaleform::MsgFormat::AddFormatterRecord   sf_msgformat.cpp:1572
namespace f4m_1421b65e0 {
// src: PC_PDB_2019 0x1421b65e0 (Scaleform/Kernel/SF_MsgFormat.cpp)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class Formatter;

template <class T, int SID> struct AllocatorGH_POD {};
struct ArrayDefaultPolicy {};

// src: Scaleform SDK (ArrayDataBase: Data, Size, Policy capacity)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Capacity >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Capacity)
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        Data[Size - 1] = val;
    }

    T* Data;
    UPInt Size;
    UPInt Capacity;
};

class MsgFormat
{
public:
    enum ERecType { eStrType, eParamStrType, eFmtType };

    struct str_ptr
    {
        const char* Str;
        UByte Len;
    };

    struct fmt_ptr
    {
        Formatter* Formatter;
        bool Allocated;
    };

    union RecValue
    {
        str_ptr String;
        fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        fmt_record(ERecType type, const RecValue& value) : RecType(type), Value(value) {}

        ERecType RecType;
        RecValue Value;
    };

    template <class T, UPInt N, class A>
    class StackArray
    {
    public:
        void PushBack(const T& val)
        {
            if (Size < N)
                Static[Size] = val;
            else
                Dynamic.PushBack(val);
            ++Size;
        }

        UPInt Size;
        A Dynamic;
        T Static[N];
    };

    void AddFormatterRecord(Formatter* f, bool allocated);

    void* InitStructVtable;
    UByte EscapeChar;
    UByte FirstArgNum;
    unsigned short NonPosParamNum;
    unsigned short UnboundFmtrInd;
    UPInt StrSize;
    __int64 DataInd;
    const void* pLocaleProvider;
    void* ResultSink[3];
    StackArray<fmt_record, 16, ArrayDataBase<fmt_record, AllocatorGH_POD<fmt_record, 2>, ArrayDefaultPolicy> > Data;
};

void MsgFormat::AddFormatterRecord(Formatter* f, bool allocated)
{
    RecValue rv;
    rv.Formatter.Formatter = f;
    rv.Formatter.Allocated = allocated;
    Data.PushBack(fmt_record(eFmtType, rv));
}

}
}   // namespace f4m_1421b65e0

// @f4 0x1421b66b0
// Scaleform::MsgFormat::AddStringRecord   sf_msgformat.cpp:1563
namespace f4m_1421b66c0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b66c0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
public:
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void DestructArray(T*, UPInt) {}
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetCapacity()    const      { return Capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
public:
    struct InitStruct
    {
        virtual ~InitStruct() ;
    };
};
class StringDataPtr
{
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
class FormatterFactory
{
};
class LocaleProvider : public FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    class Sink
    {
    private:
        enum DataType {tStr, tStrBuffer, tDataPtr};
        struct StrDataType
        {
            const char*     pStr;
            UPInt           Size;
        };
        union SinkDataType
        {
        public:
            SinkDataType(String& str)
                : pStr(&str)
            {
            }
            SinkDataType(StringBuffer& buffer)
                : pStrBuffer(&buffer)
            {
            }
            SinkDataType(const StringDataPtr& strData)
            {
                DataPtr.pStr = strData.ToCStr();
                DataPtr.Size = strData.GetSize();
            }
        public:
            String*         pStr;
            StringBuffer*   pStrBuffer;
            StrDataType     DataPtr;
        };
        DataType            Type;
        SinkDataType        SinkData;
    };
private:
    enum ERecType {eStrType, eParamStrType, eFmtType};
    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
    };
    struct fmt_ptr
    {
    };
    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };
    class fmt_record
    {
    public:
        fmt_record(ERecType type, const fmt_value& value)
        : RecType(type)
        , RecValue(value)
        {
        }
    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };
private:
    void AddStringRecord(const StringDataPtr& str);
private:
    template <typename T, UPInt SS = 8, class DA = Array<T> >
    class StackArray
    {
    public:
        typedef T       ValueType;
    public:
        void PushBack(const ValueType& val)
        {
            if (Size < SS)
                * reinterpret_cast<ValueType*>(StaticArray + Size * sizeof(T)) = val;
            else
                DynamicArray.PushBack(val);
            ++Size;
        }
    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };
private:
    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;
    UInt8                   EscapeChar;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;
    DataType                Data;
};
}
namespace Scaleform {
void MsgFormat::AddStringRecord(const StringDataPtr& str)
{
    fmt_value value;
    value.String.Str = str.ToCStr();
    value.String.Len = static_cast<unsigned char>(str.GetSize());
    Data.PushBack(fmt_record(eStrType, value));
}
}
}   // namespace f4m_1421b66c0

// @f4 0x1421b67a0
// Scaleform::AppendCharLeft   sf_msgformat.cpp:401
namespace f4m_1421b67b0 {
int Scaleform_UTF8Util_GetEncodeCharSize(uint32_t codepoint);
void Scaleform_UTF8Util_EncodeChar(char* dest, uint64_t* outLength, uint32_t codepoint);

char* Scaleform_AppendCharLeft(char* buffer, char* end, uint32_t codepoint)
{
    if (codepoint != 0)
    {
        int length = Scaleform_UTF8Util_GetEncodeCharSize(codepoint);
        char* start = end - length;
        if (buffer > start)
            return 0;

        uint64_t written = 0;
        Scaleform_UTF8Util_EncodeChar(start, &written, codepoint);
        end = start;
    }

    return end;
}
}   // namespace f4m_1421b67b0

// @f4 0x1421b6810
// Scaleform::DoubleFormatter::AppendSignCharLeft   sf_msgformat.cpp:1380
namespace f4m_1421b6820 {
struct Formatter_1421b6820;

struct Source_1421b6820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Inner_1421b6820 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct Formatter_1421b6820 {
    uint64_t unk00;
    Source_1421b6820* source;   
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    char* cursor;               
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};
char* Scaleform_AppendCharLeft(char*,char*,uint32_t);

void Scaleform_DoubleFormatter_AppendSignCharLeft(Formatter_1421b6820* self, uint8_t plus, uint8_t minus)
{
    Source_1421b6820* source = self->source;
    if (source != 0)
    {
        Inner_1421b6820* inner = (Inner_1421b6820*)source->unk20;
        if (inner != 0)
        {
            uint8_t* info = (uint8_t*)inner->unk10();
            if (plus)
            {
                self->cursor = Scaleform_AppendCharLeft((char*)&self->unk48, self->cursor, *(uint32_t*)(info + 0x24));
                return;
            }
            if (minus)
            {
                self->cursor = Scaleform_AppendCharLeft((char*)&self->unk48, self->cursor, *(uint32_t*)(info + 0x20));
                return;
            }
            return;
        }
    }

    if (plus)
    {
        char* cursor = --self->cursor;
        *cursor = '-';
        return;
    }
    if (minus)
    {
        char* cursor = --self->cursor;
        *cursor = '+';
    }
}
}   // namespace f4m_1421b6820

// @f4 0x1421b68e0
// Scaleform::LongFormatter::AppendSignCharLeft   sf_msgformat.cpp:950
namespace f4m_1421b68f0 {
struct Source_1421b68f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct Inner_1421b68f0 {
    uint8_t unk00[0x20];
    Source_1421b68f0* source;
};

struct Value_1421b68f0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct Formatter_1421b68f0 {
    uint8_t unk00[0x08];
    Inner_1421b68f0* inner;
    uint8_t unk10[0x15];
    uint8_t flags;              
    uint8_t unk26[0x02];
    char* cursor;               
    uint8_t unk30[0x10];
    uint8_t buffer;             
};
char* Scaleform_AppendCharLeft(char*, char*, uint32_t);

void Scaleform_LongFormatter_AppendSignCharLeft(Formatter_1421b68f0* formatter, uint8_t forceSign)
{
    Inner_1421b68f0* inner = formatter->inner;
    if (inner != 0)
    {
        Source_1421b68f0* source = inner->source;
        if (source != 0)
        {
            Value_1421b68f0* value = (Value_1421b68f0*)source->unk10();
            if (forceSign)
            {
                formatter->cursor = Scaleform_AppendCharLeft(reinterpret_cast<char*>(&formatter->buffer), formatter->cursor, value->unk24);
                return;
            }
            if (formatter->flags & 0x80)
            {
                formatter->cursor = Scaleform_AppendCharLeft(reinterpret_cast<char*>(&formatter->buffer), formatter->cursor, value->unk20);
                return;
            }
            return;
        }
    }

    if (forceSign)
    {
        --formatter->cursor;
        *formatter->cursor = '-';
        return;
    }
    if (formatter->flags & 0x80)
    {
        --formatter->cursor;
        *formatter->cursor = '+';
    }
}
}   // namespace f4m_1421b68f0

// @f4 0x1421b6990
// Scaleform::MsgFormat::Bind   sf_msgformat.cpp:2040
namespace f4m_1421b69a0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, MsgFormat::Bind
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h (str_ptr, fmt_ptr, fmt_value, fmt_record, StackArray)
// src: PC_PDB_2019 0x1421b69a0

namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t  SPInt;

class StringDataPtr
{
public:
    const char* Ptr;
    UPInt       Length;
    StringDataPtr(const char* p, UPInt len) : Ptr(p), Length(len) {}
    StringDataPtr(const StringDataPtr& o) : Ptr(o.Ptr), Length(o.Length) {}
};

class Formatter
{
public:
    virtual ~Formatter();
    virtual void Slot1();
    virtual void Parse(const StringDataPtr& s);
};

class MsgFormat
{
public:
    virtual ~MsgFormat();
    enum ERecType { eStrType, eParamStrType, eFmtType };

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };

    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };

    class fmt_record
    {
    public:
        fmt_record(ERecType type, const fmt_value& value)
        : RecType(type)
        , RecValue(value)
        {
        }
        ERecType GetType() const { return RecType; }
        const fmt_value& GetValue() const { return RecValue; }
    private:
        ERecType RecType;
        fmt_value RecValue;
    };

    template<class T, int SS>
    class StackArrayStub
    {
        UPInt   Size;
        T*      DynamicArray;
        UPInt   DynamicCount;
        UPInt   DynamicCapacity;
        char    StaticArray[SS * sizeof(T)];
    public:
        T& operator[](UPInt index)
        {
            if (index < SS)
                return *reinterpret_cast<T*>(StaticArray + index * sizeof(T));
            return DynamicArray[index - SS];
        }
    };

    void Bind(Formatter* formatter, const bool allocated);

private:
    typedef StackArrayStub<fmt_record, 16> DataType;

    uint8_t     EscapeChar;
    uint8_t     FirstArgNum;
    uint16_t    NonPosParamNum;
    uint16_t    UnboundFmtrInd;
    UPInt       StrSize;
    SPInt       DataInd;
    const void* pLocaleProvider;
    char        ResultPad[0x18];
    DataType    Data;
};

void MsgFormat::Bind(Formatter* formatter, const bool allocated)
{
    const fmt_record& rec = Data[DataInd];
    str_ptr sp = rec.GetValue().String;

    fmt_value value;
    value.Formatter.Formatter = formatter;
    value.Formatter.Allocated = allocated;

    Data[DataInd] = fmt_record(eFmtType, value);

    if (sp.Len > 0)
    {
        formatter->Parse(StringDataPtr(sp.Str, sp.Len));
    }
}

} // Scaleform
}   // namespace f4m_1421b69a0

// @f4 0x1421b6b80
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:414
namespace f4m_1421b6b90 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421b6b90

// @f4 0x1421b6bd0
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:236
namespace f4m_1421b6be0 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;
};

template <typename C>
class FixedSizeHash {
};

template <typename C, typename U, typename HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <typename T, int SID>
struct AllocatorGH {
    static void Free(void* p) {
        if (p) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }
};

template <typename T, typename HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    T Value;

    bool IsEmpty() const {
        return NextInChain == -2;
    }

    void Clear() {
        NextInChain = -2;
    }
};

template <typename C, typename HashF, typename AltHashF, typename Allocator, typename Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();
};

// src: PC_PDB_2019 0x1421b6be0
template <typename C, typename HashF, typename AltHashF, typename Allocator, typename Entry>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Clear() {
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; i++) {
            Entry* e = &E(i);
            if (!e->IsEmpty()) {
                e->Clear();
            }
        }
        Allocator::Free(pTable);
        pTable = 0;
    }
}

template void HashSetBase<
    HashNode<int, StringDataPtr, FixedSizeHash<int> >,
    HashNode<int, StringDataPtr, FixedSizeHash<int> >::NodeHashF,
    HashNode<int, StringDataPtr, FixedSizeHash<int> >::NodeAltHashF,
    AllocatorGH<int, 2>,
    HashsetCachedNodeEntry<
        HashNode<int, StringDataPtr, FixedSizeHash<int> >,
        HashNode<int, StringDataPtr, FixedSizeHash<int> >::NodeHashF
    >
>::Clear();

} // namespace Scaleform
}   // namespace f4m_1421b6be0

// @f4 0x1421b6c60
// Scaleform::BoolFormatter::Convert   sf_msgformat.cpp:375
namespace f4m_1421b6c70 {
struct StringValue_1421b6c70
{
    const char* data;   
    size_t length;      

    StringValue_1421b6c70(const char* text, size_t count) : data(text), length(count) {}
};

struct Holder_1421b6c70
{
    uint8_t unk00[0x10];           
    uint8_t initialized;           
    uint8_t unk11[7];              
    uint8_t flags;                 
    uint8_t unk19[7];              
    StringValue_1421b6c70 value;   
};

void Scaleform_BoolFormatter_Convert(Holder_1421b6c70* holder)
{
    if (holder->initialized)
        return;

    uint8_t flags = holder->flags;
    if (!(flags & 2))
        holder->value = (flags & 1)
            ? StringValue_1421b6c70("true", 4)
            : StringValue_1421b6c70("false", 5);

    holder->initialized = 1;
}
}   // namespace f4m_1421b6c70

// @f4 0x1421b6e40
// Scaleform::LongFormatter::Convert   sf_msgformat.cpp:829
namespace f4m_1421b6e50 {
extern "C" void* __cdecl memmove(void*, const void*, size_t);

namespace Scaleform {
class Formatter {
public:
    virtual void Convert() = 0;
    void *pParentFmt;
    bool IsConverted;
};
class NumericBase {
protected:
    unsigned Precision : 5;
    unsigned Width : 5;
    char PrefixChar : 7;
    char SeparatorChar : 7;
    bool ShowSign : 1;
    bool BigLetters : 1;
    bool BlankPrefix : 1;
    bool AlignLeft : 1;
    bool SharpSign : 1;
    char *ValueStr;
    void ULongLong2String(char*, unsigned __int64, bool, unsigned);
    void ULong2String(char*, unsigned long, bool, unsigned);
};
class String {
public:
    struct InitStruct { virtual ~InitStruct(); };
};
class LongFormatter : public Formatter, public String::InitStruct, public NumericBase {
    unsigned Base : 5;
    bool SignedValue : 1;
    bool IsLongLong : 1;
    __int64 Value;
    char Buff[29];
    size_t GetLength() const { return sizeof(Buff) - 1 - (ValueStr - Buff); }
    void AppendSignCharLeft(bool);
public:
    virtual void Convert();
};

// src: PC_PDB_2019 0x1421b6e50
void LongFormatter::Convert() {
    if (IsConverted)
        return;
    if (Precision || Value != 0) {
        if (IsLongLong)
            ULongLong2String(Buff, _abs64(Value), true, Base);
        else if (SignedValue)
            ULong2String(Buff, labs(static_cast<long>(Value)), true, Base);
        else
            ULong2String(Buff, static_cast<unsigned long>(Value), true, Base);
    }
    size_t length = GetLength();
    while (length < Precision) {
        *--ValueStr = '0';
        ++length;
    }
    if (!Precision)
        PrefixChar = ' ';
    if (Value < 0) {
        if (PrefixChar == '0') {
            length = GetLength();
            while (length < Width - (ShowSign || BlankPrefix ? 1u : 0u)) {
                *--ValueStr = PrefixChar;
                ++length;
            }
        }
        AppendSignCharLeft(Value < 0);
    } else if ((Base == 8 || Base == 16) && Value && SharpSign) {
        if (Base == 16)
            *--ValueStr = BigLetters ? 'X' : 'x';
        *--ValueStr = '0';
    }
    if (BlankPrefix && !ShowSign) {
        PrefixChar = ' ';
        if (SignedValue && Value >= 0)
            *--ValueStr = ' ';
    }
    length = GetLength();
    if (AlignLeft) {
        if (length < Width) {
            char *dest = Buff + (sizeof(Buff) - 1 - Width);
            memmove(dest, ValueStr, length);
            ValueStr = dest;
            dest += length;
            while (length < Width) {
                *dest++ = PrefixChar;
                ++length;
            }
        }
    } else {
        while (length < Width) {
            *--ValueStr = PrefixChar;
            ++length;
        }
    }
    IsConverted = true;
}
}
}   // namespace f4m_1421b6e50

// @f4 0x1421b70c0
// Scaleform::ResourceFormatter::Convert   sf_msgformat.cpp:1504
namespace f4m_1421b70d0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, ResourceFormatter::Convert
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h, ResourceFormatter / Formatter / FmtResource
// src: PC_PDB_2019 0x1421b70d0

namespace Scaleform {

typedef size_t UPInt;

class StringDataPtr
{
public:
    void* pData;
    UPInt Size;
    StringDataPtr() : pData(0), Size(0) {}
};

class ResourceFormatter;

class ResouceProvider
{
public:
    virtual ~ResouceProvider() {}
    virtual void Reserved1() {}
    virtual StringDataPtr MakeString(const class ResourceFormatterValue& rc, const class ResourceFormatterTAttrs& attrs) const;
};

class ResourceFormatterValue
{
public:
    char pad[24];
};

class ResourceFormatterTAttrs
{
public:
    ResourceFormatterTAttrs() : Num(0), Attrs(0) {}
    int Num;
    const void* Attrs;
};

class FormatterBase
{
public:
    virtual ~FormatterBase() {}
    char pad8[8];
    bool IsConverted;
    char pad7[7];
};

class ResourceFormatter : public FormatterBase
{
public:
    typedef ResourceFormatterTAttrs TAttrs;
    typedef ResourceFormatterValue ValueType;

    virtual void Convert();

    bool Converted() const { return IsConverted; }
    void SetConverted(bool value = true) { IsConverted = value; }

    StringDataPtr MakeString(const TAttrs& attrs) const
    {
        if (pRP)
            return pRP->MakeString(Value, attrs);
        return StringDataPtr();
    }

private:
    const ValueType Value;
    const ResouceProvider* pRP;
    StringDataPtr Result;
};

void ResourceFormatter::Convert()
{
    if (!Converted())
    {
        Result = MakeString(TAttrs());
        SetConverted();
    }
}

} // Scaleform
}   // namespace f4m_1421b70d0

// @f4 0x1421b7130
// Scaleform::StrFormatter::Convert   sf_msgformat.cpp:299
namespace f4m_1421b7140 {
struct Obj_1421b7140 { char pad[16]; bool f; void Scaleform_StrFormatter_Convert(); };
void Obj_1421b7140::Scaleform_StrFormatter_Convert() { f = true; }
}   // namespace f4m_1421b7140

// @f4 0x1421b7140
// Scaleform::SwitchFormatter::Convert   sf_msgformat.cpp:131
namespace f4m_1421b7150 {
__int64 Scaleform_HashSetBase_findIndexAlt(__int64, __int64);

void Scaleform_SwitchFormatter_Convert(__int64 obj)
{
    __int64 value;
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 value3;
    if (*(unsigned char*)((char*)obj + 0x10) == 0) {
        value = obj + 24;
        ptr = obj + 40;
        value2 = Scaleform_HashSetBase_findIndexAlt(obj + 32, value);
        if (value2 >= 0) {
            ptr2 = *(__int64*)((char*)obj + 0x20) + ((value2 + (value2 << 2) + 4) << 3);
            if (ptr2 != 0) {
                if (ptr == 0) goto done2;
                *(__int64*)ptr = *(__int64*)((char*)ptr2 + 8);
                value3 = *(__int64*)((char*)ptr2 + 0x10);
                goto done;
            }
        }
        *(__int64*)ptr = *(__int64*)((char*)obj + 0x38);
        value3 = *(__int64*)((char*)obj + 0x40);
        done:
        *(__int64*)((char*)ptr + 8) = value3;
        done2:
        *(unsigned char*)((char*)obj + 0x10) = 1;
    }
}
}   // namespace f4m_1421b7150

// @f4 0x1421b7210
// Scaleform::MsgFormat::Evaluate   sf_msgformat.cpp:2079
namespace f4m_1421b7220 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, MsgFormat::Evaluate
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h (Formatter, MsgFormat::StackArray, fmt_record)
// src: PC_PDB_2019 0x1421b7220

namespace Scaleform {

typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef size_t UPInt;
typedef long long SPInt;

class StringDataPtr
{
public:
    const char* pStr;
    UPInt       Size;

    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const StringDataPtr& p) : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}
    StringDataPtr(const char* pstr) : pStr(pstr), Size((pstr != 0) ? strlen(pstr) : 0) {}
};

bool IsSpace(StringDataPtr str);

class MsgFormat;

class FmtResource
{
public:
    virtual ~FmtResource() {};

public:
    struct TAttrs
    {
        TAttrs() : Num(0), Attrs(0) {}

        unsigned Num;
        UPInt*   Attrs;
    };

public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};

class Formatter : public FmtResource
{
public:
    enum requirement_t
    {
        rtNone = 0,
        rtPrevStr = 1,
        rtPrevStrSS = 2,
        rtNextStr = 4,
        rtParent = 8
    };
    typedef UInt8 requirements_t;

    enum ParentRef
    {
        prNone,
        prPrev,
        prNext,
        prPos
    };

public:
    virtual ~Formatter();

public:
    virtual void Parse(const StringDataPtr& str);
    virtual void Convert() = 0;
    virtual StringDataPtr GetResult() const = 0;
    virtual UPInt GetSize() const = 0;
    virtual requirements_t GetRequirements() const;
    bool Converted() const { return IsConverted; }

public:
    virtual void SetPrevStr(const StringDataPtr&);
    virtual StringDataPtr GetPrevStr() const;

    virtual void SetNextStr(const StringDataPtr&);
    virtual StringDataPtr GetNextStr() const;

    virtual ParentRef GetParentRef() const;
    virtual unsigned char GetParentPos() const;
    virtual void SetParent(const FmtResource&);

private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};

class MsgFormat
{
public:
    virtual void InitString(char* pbuffer, UPInt size) const;
    void Evaluate(UPInt ind);

private:
    enum ERecType {eStrType, eParamStrType, eFmtType};

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };

    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };

    class fmt_record
    {
    public:
        ERecType GetType() const
        {
            return RecType;
        }
        const fmt_value& GetValue() const
        {
            return RecValue;
        }

    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };

    template <typename T>
    class ArrayPODStub
    {
    public:
        T*    Data;
        UPInt Size;
        UPInt Capacity;
        T& operator [] (UPInt index) { return Data[index]; }
        const T& operator [] (UPInt index) const { return Data[index]; }
    };

    template <typename T, UPInt SS = 8, class DA = ArrayPODStub<T> >
    class StackArray
    {
    public:
        typedef T       ValueType;

        UPInt GetSize() const { return Size; }

        ValueType& operator [] (UPInt index)
        {
            if (index < SS)
                return * reinterpret_cast<ValueType*>(StaticArray + index * sizeof(T));

            return DynamicArray[index - SS];
        }
        const ValueType& operator [] (UPInt index) const
        {
            if (index < SS)
                return * reinterpret_cast<const ValueType*>(StaticArray + index * sizeof(T));

            return DynamicArray[index - SS];
        }

    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };

    typedef StackArray<fmt_record, 16, ArrayPODStub<fmt_record> > DataType;

    UInt8                   EscapeChar;
    UInt8                   FirstArgNum;
    UInt16                  NonPosParamNum;
    UInt16                  UnboundFmtrInd;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const void*             pLocaleProvider;
    char                    Result[0x18];

    DataType                Data;
};

void MsgFormat::Evaluate(UPInt ind)
{
    if (Data[ind].GetType() != eFmtType)
        return;

    Formatter& formatter = *Data[ind].GetValue().Formatter.Formatter;

    Formatter::requirements_t req = formatter.GetRequirements();

    if (req == Formatter::rtNone)
    {
        if (!formatter.Converted())
            formatter.Convert();

        return;
    }

    if (req & Formatter::rtPrevStrSS)
    {
        UPInt       prev_ind = ind - 1;
        const UPInt overflow = 0U - 1;
        bool        found = false;

        for (; prev_ind != overflow && !found; --prev_ind)
        {
            switch (Data[prev_ind].GetType())
            {
                case eStrType:
                    {
                        const str_ptr& sp = Data[prev_ind].GetValue().String;
                        StringDataPtr str(sp.Str, sp.Len);

                        if (IsSpace(str))
                        {
                            break;
                        }

                        formatter.SetPrevStr(str);
                    }

                    found = true;
                    break;
                case eFmtType:
                    {
                        const Formatter& parent_formatter = *Data[prev_ind].GetValue().Formatter.Formatter;

                        if (parent_formatter.GetRequirements() & Formatter::rtNextStr)
                        {
                            formatter.SetPrevStr(StringDataPtr("stub"));

                            found = true;
                            break;
                        }

                        if ((parent_formatter.GetRequirements() & Formatter::rtParent) &&
                            parent_formatter.GetParentRef() == Formatter::prNext)
                        {
                            formatter.SetPrevStr(StringDataPtr("stub"));

                            found = true;
                            break;
                        }

                        Evaluate(prev_ind);

                        if (IsSpace(parent_formatter.GetResult()))
                        {
                            break;
                        }

                        formatter.SetPrevStr(parent_formatter.GetResult());
                    }

                    found = true;
                    break;
                default:
                    break;
            };
        }

        if (!found)
        {
            formatter.SetPrevStr(StringDataPtr());
        }
    }

    if (req & Formatter::rtPrevStr)
    {
        UPInt       prev_ind = ind - 1;
        const UPInt overflow = 0U - 1;
        bool        found = false;

        for (; prev_ind != overflow && !found; --prev_ind)
        {
            switch (Data[prev_ind].GetType())
            {
                case eStrType:
                    {
                        const str_ptr& sp = Data[prev_ind].GetValue().String;
                        StringDataPtr str(sp.Str, sp.Len);

                        if (IsSpace(str))
                        {
                            break;
                        }

                        formatter.SetPrevStr(str);
                    }

                    found = true;
                    break;
                case eFmtType:
                    {
                        const Formatter& parent_formatter = *Data[prev_ind].GetValue().Formatter.Formatter;

                        parent_formatter.GetRequirements();

                        Evaluate(prev_ind);

                        if (IsSpace(parent_formatter.GetResult()))
                        {
                            break;
                        }

                        formatter.SetPrevStr(parent_formatter.GetResult());
                    }

                    found = true;
                    break;
                default:
                    break;
            };
        }

        if (!found)
        {
            formatter.SetPrevStr(StringDataPtr());
        }
    }

    if (req & Formatter::rtNextStr)
    {
        UPInt   next_ind = ind + 1;
        bool    found = false;
        const UPInt data_size = Data.GetSize();

        for (; next_ind < data_size && !found; ++next_ind)
        {
            switch (Data[next_ind].GetType())
            {
                case eStrType:
                    {
                        const str_ptr& sp = Data[next_ind].GetValue().String;
                        StringDataPtr str(sp.Str, sp.Len);

                        if (IsSpace(str))
                        {
                            break;
                        }

                        formatter.SetNextStr(str);
                    }

                    found = true;
                    break;
                case eFmtType:
                    {
                        const Formatter& parent_formatter = *Data[next_ind].GetValue().Formatter.Formatter;

                        parent_formatter.GetRequirements();

                        Evaluate(next_ind);

                        if (IsSpace(parent_formatter.GetResult()))
                        {
                            break;
                        }

                        formatter.SetNextStr(parent_formatter.GetResult());
                    }

                    found = true;
                    break;
                default:
                    break;
            };
        }

        if (!found)
        {
            formatter.SetNextStr(StringDataPtr());
        }
    }

    if (req & Formatter::rtParent)
    {
        UPInt       parent_ind = ind;
        const UPInt overflow = 0U - 1;
        bool        found = false;

        switch (formatter.GetParentRef())
        {
        case Formatter::prPrev:
            for (--parent_ind; parent_ind != overflow && !found; --parent_ind)
            {
                if (Data[parent_ind].GetType() == eFmtType)
                {
                    found = true;
                    break;
                }
            }

            if (found)
            {
                const Formatter& parent_formatter = *Data[parent_ind].GetValue().Formatter.Formatter;

                parent_formatter.GetRequirements();

                Evaluate(parent_ind);

                formatter.SetParent(parent_formatter);
            }

            break;
        case Formatter::prNext:
            for (++parent_ind; parent_ind < Data.GetSize() && !found; ++parent_ind)
            {
                if (Data[parent_ind].GetType() == eFmtType)
                {
                    found = true;
                    break;
                }
            }

            if (found)
            {
                Formatter& parent_formatter = *Data[parent_ind].GetValue().Formatter.Formatter;

                parent_formatter.GetRequirements();

                Evaluate(parent_ind);

                formatter.SetParent(parent_formatter);
            }

            break;
        case Formatter::prPos:
            {
                const unsigned char param_position = formatter.GetParentPos();
                unsigned char cur_param_position = 0;
                const UPInt data_size = Data.GetSize();

                for (parent_ind = 0; parent_ind < data_size && !found; ++parent_ind)
                {
                    if (Data[parent_ind].GetType() == eFmtType)
                    {
                        if (cur_param_position == param_position)
                        {
                            found = true;
                            break;
                        } else
                            ++cur_param_position;
                    }
                }

                if (found)
                {
                    Formatter& parent_formatter = *Data[parent_ind].GetValue().Formatter.Formatter;

                    Evaluate(parent_ind);

                    formatter.SetParent(parent_formatter);
                }
            }
            break;
        case Formatter::prNone:
            break;
        };
    }

    if (!formatter.Converted())
        formatter.Convert();
}

}
}   // namespace f4m_1421b7220

// @f4 0x1421b7950
// Scaleform::MsgFormat::FinishFormatD   sf_msgformat.cpp:2596
namespace f4m_1421b7960 {
struct Object_1421b7960
{
    char pad00[9];
    uint8_t unk09;
    uint16_t unk0a;
};

void Scaleform_MsgFormat_BindNonPos(Object_1421b7960* self);
void Scaleform_MsgFormat_MakeString(Object_1421b7960* self);

void Scaleform_MsgFormat_FinishFormatD(Object_1421b7960* self)
{
    if (self->unk0a != 0)
    {
        self->unk09 = 0xff;
        Scaleform_MsgFormat_BindNonPos(self);
    }
    else
    {
        Scaleform_MsgFormat_MakeString(self);
    }
}
}   // namespace f4m_1421b7960

// @f4 0x1421b8460
// Scaleform::Hash<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int>,Scaleform::AllocatorGH<int,2>,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::Has   sf_hash.h:1321
namespace f4m_1421b8470 {
struct Container_1421b4d60;

struct Object_1421b8470 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table_1421b8470 {
    uint64_t* entries;
};

struct Object2_1421b8470 {
    uint64_t first;
    uint64_t second;
};
int64_t Scaleform_HashSetBase_findIndexAlt(Container_1421b4d60*);

bool Scaleform_Hash_Get(Table_1421b8470* table, void* unused, Object2_1421b8470* out)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt((Container_1421b4d60*)table);
    if (index >= 0)
    {
        Object_1421b8470* entry = (Object_1421b8470*)((unsigned char*)table->entries + (index * 5 + 4) * 8);
        if (entry != 0)
        {
            if (out != 0) {
                out->first = entry->unk08;
                out->second = entry->unk10;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1421b8470

// @f4 0x1421b8580
// Scaleform::Formatter::GetNextStr   sf_msgformat.cpp:197
namespace f4m_1421b8590 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_Formatter_GetNextStr(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421b8590

// @f4 0x1421b8590
// Scaleform::Formatter::GetParent   sf_msgformat.h:159
namespace f4m_1421b85a0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Formatter_GetParent();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Formatter_GetParent()
{
    return form;
}
}   // namespace f4m_1421b85a0

// @f4 0x1421b85a0
// Scaleform::Formatter::GetParentPos   sf_msgformat.cpp:208
namespace f4m_1421b85b0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Formatter_GetParentPos()
{
    return false;
}
}   // namespace f4m_1421b85b0

// @f4 0x1421b85b0
// Scaleform::Formatter::GetParentRef   sf_msgformat.cpp:202
namespace f4m_1421b85c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Formatter_GetParentRef();
};

int BGSActionData::Scaleform_Formatter_GetParentRef() {
    return 0;
}
}   // namespace f4m_1421b85c0

// @f4 0x1421b85c0
// Scaleform::Locale::GetPositiveSign   sf_locale.h:54
namespace f4m_1421b85d0 {
// src: PC_PDB_2019 0x1421b85d0
namespace Scaleform {
class Locale {
public:
    unsigned long GetPositiveSign() const;
};
}

unsigned long Scaleform::Locale::GetPositiveSign() const
{
    return *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace f4m_1421b85d0

// @f4 0x1421b85d0
// Scaleform::Formatter::GetPrevStr   sf_msgformat.cpp:188
namespace f4m_1421b85e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_Formatter_GetPrevStr(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421b85e0

// @f4 0x1421b85e0
// Scaleform::Formatter::GetRequirements   sf_msgformat.cpp:179
namespace f4m_1421b85f0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Formatter_GetRequirements()
{
    return false;
}
}   // namespace f4m_1421b85f0

// @f4 0x1421b85f0
// Scaleform::ResourceFormatter::ValueType::GetResouceProvider   sf_msgformat.h:783
namespace f4m_1421b8600 {
// ResourceFormatter_ValueType_GetResouceProvider: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t ResourceFormatter_ValueType_GetResouceProvider(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1421b8600

// @f4 0x1421b8600
// Scaleform::BoolFormatter::GetResult   sf_msgformat.cpp:386
namespace f4m_1421b8610 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* Scaleform_BoolFormatter_GetResult(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m20;
    apArg2->m8 = apArg1->m28;
    return apArg2;
}
}   // namespace f4m_1421b8610

// @f4 0x1421b8620
// Scaleform::DoubleFormatter::GetResult   sf_msgformat.cpp:1360
namespace f4m_1421b8630 {
typedef uint64_t (*Callback0R)(void);

int64_t * Scaleform_DoubleFormatter_GetResult(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;

  value2 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x28)))();
  value1 = argument1[5];
  argument2[1] = value2;
  *argument2 = value1;
  return argument2;
}
}   // namespace f4m_1421b8630

// @f4 0x1421b8650
// Scaleform::LongFormatter::GetResult   sf_msgformat.cpp:934
namespace f4m_1421b8660 {
typedef uint64_t (*Callback0R)(void);

int64_t * Scaleform_LongFormatter_GetResult(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;

  value2 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x28)))();
  value1 = argument1[5];
  argument2[1] = value2;
  *argument2 = value1;
  return argument2;
}
}   // namespace f4m_1421b8660

// @f4 0x1421b8680
// Scaleform::ResourceFormatter::GetResult   sf_msgformat.cpp:1513
namespace f4m_1421b8690 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    void* m40; // +0x40
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* Scaleform_ResourceFormatter_GetResult(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m38;
    apArg2->m8 = apArg1->m40;
    return apArg2;
}
}   // namespace f4m_1421b8690

// @f4 0x1421b86a0
// Scaleform::StrFormatter::GetResult   sf_msgformat.cpp:304
namespace f4m_1421b86b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* Scaleform_StrFormatter_GetResult(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    apArg2->m8 = apArg1->m20;
    return apArg2;
}
}   // namespace f4m_1421b86b0

// @f4 0x1421b86c0
// Scaleform::SwitchFormatter::GetResult   sf_msgformat.cpp:146
namespace f4m_1421b86d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    void* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* Scaleform_SwitchFormatter_GetResult(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m28;
    apArg2->m8 = apArg1->m30;
    return apArg2;
}
}   // namespace f4m_1421b86d0

// @f4 0x1421b86e0
// Scaleform::MsgFormat::StackArray<Scaleform::MsgFormat::fmt_record,16,Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record,2,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_msgformat.h:1131
namespace f4m_1421b86f0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, size_t N, class Policy>
class ArrayPOD {};

namespace MsgFormat {

class fmt_record {};

template <class T, size_t N, class Allocator>
struct StackArray {
    unsigned __int64 Size;
    ArrayPOD<T, N, Allocator> DynamicArray;
    char StaticArray[384];

    unsigned __int64 GetSize() const;
};

// src: PC_PDB_2019 0x1421b86f0
template <class T, size_t N, class Allocator>
unsigned __int64 StackArray<T, N, Allocator>::GetSize() const
{
    return Size;
}

template unsigned __int64 StackArray<fmt_record, 16, ArrayPOD<fmt_record, 2, ArrayDefaultPolicy> >::GetSize() const;

} // namespace MsgFormat
} // namespace Scaleform
}   // namespace f4m_1421b86f0

// @f4 0x1421b86f0
// Scaleform::BoolFormatter::GetSize   sf_msgformat.cpp:391
namespace f4m_1421b8700 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t Scaleform_BoolFormatter_GetSize(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1421b8700

// @f4 0x1421b8700
// Scaleform::DoubleFormatter::GetSize   sf_msgformat.cpp:1365
namespace f4m_1421b8710 {
struct Obj_1421b8710
{
    char pad[64];
    __int64 f;
};

__int64 Scaleform_DoubleFormatter_GetSize(Obj_1421b8710* p)
{
    return p->f;
}
}   // namespace f4m_1421b8710

// @f4 0x1421b8710
// Scaleform::LongFormatter::GetSize   sf_msgformat.cpp:939
namespace f4m_1421b8720 {
struct Object_1421b8720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

unsigned char* Scaleform_LongFormatter_GetSize(Object_1421b8720* object)
{
    return reinterpret_cast<unsigned char*>(reinterpret_cast<uintptr_t>(object) - object->unk28) + 0x5c;
}
}   // namespace f4m_1421b8720

// @f4 0x1421b8720
// Scaleform::ResourceFormatter::GetSize   sf_msgformat.cpp:1518
namespace f4m_1421b8730 {
struct Obj_1421b8730
{
    char pad[64];
    __int64 f;
    __int64 Scaleform_ResourceFormatter_GetSize();
};

__int64 Obj_1421b8730::Scaleform_ResourceFormatter_GetSize()
{
    return f;
}
}   // namespace f4m_1421b8730

// @f4 0x1421b8730
// Scaleform::StrFormatter::GetSize   sf_msgformat.cpp:309
namespace f4m_1421b8740 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Scaleform_StrFormatter_GetSize();
};

// Scaleform_StrFormatter_GetSize: returns the pointer stored at offset 0x20 of the object.
void * Object20::Scaleform_StrFormatter_GetSize()
{
    return this->unk20;
}
}   // namespace f4m_1421b8740

// @f4 0x1421b8740
// Scaleform::SwitchFormatter::GetSize   sf_msgformat.cpp:151
namespace f4m_1421b8750 {
struct Obj_1421b8750
{
    char pad[48];
    __int64 f;
};

__int64 Scaleform_SwitchFormatter_GetSize(Obj_1421b8750* p)
{
    return p->f;
}
}   // namespace f4m_1421b8750

// @f4 0x1421b8750
// Scaleform::LongFormatter::GetSizeInternal   sf_msgformat.h:555
namespace f4m_1421b8760 {
// src: PC_PDB_2019 0x1421b8760
struct ScaleformLongFormatter {
    unsigned __int64 unk00;  // 0x00
    unsigned __int64 unk08;  // 0x08
    unsigned __int64 unk10;  // 0x10
    unsigned __int64 unk18;  // 0x18
    unsigned __int64 unk20;  // 0x20
    const char* pStr;        // 0x28
    unsigned __int64 unk30;  // 0x30
    unsigned __int64 unk38;  // 0x38
    unsigned __int64 unk40;  // 0x40
    unsigned __int64 unk48;  // 0x48

    unsigned __int64 Scaleform_LongFormatter_GetSizeInternal() const;
};

unsigned __int64 ScaleformLongFormatter::Scaleform_LongFormatter_GetSizeInternal() const
{
    return (const char*)this - pStr + 0x5C;
}
}   // namespace f4m_1421b8760

// @f4 0x1421b8760
// Scaleform::MsgFormat::fmt_record::GetType   sf_msgformat.h:1084
namespace f4m_1421b8770 {
// MsgFormat_fmt_record_GetType: reads a 32-bit value at the object's first field and
// returns it.
int MsgFormat_fmt_record_GetType(int* self)
{
    return *self;
}
}   // namespace f4m_1421b8770

// @f4 0x1421b8770
// Scaleform::SwitchFormatter::ValueType::GetValue   sf_msgformat.cpp:59
namespace f4m_1421b8780 {
// SwitchFormatter_ValueType_GetValue: reads a 32-bit value at the object's first field and
// returns it.
int SwitchFormatter_ValueType_GetValue(int* self)
{
    return *self;
}
}   // namespace f4m_1421b8780

// @f4 0x1421b8780
// Scaleform::MsgFormat::fmt_record::GetValue   sf_msgformat.h:1088
namespace f4m_1421b8790 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* MsgFormat_fmt_record_GetValue(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_1421b8790

// @f4 0x1421b8790
// Scaleform::Formatter::HasParent   sf_msgformat.h:154
namespace f4m_1421b87a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_Formatter_HasParent(Object* apArg1)
{
    return (apArg1->m8 != 0);
}
}   // namespace f4m_1421b87a0

// @f4 0x1421b87a0
// Scaleform::DoubleFormatter::InitString   sf_msgformat.cpp:1374
namespace f4m_1421b87b0 {
// src: PC_PDB_2019 0x1421b87b0
namespace Scaleform {

struct LongFormatter {
    unsigned __int64 unk08;    // offset 0x08
    const char* pData;        // offset 0x10

    virtual void InitString(char* pbuffer, unsigned __int64 size) const;
};

void LongFormatter::InitString(char* pbuffer, unsigned __int64 size) const
{
    const unsigned char* pHeader = reinterpret_cast<const unsigned char*>(this) - 8;
    if (*pHeader)
        memcpy(pbuffer, pData, size);
}

} // namespace Scaleform
}   // namespace f4m_1421b87b0

// @f4 0x1421b87c0
// Scaleform::LongFormatter::InitString   sf_msgformat.cpp:944
namespace f4m_1421b87d0 {
// src: PC_PDB_2019 0x1421b87d0
void Scaleform_LongFormatter_InitString(const void* self, char* pbuffer, unsigned __int64 size)
{
    if (*(const unsigned char*)((const char*)self - 8))
        memcpy(pbuffer, *(const void* const*)((const char*)self + 0x10), size);
}
}   // namespace f4m_1421b87d0

// @f4 0x1421b87e0
// Scaleform::MsgFormat::InitString   sf_msgformat.cpp:2501
namespace f4m_1421b87f0 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef unsigned char UByte;

	namespace Alg
	{
		template <class T> inline T Min(const T a, const T b) { return (a < b) ? a : b; }
	}

	class StringDataPtr
	{
	public:
		const char* pStr;
		UPInt Size;

		const char* ToCStr() const { return pStr; }
		UPInt GetSize() const { return Size; }
	};

	class String
	{
	public:
		struct InitStruct
		{
			virtual void InitString(char* pbuffer, UPInt size) const = 0;
		};
	};

	class LocaleProvider;

	class MsgFormat : public String::InitStruct
	{
	public:
		class Formatter
		{
		public:
			virtual ~Formatter();
			virtual void Parse(const StringDataPtr& str);
			virtual void Convert();
			virtual void Unused3();
			virtual StringDataPtr GetResult() const;
		};

		enum RecType
		{
			eStrType,
			eParamStrType,
			eFmtType
		};

		struct str_ptr
		{
			const char* Str;
			UByte Len;
		};

		union fmt_value
		{
			str_ptr t_str;
			Formatter* t_fmt;
		};

		class fmt_record
		{
		public:
			RecType GetType() const { return RecType; }
			const fmt_value& GetValue() const { return Value; }

			RecType RecType;
			fmt_value Value;
		};

		// The first 16 records live in the object, the rest on the heap.
		template <class T, int N, class A> class StackArray
		{
		public:
			const T& operator[](UPInt i) const { return i < N ? Static[i] : Heap[i - N]; }
			UPInt GetSize() const { return Size; }

			UPInt Size;
			T* Heap;
			UPInt HeapSize;
			UPInt HeapPolicy;
			T Static[N];
		};

		UByte EscapeChar;
		UByte FirstArgNum;
		unsigned short NonPosParamNum;
		unsigned short UnboundFmtrInd;
		UPInt StrSize;
		__int64 DataInd;
		const LocaleProvider* pLocaleProvider;
		struct Sink
		{
			int Type;
			void* pData;
			UPInt Size;
		} Result;
		StackArray<fmt_record, 16, void> Data;

		virtual void InitString(char* pbuffer, UPInt size) const;
	};

	// src: PC_PDB_2019 0x1421b87f0
	void MsgFormat::InitString(char* pbuffer, UPInt size) const
	{
		const UPInt n = Data.GetSize();
		for (UPInt i = 0; size > 0 && i < n; ++i)
		{
			const fmt_record& r = Data[i];
			switch (Data[i].GetType())
			{
			case eStrType:
				{
					const UPInt str_len = Alg::Min(size, (UPInt)r.GetValue().t_str.Len);
					memcpy(pbuffer, r.GetValue().t_str.Str, str_len);
					size -= str_len;
					pbuffer += str_len;
				}
				break;
			case eFmtType:
				if (r.GetValue().t_fmt)
				{
					const StringDataPtr str = r.GetValue().t_fmt->GetResult();
					const UPInt str_len = Alg::Min(size, str.GetSize());
					memcpy(pbuffer, str.ToCStr(), str_len);
					size -= str_len;
					pbuffer += str_len;
				}
				break;
			default:
				break;
			}
		}
	}
}
}   // namespace f4m_1421b87f0

// @f4 0x1421b88f0
// Scaleform::IsSpace   sf_msgformat.cpp:2543
namespace f4m_1421b8900 {
// Checking whether a UTF-8 string holds nothing but white space.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

namespace UTF8Util {
UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
}

class StringDataPtr
{
public:
    const char* ToCStr() const { return pStr; }
    UPInt GetSize() const { return Size; }

    const char* pStr;
    UPInt Size;
};

// src: PC_PDB_2019 0x1421b8900
bool IsSpace(StringDataPtr str)
{
    const char* p = str.ToCStr();
    const char* pend = p + str.GetSize();
    if (p != pend)
    {
        do
        {
            UInt32 c = UTF8Util::DecodeNextChar_Advance0(&p);
            if (c == 0 || !SFiswspace((wchar_t)c))
                return false;
        } while (p < pend);
    }
    return true;
}

}
}   // namespace f4m_1421b8900

// @f4 0x1421b8980
// Scaleform::MsgFormat::MakeString   sf_msgformat.cpp:2411
namespace f4m_1421b8990 {
// src: PC_PDB_2019 0x1421b8990 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min)
        template <class T>
        inline T Min(T a, T b)
        {
            return (a < b) ? a : b;
        }
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorGH_POD
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, ToCStr, GetSize)
    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        unsigned __int64 GetSize() const { return Size; }

        const char* pStr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (InitStruct, AssignString)
    class String
    {
    public:
        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char* buffer, unsigned __int64 size) const = 0;
        };

        void AssignString(const InitStruct& source, unsigned __int64 size);

        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (members, GetSize, Reserve, AppendString)
    class StringBuffer
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        void Reserve(unsigned __int64 size);
        void AppendString(const char* text, __int64 length = -1);

        char* pData;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (slots)
    class FmtResource
    {
    public:
        virtual ~FmtResource();
        virtual void unknown008();
    };

    // src: PDB 1.10.155 (base, slots)
    class Formatter : public FmtResource
    {
    public:
        virtual void unknown010();
        virtual void unknown018();
        virtual StringDataPtr GetResult() const = 0;
        virtual unsigned __int64 GetSize() const = 0;
    };

    // src: PDB 1.10.155 (base, members, nested types, slots, GetStrSize, Evaluate, MakeString)
    class MsgFormat : private String::InitStruct
    {
    public:
        enum ERecType
        {
            eStrType = 0,
            eParamStrType = 1,
            eFmtType = 2
        };

        struct str_ptr
        {
            const char* Str;
            unsigned char Len;
            uint8_t unknown009[0x7];
        };

        struct fmt_ptr
        {
            Scaleform::Formatter* Formatter;
            uint8_t unknown008[0x8];
        };

        union fmt_value
        {
            str_ptr String;
            fmt_ptr Formatter;
            uint8_t unknown000[0x10];
        };

        class fmt_record
        {
        public:
            ERecType GetType() const { return RecType; }
            const fmt_value& GetValue() const { return RecValue; }

            ERecType RecType;
            fmt_value RecValue;
        };

        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0,
                tStrBuffer = 1,
                tDataPtr = 2
            };

            struct StrDataType
            {
                const char* pStr;
                unsigned __int64 Size;
            };

            union SinkDataType
            {
                Scaleform::String* pStr;
                StringBuffer* pStrBuffer;
                StrDataType DataPtr;
                uint8_t unknown000[0x10];
            };

            DataType Type;
            SinkDataType SinkData;
        };

        // the first records live in the object itself, the rest in a dynamic array
        template <class T, int Count, class Dynamic>
        class StackArray
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 index)
            {
                if (index < Count)
                {
                    return reinterpret_cast<T*>(StaticArray)[index];
                }
                return DynamicArray[index - Count];
            }

            unsigned __int64 Size;
            Dynamic DynamicArray;
            char StaticArray[Count * sizeof(T)];
        };

        virtual void InitString(char* buffer, unsigned __int64 size) const;

        unsigned __int64 GetStrSize() const { return StrSize; }

        uint8_t unknown008[0x8];
        unsigned __int64 StrSize;
        uint8_t unknown018[0x10];
        const Sink Result;
        StackArray<fmt_record, 16, ArrayPOD<fmt_record, 2, ArrayDefaultPolicy> > Data;

    private:
        void Evaluate(unsigned __int64 index);
        void MakeString();
    };

    void MsgFormat::MakeString()
    {
        StrSize = 0;
        const unsigned __int64 count = Data.GetSize();

        // add up the lengths of the pieces
        for (unsigned __int64 index = 0; index < count; ++index)
        {
            const fmt_value& value = Data[index].GetValue();

            switch (Data[index].GetType())
            {
            case eStrType:
                StrSize += value.String.Len;
                break;
            case eFmtType:
                {
                    // evaluating the formatter settles what it depends on
                    Evaluate(index);

                    const Formatter* const formatter = value.Formatter.Formatter;
                    if (formatter)
                    {
                        StrSize += formatter->GetSize();
                    }
                }
                break;
            default:
                break;
            }
        }

        // hand the text to the sink
        switch (Result.Type)
        {
        case Sink::tStr:
            Result.SinkData.pStr->AssignString(*this, GetStrSize());
            break;
        case Sink::tStrBuffer:
            {
                StringBuffer& buffer = *Result.SinkData.pStrBuffer;
                const unsigned __int64 pieces = Data.GetSize();

                buffer.Reserve(buffer.GetSize() + GetStrSize());

                for (unsigned __int64 index = 0; index < pieces; ++index)
                {
                    const fmt_value& value = Data[index].GetValue();

                    switch (Data[index].GetType())
                    {
                    case eStrType:
                        buffer.AppendString(value.String.Str, value.String.Len);
                        break;
                    case eFmtType:
                        {
                            const Formatter* const formatter = value.Formatter.Formatter;
                            if (formatter)
                            {
                                StringDataPtr text = formatter->GetResult();
                                buffer.AppendString(text.ToCStr(), text.GetSize());
                            }
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
            break;
        case Sink::tDataPtr:
            {
                const Sink::StrDataType& target = Result.SinkData.DataPtr;
                char* text = const_cast<char*>(target.pStr);
                InitString(text, target.Size);

                // the text always ends with a zero
                const unsigned __int64 size = Alg::Min(target.Size - 1, GetStrSize());
                text[size] = '\0';
            }
            break;
        }
    }
}
}   // namespace f4m_1421b8990

// @f4 0x1421b8b40
// Scaleform::ResourceFormatter::MakeString   sf_msgformat.cpp:1460
namespace f4m_1421b8b50 {
// src: PC_PDB_2019 0x1421b8b50 (function name, class names)
// src: PDB 1.10.155 (member names, parameter name, virtual function names, layouts)
namespace Scaleform
{
    class StringDataPtr
    {
    public:
        StringDataPtr() : pStr(0), Size(0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    class FmtResource
    {
    public:
        struct TAttrs;
    };

    class ResouceProvider;

    class ResourceFormatter
    {
    public:
        class ValueType
        {
        public:
            uint8_t unknown000[0x18];
        };

    private:
        StringDataPtr MakeString(const FmtResource::TAttrs& attrs) const;

        uint8_t unknown000[0x18];
        const ValueType Value;
        const ResouceProvider* pRP;
    };

    class ResouceProvider
    {
    public:
        virtual ~ResouceProvider();
        virtual unsigned int Reflect(const ResourceFormatter::ValueType&, const FmtResource::TAttrs**) const = 0;
        virtual StringDataPtr MakeString(const ResourceFormatter::ValueType&, const FmtResource::TAttrs&) const = 0;
    };

    StringDataPtr ResourceFormatter::MakeString(const FmtResource::TAttrs& attrs) const
    {
        if (pRP)
        {
            return pRP->MakeString(Value, attrs);
        }
        return StringDataPtr();
    }
}
}   // namespace f4m_1421b8b50

// @f4 0x1421b8b80
// Scaleform::MsgFormat::NextFormatter   sf_msgformat.cpp:2001
namespace f4m_1421b8b90 {
// src: PC_PDB_2019 0x1421b8b90

namespace Scaleform {

class MsgFormat {
public:
    struct ParamInfo {
        uint64_t field00;
        uint8_t field08;
        uint8_t ArgNum;
        uint8_t pad0A[6];
    };

    struct StackData {
        uint32_t Type;
        uint32_t pad04;
        ParamInfo Value;
    };

    struct StackArray {
        size_t Size;
        StackData* DynamicData;
        uint64_t DynamicSize;
        uint64_t DynamicCap;
        StackData StaticData[16];

        const StackData& operator[](size_t ind) const {
            if (ind < 16) {
                return StaticData[ind];
            }
            return DynamicData[ind - 16];
        }
    };

    uint8_t pad00[8];
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned short NonPosParamNum;
    unsigned short UnboundFmtrInd;
    unsigned short pad0E;
    uint64_t StrSize;
    int64_t DataInd;
    const void* pLocaleProvider;
    uint8_t Result[24];
    StackArray Data;

    bool NextFormatter();
};

bool MsgFormat::NextFormatter() {
    bool bFirstFmtr = true;
    DataInd = -1;
    const size_t size = Data.Size;
    for (size_t i = UnboundFmtrInd; i < size; ++i) {
        const StackData& d = Data[i];
        if (d.Type == 1) {
            ParamInfo p = d.Value;
            if (p.ArgNum == FirstArgNum) {
                if (bFirstFmtr) {
                    ++UnboundFmtrInd;
                }
                DataInd = static_cast<int64_t>(i);
                return true;
            }
            if (bFirstFmtr) {
                bFirstFmtr = false;
            }
        } else if (bFirstFmtr) {
            ++UnboundFmtrInd;
        }
    }
    return false;
}

}
}   // namespace f4m_1421b8b90

// @f4 0x1421b8c20
// Scaleform::BoolFormatter::Parse   sf_msgformat.cpp:323
namespace f4m_1421b8c30 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b8c30
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Alg {
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
namespace Scaleform {
class String
{
public:
    struct InitStruct
    {
        virtual ~InitStruct() ;
    };
};
class StringDataPtr
{
public:
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    bool        IsEmpty() const { return GetSize() == 0; }
    StringDataPtr  GetTrimLeft(UPInt size) const
    {
        size = Alg::PMin(GetSize(), size);
        return StringDataPtr(ToCStr() + size, GetSize() - size);
    }
    StringDataPtr GetNextToken(char separator = ':') const;
    StringDataPtr& TrimLeft(UPInt size)
    {
        size = Alg::PMin(GetSize(), size);
        pStr += size;
        Size -= size;
        return *this;
    }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
class MsgFormat;
class FmtResource
{
public:
    virtual ~FmtResource() ;
public:
    struct TAttrs
    {
    };
public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};
class Formatter : public FmtResource
{
public:
    virtual void Parse(const StringDataPtr& str);
protected:
    MsgFormat& GetParent()
    {
        return *pParentFmt;
    }
private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};
class BoolFormatter : public Formatter
{
public:
    virtual void        Parse(const StringDataPtr& str);
private:
    bool            Value:1;
    bool            SwitchStmt:1;
    StringDataPtr   result;
};
class ResouceProvider;
class ResourceFormatter : public Formatter
{
public:
    class ValueType
    {
    public:
        explicit ValueType(int rc);
    private:
        union ResourceType
        {
            const char*         RStr;
            UPInt               RLong;
        };
        ResourceType            Resource;
        const bool              IsString;
        const ResouceProvider*  RC_Provider;
    };
};
class FormatterFactory
{
public:
    virtual ~FormatterFactory() ;
public:
    struct Args
    {
        Args(MsgFormat&f, const StringDataPtr& n, const ResourceFormatter::ValueType& v)
            : Fmt(f), Name(n), Value(v)
        {
        }
        MsgFormat&                             Fmt;
        const StringDataPtr&                   Name;
        const ResourceFormatter::ValueType&    Value;
    };
public:
    virtual Formatter* MakeFormatter(const Args& args) const = 0;
};
class LocaleProvider : public FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    bool ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated);
    const LocaleProvider* GetLocaleProvider() const
    {
        return pLocaleProvider;
    }
private:
    UInt8                   EscapeChar;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
};
}
namespace Scaleform {
void BoolFormatter::Parse(const StringDataPtr& str)
{
    StringDataPtr token = str.GetNextToken();
    Formatter* impl_ptr = 0;
    const char* s = token.ToCStr();
    if (!s || token.IsEmpty())
        return;
    if (s[0] == 's' && s[1] == 'w')
    {
        StringDataPtr tmpStr = str.GetTrimLeft(token.GetSize() + 1);
        result = tmpStr.GetNextToken();
        if (!Value)
        {
            tmpStr.TrimLeft(result.GetSize() + 1);
            result = tmpStr.GetNextToken();
        }
        SwitchStmt = true;
    } else if (GetParent().GetLocaleProvider())
    {
        FormatterFactory::Args args(GetParent(), token, ResourceFormatter::ValueType(Value));
        impl_ptr = GetParent().GetLocaleProvider()->MakeFormatter(args);
    }
    if (impl_ptr)
    {
        StringDataPtr impl_param_str = str.GetTrimLeft(token.GetSize() + 1);
        if (!impl_param_str.IsEmpty())
        {
            impl_ptr->Parse(impl_param_str);
        }
        if (!GetParent().ReplaceFormatter(this, impl_ptr, true))
            ((void)0);
    }
}
ResourceFormatter::ValueType::ValueType(int rc)
: IsString(true)
, RC_Provider(0)
{
    Resource.RStr = reinterpret_cast<const char*>(rc);
}
}
}   // namespace f4m_1421b8c30

// @f4 0x1421b9190
// Scaleform::Formatter::Parse   sf_msgformat.cpp:175
namespace f4m_1421b91a0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Formatter_Parse() {
}
}   // namespace f4m_1421b91a0

// @f4 0x1421b9570
// Scaleform::MsgFormat::Parse   sf_msgformat.cpp:1583
namespace f4m_1421b9580 {
extern "C" int isspace(int);
extern "C" int isdigit(int);
extern "C" int atoi(const char *);
namespace Scaleform {
class StringDataPtr {
public:
  const char *pStr;
  size_t Size;
  StringDataPtr(const char *start, size_t size) : pStr(start), Size(size) {}
};
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <int Stat> struct AllocatorBaseGH {};
template <class T> struct ConstructorPOD {
  static void Construct(void *dst, const T &val) {
    *static_cast<T *>(dst) = val;
  }
};
template <class T, int Stat>
struct AllocatorGH_POD : AllocatorBaseGH<Stat>, ConstructorPOD<T> {};
template <class T, class Allocator, class SizePolicy> class ArrayDataBase {
public:
  T *Data;
  size_t Size;
  SizePolicy Policy;
  size_t GetSize() const { return Size; }
  void Reserve(const void *, size_t);
  __forceinline void ResizeNoConstruct(const void *heap, size_t newSize) {
    if (newSize < Size) {
      if (newSize < (Policy.Capacity >> 1))
        Reserve(heap, newSize);
    } else if (newSize > Policy.Capacity) {
      Reserve(heap, newSize + (newSize >> 2));
    }
    Size = newSize;
  }
};
template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
  typedef T ValueType;
  __forceinline void PushBack(const T &val) {
    this->ResizeNoConstruct(this, this->GetSize() + 1);
    T *const &data = this->Data;
    Allocator::Construct(&data[this->GetSize() - 1], val);
  }
};
class MsgFormat {
  class fmt_record {
  public:
    enum Type { String, Parameter } RecType;
    struct str_ptr {
      const char *Str;
      unsigned char Len, ArgNum;
    };
    struct fmt_ptr {
      void *Formatter;
      bool Allocated;
    };
    union fmt_value {
      str_ptr String;
      fmt_ptr Formatter;
    } RecValue;
    fmt_record(Type type, const str_ptr &value) : RecType(type) {
      RecValue.String = value;
    }
  };
  struct RecordArray {
    size_t Size;
    ArrayData<fmt_record, AllocatorGH_POD<fmt_record, 2>, ArrayDefaultPolicy>
        Extra;
    fmt_record Fixed[16];
    __forceinline void Push(const fmt_record &value) {
      if (Size < 16)
        Fixed[Size] = value;
      else
        Extra.PushBack(value);
      ++Size;
    }
  };
  virtual ~MsgFormat();
  unsigned char EscapeChar, FirstArgNum;
  unsigned short NonPosParamNum, UnboundFmtrInd;
  char resultState[50];
  RecordArray Data;
  void AddStringRecord(const StringDataPtr &);

public:
  void Parse(const char *);
};
// src: PC_PDB_2019 0x1421b9580
void MsgFormat::Parse(const char *fmt) {
  const char *pos = fmt;
  const char *start = pos;
  int state = 0;
  bool escaped = false;
  UnboundFmtrInd = 0xffff;
  if (!fmt)
    return;
  NonPosParamNum = 0;
  while (*pos) {
    switch (state) {
    case 0:
      if (escaped) {
        escaped = false;
        ++pos;
      } else if (*pos == '{') {
        if (start != pos)
          AddStringRecord(StringDataPtr(start, pos - start));
        start = ++pos;
        state = 1;
      } else if (*pos == EscapeChar && pos[1]) {
        if (start != pos)
          AddStringRecord(StringDataPtr(start, pos - start));
        start = ++pos;
        escaped = true;
      } else
        ++pos;
      break;
    case 1:
      if (*pos == '}') {
        if (start != pos) {
          unsigned arg = 255;
          while (isspace(*start))
            ++start;
          if (isdigit(*start)) {
            arg = atoi(start);
            char c = *start;
            while (c) {
              if (c == ':' || c == '}') {
                if (*start == ':')
                  ++start;
                break;
              }
              c = *++start;
            }
          } else
            ++NonPosParamNum;
          fmt_record::str_ptr value;
          value.Str = start;
          value.Len = static_cast<unsigned char>(pos - start);
          value.ArgNum = static_cast<unsigned char>(arg);
          Data.Push(fmt_record(fmt_record::Parameter, value));
          if (UnboundFmtrInd == 0xffff)
            UnboundFmtrInd = static_cast<unsigned short>(Data.Size - 1);
        }
        start = ++pos;
        state = 0;
      } else
        ++pos;
      break;
    }
  }
  if (!state && start != pos) {
    fmt_record::str_ptr value;
    value.Str = start;
    value.Len = static_cast<unsigned char>(pos - start);
    Data.Push(fmt_record(fmt_record::String, value));
  }
}
} // namespace Scaleform
}   // namespace f4m_1421b9580

// @f4 0x1421b9880
// Scaleform::ResourceFormatter::Parse   sf_msgformat.cpp:1470
namespace f4m_1421b9890 {
namespace Scaleform {

class MsgFormat;
class Formatter;

class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* p, uint64_t s) : pStr(p), Size(s) {}
    StringDataPtr GetNextToken(char separator) const throw();
    StringDataPtr GetTrimLeft(uint64_t size) const
    {
        if (Size < size)
            size = Size;
        return StringDataPtr(pStr + size, Size - size);
    }
    const char* pStr;
    uint64_t Size;
};

class Formatter
{
public:
    virtual ~Formatter();
    virtual void v1();
    virtual void Parse(const StringDataPtr& str);
    MsgFormat* pMsgFormat;      // 0x08
    char pad10[8];
};

struct FormatterArgs
{
    MsgFormat* pMsg;
    const StringDataPtr* pToken;
    const void* pValue;
};

class ResourceProvider
{
public:
    virtual void v0();
    virtual Formatter* CreateFormatter(const FormatterArgs& args);
};

class MsgFormat
{
public:
    bool ReplaceFormatter(Formatter* pf, Formatter* pnew, bool flag) throw();
    char pad[0x20];
    ResourceProvider* pProvider;
};

class ResourceFormatter : public Formatter
{
public:
    virtual void Parse(const StringDataPtr& str);
    char Value[0x18];       // 0x18
    char pad30[0x10];
};

// src: PC_PDB_2019 0x1421b9890
void ResourceFormatter::Parse(const StringDataPtr& str)
{
    StringDataPtr impl_param_str;
    StringDataPtr token = str.GetNextToken(':');
    Formatter* pf = 0;
    if (pMsgFormat->pProvider)
    {
        FormatterArgs args = { pMsgFormat, &token, &Value };
        pf = pMsgFormat->pProvider->CreateFormatter(args);
    }
    impl_param_str = str.GetTrimLeft(token.Size + 1);
    if (pf)
    {
        if (impl_param_str.Size)
            pf->Parse(impl_param_str);
        pMsgFormat->ReplaceFormatter(this, pf, true);
    }
}

}
}   // namespace f4m_1421b9890

// @f4 0x1421b9960
// Scaleform::StrFormatter::Parse   sf_msgformat.cpp:263
namespace f4m_1421b9970 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b9970
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Alg {
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class String
{
public:
    struct InitStruct
    {
        virtual ~InitStruct() ;
    };
};
class StringDataPtr
{
public:
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    StringDataPtr  GetTrimLeft(UPInt size) const
    {
        size = Alg::PMin(GetSize(), size);
        return StringDataPtr(ToCStr() + size, GetSize() - size);
    }
    StringDataPtr GetNextToken(char separator = ':') const;
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
class MsgFormat;
class FmtResource
{
public:
    struct TAttrs
    {
    };
public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};
class Formatter : public FmtResource
{
public:
    virtual ~Formatter();
public:
    virtual void Parse(const StringDataPtr& str);
protected:
    bool HasParent() const
    {
        return pParentFmt != 0;
    }
    MsgFormat& GetParent()
    {
        return *pParentFmt;
    }
private:
    MsgFormat*  pParentFmt;
};
class StrFormatter : public Formatter
{
public:
    virtual void        Parse(const StringDataPtr& str);
private:
    const StringDataPtr    Value;
};
class ResouceProvider;
class ResourceFormatter : public Formatter
{
public:
    class ValueType
    {
    public:
        ValueType(const char* rc);
    private:
        union ResourceType
        {
            const char*         RStr;
            UPInt               RLong;
        };
        ResourceType            Resource;
        const bool              IsString;
        const ResouceProvider*  RC_Provider;
    };
};
class FormatterFactory
{
public:
    virtual ~FormatterFactory() ;
public:
    struct Args
    {
        Args(MsgFormat&f, const StringDataPtr& n, const ResourceFormatter::ValueType& v)
            : Fmt(f), Name(n), Value(v)
        {
        }
        MsgFormat&                             Fmt;
        const StringDataPtr&                   Name;
        const ResourceFormatter::ValueType&    Value;
    };
public:
    virtual Formatter* MakeFormatter(const Args& args) const = 0;
};
class LocaleProvider : public FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    bool ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated);
    const LocaleProvider* GetLocaleProvider() const
    {
        return pLocaleProvider;
    }
private:
    UInt8                   EscapeChar;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
};
}
namespace Scaleform {
void StrFormatter::Parse(const StringDataPtr& str)
{
    StringDataPtr token = str.GetNextToken();
    Formatter* impl_ptr = 0;
    if (HasParent() && GetParent().GetLocaleProvider())
    {
        FormatterFactory::Args args(GetParent(), token, ResourceFormatter::ValueType(Value.ToCStr()));
        impl_ptr = GetParent().GetLocaleProvider()->MakeFormatter(args);
    }
    if (impl_ptr)
    {
        StringDataPtr impl_param_str = str.GetTrimLeft(token.GetSize() + 1);
        if (impl_param_str.GetSize() > 0)
        {
            impl_ptr->Parse(impl_param_str);
        }
        if (!GetParent().ReplaceFormatter(this, impl_ptr, true))
        {
        }
    }
}
ResourceFormatter::ValueType::ValueType(const char* rc)
: IsString(true)
, RC_Provider(0)
{
    Resource.RStr = rc;
}
}
}   // namespace f4m_1421b9970

// @f4 0x1421b9b60
// Scaleform::ArrayData<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b9b70 {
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

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH_POD
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
class Formatter;

class MsgFormat
{
public:
    enum ERecType : int;

    struct str_ptr
    {
        const char* Str;
        unsigned char Len;
        unsigned char ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool Allocated;
    };

    union fmt_value
    {
        Scaleform::MsgFormat::str_ptr String;
        Scaleform::MsgFormat::fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        Scaleform::MsgFormat::ERecType RecType;
        Scaleform::MsgFormat::fmt_value RecValue;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b9b70
template <>
void ArrayData<Scaleform::MsgFormat::fmt_record, AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2>, ArrayDefaultPolicy>::PushBack(Scaleform::MsgFormat::fmt_record const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_1421b9b70

// @f4 0x1421b9bf0
// Scaleform::MsgFormat::StackArray<Scaleform::MsgFormat::fmt_record,16,Scaleform::ArrayPOD<Scaleform::MsgFormat::fmt_record,2,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_msgformat.h:1134
namespace f4m_1421b9c00 {
struct Item_1421b9c00 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Container_1421b9c00 {
    uint64_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Item_1421b9c00 items[16];
};

void Scaleform_ArrayData_PushBack(void* overflow, const Item_1421b9c00* item);

void MsgFormat_StackArray_PushBack(Container_1421b9c00* container, const Item_1421b9c00* item)
{
    uint64_t index = container->count;
    if (index < 16) {
        Item_1421b9c00* slot = &container->items[index];
        slot->unk00 = item->unk00;
        slot->unk08 = item->unk08;
        slot->unk10 = item->unk10;
        container->count++;
    } else {
        Scaleform_ArrayData_PushBack(&container->unk08, item);
        container->count++;
    }
}
}   // namespace f4m_1421b9c00

// @f4 0x1421b9c40
// Scaleform::ReadInteger   sf_msgformat.cpp:2577
namespace f4m_1421b9c50 {
int isdigit_f(int c);
int atoi_f(const char* s);

namespace Scaleform {

class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* p, uint64_t s) : pStr(p), Size(s) {}
    StringDataPtr GetNextToken(char separator) const throw();
    bool IsEmpty() const { return Size == 0; }
    const char* ToCStr() const { return pStr; }
    char operator[](uint64_t i) const { return pStr[i]; }
    void TrimLeft(uint64_t size)
    {
        if (Size < size)
            size = Size;
        pStr += size;
        Size -= size;
    }
    const char* pStr;
    uint64_t Size;
};

// src: PC_PDB_2019 0x1421b9c50
int ReadInteger(StringDataPtr& str, int defaultValue, char separator)
{
    StringDataPtr token = str.GetNextToken(separator);
    const char* p = token.ToCStr();
    if (!token.IsEmpty() && p && isdigit_f(p[0]))
    {
        uint64_t i = 1;
        for (; i < token.Size; ++i)
        {
            if (!isdigit_f(p[i]))
                break;
        }
        str.TrimLeft(i);
        return atoi_f(p);
    }
    return defaultValue;
}

}
}   // namespace f4m_1421b9c50

// @f4 0x1421b9cf0
// Scaleform::NumericBase::ReadPrintFormat   sf_msgformat.cpp:433
namespace f4m_1421b9d00 {
namespace Scaleform {
class StringDataPtr {
public:
    const char *pStr;
    size_t Size;
    StringDataPtr(const StringDataPtr& token) : pStr(token.pStr), Size(token.Size) {}
    void TrimLeft(size_t n) {
        if (n > Size) n = Size;
        pStr += n;
        Size -= n;
    }
};
int ReadInteger(StringDataPtr&, int, char);
class NumericBase {
    unsigned Precision : 5;
    unsigned Width : 5;
    char PrefixChar : 7;
    char SeparatorChar : 7;
    bool ShowSign : 1;
    bool BigLetters : 1;
    bool BlankPrefix : 1;
    bool AlignLeft : 1;
    bool SharpSign : 1;
    char *ValueStr;
protected:
    void ReadWidth(StringDataPtr);
    void ReadPrintFormat(StringDataPtr);
};

// src: PC_PDB_2019 0x1421b9d00
void NumericBase::ReadPrintFormat(StringDataPtr token) {
    if (token.Size && token.pStr) {
        switch (*token.pStr) {
        case '-':
            AlignLeft = 1;
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        case ' ':
            BlankPrefix = 1;
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        case '.':
            Precision = 0;
            token.TrimLeft(1);
            Precision = ReadInteger(token, Precision, ':');
            break;
        case '+':
            ShowSign = 1;
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        case '#':
            SharpSign = 1;
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        case '0':
            PrefixChar = '0';
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        default:
            ReadWidth(token);
        }
    }
}
}
}   // namespace f4m_1421b9d00

// @f4 0x1421b9f30
// Scaleform::NumericBase::ReadWidth   sf_msgformat.cpp:474
namespace f4m_1421b9f40 {
struct StringCursor_1421b9f40 {
    const char* data;   
    size_t length;      
};

extern "C" int isdigit(int c);
extern "C" int atoi(const char* str);

void Scaleform_StringDataPtr_GetNextToken(StringCursor_1421b9f40* cursor, StringCursor_1421b9f40* token, char delimiter);
int Scaleform_ReadInteger(StringCursor_1421b9f40* cursor, uint32_t value, char delimiter);

void Scaleform_NumericBase_ReadWidth(uint32_t* flags, StringCursor_1421b9f40* cursor)
{
    size_t length = cursor->length;
    if (length == 0)
        return;

    size_t dot = 0;
    for (;;) {
        if (dot >= length) {
            dot = static_cast<size_t>(-1);
            break;
        }
        if (cursor->data[dot] == '.')
            break;
        ++dot;
    }

    uint32_t parsed = (*flags >> 5) & 0x1f;

    StringCursor_1421b9f40 token;
    Scaleform_StringDataPtr_GetNextToken(cursor, &token, ':');

    const char* text = token.data;
    if (token.length != 0 && text != 0 && isdigit(text[0])) {
        size_t count = 1;
        while (count < token.length && isdigit(text[count]))
            ++count;

        size_t remaining = cursor->length;
        size_t advance = count;
        if (remaining < advance)
            advance = remaining;
        cursor->data += advance;
        cursor->length -= advance;

        parsed = static_cast<uint32_t>(atoi(text));
    }

    *flags &= 0xfffffc1fu;
    *flags |= (parsed & 0x1f) << 5;

    if (static_cast<int64_t>(dot) >= 0) {
        *flags &= 0xffffffe0u;

        size_t skip = 1;
        size_t remaining = cursor->length;
        if (remaining < skip)
            skip = remaining;
        cursor->data += skip;
        cursor->length -= skip;

        int low = Scaleform_ReadInteger(cursor, *flags & 0x1f, ':');
        *flags &= 0xffffffe0u;
        *flags |= static_cast<uint32_t>(low) & 0x1f;
    }
}
}   // namespace f4m_1421b9f40

// @f4 0x1421ba070
// Scaleform::FmtResource::Reflect   sf_msgformat.cpp:41
namespace f4m_1421ba080 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


int Scaleform_FmtResource_Reflect(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return 0;
}
}   // namespace f4m_1421ba080

// @f4 0x1421ba080
// Scaleform::MsgFormat::ReplaceFormatter   sf_msgformat.cpp:1975
namespace f4m_1421ba090 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, MsgFormat::ReplaceFormatter
// src: PC_PDB_2019 0x1421ba090
namespace Scaleform {

typedef size_t UPInt;

class Formatter;

template<class T, UPInt SS> class StackArray
{
public:
    UPInt GetSize() const { return Size; }
    T& operator [] (UPInt index)
    {
        if (index < SS)
            return * reinterpret_cast<T*>(StaticArray + index * sizeof(T));
        return DynamicArray.Data[index - SS];
    }
    const T& operator [] (UPInt index) const
    {
        if (index < SS)
            return * reinterpret_cast<const T*>(StaticArray + index * sizeof(T));
        return DynamicArray.Data[index - SS];
    }
private:
    UPInt   Size;
    struct DynArray
    {
        T*      Data;
        UPInt   Size;
        UPInt   Capacity;
    } DynamicArray;
    char    StaticArray[SS * sizeof(T)];
};

class MsgFormat
{
public:
    enum ERecType {eStrType, eParamStrType, eFmtType};

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };

    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };

    class fmt_record
    {
    public:
        fmt_record(ERecType type, const fmt_value& value)
        : RecType(type)
        , RecValue(value)
        {
        }

        ERecType GetType() const
        {
            return RecType;
        }
        const fmt_value& GetValue() const
        {
            return RecValue;
        }

    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };

    bool ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated);

private:
    char                    pre[0x40];
    typedef StackArray<fmt_record, 16> DataType;
    DataType                Data;
};

bool MsgFormat::ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated)
{
    const UPInt data_size = Data.GetSize();

    for (UPInt i = 0; i < data_size; ++i)
    {
        fmt_record& rec = Data[i];

        if (rec.GetType() == eFmtType && rec.GetValue().Formatter.Formatter == oldf)
        {
            // New value ...
            fmt_value value;

            value.Formatter.Formatter = newf;
            value.Formatter.Allocated = allocated;

            // New fmt_record ...
            rec = fmt_record(eFmtType, value);

            return true;
        }
    }

    return false;
}

}
}   // namespace f4m_1421ba090

// @f4 0x1421ba110
// Scaleform::ArrayDataBase<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421ba120 {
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
struct AllocatorGH_POD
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
class Formatter;

class MsgFormat
{
public:
    enum ERecType : int;

    struct str_ptr
    {
        const char* Str;
        unsigned char Len;
        unsigned char ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool Allocated;
    };

    union fmt_value
    {
        Scaleform::MsgFormat::str_ptr String;
        Scaleform::MsgFormat::fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        Scaleform::MsgFormat::ERecType RecType;
        Scaleform::MsgFormat::fmt_value RecValue;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421ba120
template <>
void ArrayDataBase<Scaleform::MsgFormat::fmt_record, AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2> Allocator;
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
            Data = (Scaleform::MsgFormat::fmt_record*)Allocator::Realloc(Data, sizeof(Scaleform::MsgFormat::fmt_record) * newCapacity);
        } else {
            Data = (Scaleform::MsgFormat::fmt_record*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::MsgFormat::fmt_record) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421ba120

// @f4 0x1421ba1b0
// Scaleform::ArrayDataBase<Scaleform::MsgFormat::fmt_record,Scaleform::AllocatorGH_POD<Scaleform::MsgFormat::fmt_record,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421ba1c0 {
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
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH_POD
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
class Formatter;

class MsgFormat
{
public:
    enum ERecType : int;

    struct str_ptr
    {
        const char* Str;
        unsigned char Len;
        unsigned char ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool Allocated;
    };

    union fmt_value
    {
        Scaleform::MsgFormat::str_ptr String;
        Scaleform::MsgFormat::fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        Scaleform::MsgFormat::ERecType RecType;
        Scaleform::MsgFormat::fmt_value RecValue;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421ba1c0
template <>
void ArrayDataBase<Scaleform::MsgFormat::fmt_record, AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1421ba1c0

// @f4 0x1421ba3d0
// Scaleform::Formatter::SetNextStr   sf_msgformat.cpp:193
namespace f4m_1421ba3e0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Formatter_SetNextStr() {
}
}   // namespace f4m_1421ba3e0

// @f4 0x1421ba3e0
// Scaleform::Formatter::SetParent   sf_msgformat.cpp:214
namespace f4m_1421ba3f0 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Formatter_SetParent() {
}
}   // namespace f4m_1421ba3f0

// @f4 0x1421ba3f0
// Scaleform::Formatter::SetParentPos   sf_msgformat.cpp:224
namespace f4m_1421ba400 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Formatter_SetParentPos() {
}
}   // namespace f4m_1421ba400

// @f4 0x1421ba400
// Scaleform::Formatter::SetParentRef   sf_msgformat.cpp:219
namespace f4m_1421ba410 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Formatter_SetParentRef() {
}
}   // namespace f4m_1421ba410

// @f4 0x1421ba410
// Scaleform::NumericBase::SetPrefixChar   sf_msgformat.h:411
namespace f4m_1421ba420 {
struct FlagsObject_1421ba420
{
    uint32_t unk00;   
    uint8_t flags;    
};

void Scaleform_NumericBase_SetPrefixChar(FlagsObject_1421ba420* object, uint8_t value)
{
    object->flags &= 0x80;
    object->flags |= value & 0x7f;
}
}   // namespace f4m_1421ba420

// @f4 0x1421ba420
// Scaleform::Formatter::SetPrevStr   sf_msgformat.cpp:184
namespace f4m_1421ba430 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Formatter_SetPrevStr() {
}
}   // namespace f4m_1421ba430

// @f4 0x1421ba430
// Scaleform::DoubleFormatter::SetSeparatorChar   sf_msgformat.h:688
namespace f4m_1421ba440 {
struct FlagsObject_1421ba440
{
    uint8_t unk00[0x25];   
    uint8_t flags;         
};

FlagsObject_1421ba440* Scaleform_DoubleFormatter_SetSeparatorChar(FlagsObject_1421ba440* object, uint8_t value)
{
    object->flags &= 0x80;
    object->flags |= value & 0x7f;
    return object;
}
}   // namespace f4m_1421ba440

// @f4 0x1421ba440
// Scaleform::LongFormatter::SetSeparatorChar   sf_msgformat.h:540
namespace f4m_1421ba450 {
struct FlagsObject_1421ba450
{
    uint8_t unk00[0x25];   
    uint8_t flags;         
};

FlagsObject_1421ba450* Scaleform_LongFormatter_SetSeparatorChar(FlagsObject_1421ba450* object, uint8_t value)
{
    object->flags &= 0x80;
    object->flags |= value & 0x7f;
    return object;
}
}   // namespace f4m_1421ba450

// @f4 0x1421ba450
// Scaleform::NumericBase::SetSeparatorChar   sf_msgformat.h:415
namespace f4m_1421ba460 {
struct Flags_1421ba460
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t flags;   
};

void Scaleform_NumericBase_SetSeparatorChar(Flags_1421ba460* object, uint8_t value)
{
    object->flags &= 0x80;
    object->flags |= value & 0x7f;
}
}   // namespace f4m_1421ba460

// @f4 0x1421ba460
// Scaleform::NumericBase::SetSharpSign   sf_msgformat.h:431
namespace f4m_1421ba470 {
struct Flags_1421ba470
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t flags06;   
};

void Scaleform_NumericBase_SetSharpSign(Flags_1421ba470* object, uint8_t value)
{
    object->flags06 &= 0xf7;
    object->flags06 |= (uint8_t)((value & 1) << 3);
}
}   // namespace f4m_1421ba470

// @f4 0x1421ba470
// Scaleform::NumericBase::SetShowSign   sf_msgformat.h:407
namespace f4m_1421ba480 {
struct Flags_1421ba480
{
    uint8_t unk00;   
    uint8_t unk01;   
    uint8_t unk02;   
    uint8_t unk03;   
    uint8_t unk04;   
    uint8_t flags;   
};

void Scaleform_NumericBase_SetShowSign(Flags_1421ba480* object, uint8_t value)
{
    object->flags &= 0x7f;
    object->flags |= (uint8_t)(value << 7);
}
}   // namespace f4m_1421ba480

// @f4 0x1421ba480
// Scaleform::NumericBase::SetWidth   sf_msgformat.h:402
namespace f4m_1421ba490 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
    struct NumericBase
    {
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };
}

void Scaleform_NumericBase_SetWidth(Scaleform::NumericBase* object, unsigned int width)
{
    object->Width = width;
}
}   // namespace f4m_1421ba490

// @f4 0x1421ba490
// Scaleform::NumericBase::ULong2String   sf_msgformat.cpp:535
namespace f4m_1421ba4a0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421ba4a0

namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
class FmtResource
{
};
class NumericBase
{
protected:
    void    ULong2String(char* buff, UInt32 value, bool separator, unsigned base = 10);
protected:
    unsigned Precision:5;
    char     PrefixChar:7;
    char     SeparatorChar:7;
    bool     ShowSign:1;
    bool     BigLetters:1;
    char*    ValueStr;
};
}
namespace Scaleform {
void NumericBase::ULong2String(char* buff, UInt32 value, bool separator, unsigned base)
{
    typedef UInt32 ValueType;
    const char*   chars;
    ValueType     quotient = value;
    unsigned char rem;
    unsigned      sep_char_left = (separator && base == 10 && SeparatorChar ? 3 : 1000);
    if (BigLetters)
        chars = "0123456789ABCDEF";
    else
        chars = "0123456789abcdef";
    if (base < 2 || base > 16)
        return;
    do
    {
        if (buff == ValueStr)
            return;
        rem = static_cast<unsigned char>(quotient % base);
        quotient /= base;
        if (!sep_char_left)
        {
            sep_char_left = 3;
            *--ValueStr = SeparatorChar;
        }
        --sep_char_left;
        *--ValueStr = chars[rem];
    } while(quotient != 0);
}
}
}   // namespace f4m_1421ba4a0

// @f4 0x1421ba540
// Scaleform::NumericBase::ULongLong2String   sf_msgformat.cpp:495
namespace f4m_1421ba550 {
extern char DAT_142ec4340[];
extern char DAT_142ec4358[];

struct Flags0 {
    unsigned int Precision : 5;
    unsigned int Width : 5;
    unsigned int pad : 22;
};

struct Byte4 {
    char PrefixChar : 7;
};

struct Byte5 {
    char SeparatorChar : 7;
    bool ShowSign : 1;
};

struct Byte6 {
    bool BigLetters : 1;
    bool BlankPrefix : 1;
    bool AlignLeft : 1;
    bool SharpSign : 1;
    unsigned char pad : 4;
};

struct NumericBase {
    Flags0 f0;
    Byte4 b4;
    Byte5 b5;
    Byte6 b6;
    char* ValueStr;

    void Scaleform_NumericBase_ULongLong2String(char* buff, uint64_t value, bool separator, uint32_t base);
};

void NumericBase::Scaleform_NumericBase_ULongLong2String(char* buff, uint64_t value, bool separator, uint32_t base)
{
    uint32_t baselocal = base;
    char* buf = buff;
    uint64_t val = value;
    uint32_t group;
    if (separator && baselocal == 10 && this->b5.SeparatorChar != 0)
        group = baselocal - 7;
    else
        group = 1000;
    char* digits;
    if (this->b6.BigLetters)
        digits = DAT_142ec4340;
    else
        digits = DAT_142ec4358;
    if (baselocal - 2 > 14)
        return;
    do {
        if (buf == this->ValueStr)
            return;
        uint64_t q = val / baselocal;
        uint32_t rem = (uint32_t)(val % baselocal);
        if (group == 0) {
            group = 3;
            char* p = this->ValueStr - 1;
            this->ValueStr = p;
            *p = this->b5.SeparatorChar;
        }
        this->ValueStr = this->ValueStr - 1;
        group = group - 1;
        *(this->ValueStr) = digits[(uint8_t)rem];
        val = q;
    } while (val != 0);
}
}   // namespace f4m_1421ba550

// @f4 0x1421ba5f0
// Scaleform::HashSetBase<Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >,Scaleform::HashNode<int,Scaleform::StringDataPtr,Scaleform::FixedSizeHash<int> >::NodeHashF,Scal   sf_hash.h:829
namespace f4m_1421ba600 {
// src: PC_PDB_2019 0x1421ba600
// Scaleform/Kernel/SF_MsgFormat.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };
}

typedef Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorGH<int, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1421ba600
