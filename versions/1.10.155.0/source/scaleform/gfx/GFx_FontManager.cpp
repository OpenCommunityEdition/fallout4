#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1422dd470
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:283
namespace f4m_1422dd480 {
struct TaggedStringData_1422dd480
{
    uint64_t header;                                  
    uint32_t unk08;                                   
    char text[1];                                     
};

struct StringProvider_1422dd480
{
    virtual void unk00();
    virtual const char* getString();
    uint8_t unk08[0x14];                              
    uint32_t flags;                                   
};

struct StringNode_1422dd480
{
    uint8_t unk00[0x18];                              
    uint32_t flags;                                   
    uint8_t unk1c[4];                                 
    void* taggedPointer;                              
    uint8_t unk28[8];                                 
    StringProvider_1422dd480* provider;               
};

struct LookupContext_1422dd480
{
    StringNode_1422dd480* node;                       
};
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char*,size_t,uint32_t);
void Scaleform_HashSetBase_add(void* arg1, void* arg2, LookupContext_1422dd480* arg3, uint64_t key);

void Scaleform_HashSetBase_Add(void* arg1, void* arg2, LookupContext_1422dd480* arg3)
{
    StringNode_1422dd480* node = arg3->node;
    TaggedStringData_1422dd480* data = (TaggedStringData_1422dd480*)((uintptr_t)node->taggedPointer & ~(uintptr_t)3);
    const char* str;
    if ((0x7fffffffffffffffULL & data->header) == 0)
        str = node->provider->getString();
    else
        str = (const char*)((uintptr_t)data + 0xc);

    StringProvider_1422dd480* provider = node->provider;
    uint32_t nodeFlags = node->flags;
    uint32_t providerFlags = provider->flags;
    uint32_t combined = (nodeFlags | providerFlags) & 3;
    size_t length = strlen(str);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(str, length, 0x1505);
    return Scaleform_HashSetBase_add(arg1, arg2, arg3, (((uint64_t)combined | (uint64_t)providerFlags) & 3) ^ hash);
}
}   // namespace f4m_1422dd480

// @f4 0x1422dd520
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:283
namespace f4m_1422dd530 {
struct TaggedStringData_1422dd530
{
    uint64_t header;                                  
    uint32_t field08;                                   
    char text[1];                                     
};

struct StringProvider_1422dd530
{
    virtual void unk00();
    virtual const char* unk08();
    uint8_t field08[0x14];                              
    uint32_t flags;                                   
};

struct StringNode_1422dd530
{
    uint8_t unk00[0x18];                              
    uint32_t flags;                                   
    uint8_t unk1c[4];                                 
    void* taggedPointer;                              
    uint8_t unk28[8];                                 
    StringProvider_1422dd530* provider;               
};

struct LookupContext_1422dd530
{
    StringNode_1422dd530* node;                       
};
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char*,size_t,uint32_t);
void Scaleform_HashSetBase_add_2(void* arg1, void* arg2, LookupContext_1422dd530* arg3, uint64_t key);

void Scaleform_HashSetBase_Add_2(void* arg1, void* arg2, LookupContext_1422dd530* arg3)
{
    StringNode_1422dd530* node = arg3->node;
    TaggedStringData_1422dd530* data = (TaggedStringData_1422dd530*)((uintptr_t)node->taggedPointer & ~(uintptr_t)3);
    const char* str;
    if ((0x7fffffffffffffffULL & data->header) == 0)
        str = node->provider->unk08();
    else
        str = (const char*)((uintptr_t)data + 0xc);

    StringProvider_1422dd530* provider = node->provider;
    uint32_t nodeFlags = node->flags;
    uint32_t providerFlags = provider->flags;
    uint32_t combined = (nodeFlags | providerFlags) & 3;
    size_t length = strlen(str);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(str, length, 0x1505);
    return Scaleform_HashSetBase_add_2(arg1, arg2, arg3, (((uint64_t)combined | (uint64_t)providerFlags) & 3) ^ hash);
}
}   // namespace f4m_1422dd530

// @f4 0x1422dd720
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:355
namespace f4m_1422dd730 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex(Object* object);

Element* Scaleform_HashSetBase_Get(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1422dd730

// @f4 0x1422dd750
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:355
namespace f4m_1422dd760 {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_2(Object* object);

Element* Scaleform_HashSetBase_Get_2(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_2(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace f4m_1422dd760

// @f4 0x1422dd790
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:291
namespace f4m_1422dd7a0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace GFx {
class FontData {
public:
    virtual ~FontData();
    virtual const char* GetName() const;
    uint8_t unk08[0x14];
    uint32_t Flags;
};
class FontHandle {
public:
    uint8_t unk00[0x18];
    uint32_t OverriddenFontFlags;
    uint32_t unk1c;
    String FontName;
    uint64_t unk28;
    FontData* pFont;
};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool IsSearch;
        __forceinline NodePtr(FontHandle* p) : pNode(p), IsSearch(false) {}
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), IsSearch(o.IsSearch) {}
        bool operator==(const NodePtr& o) const;
    };
    struct NodePtrHashOp {
        __forceinline uint64_t operator()(FontHandle* p) const {
            const char* name;
            if (p->FontName.GetSize() == 0) {
                name = p->pFont->GetName();
            } else {
                name = p->FontName.ToCStr();
            }
            uint32_t f1 = p->OverriddenFontFlags;
            uint32_t f2 = p->pFont->Flags;
            uint32_t flags = (f1 | f2) & 3;
            uint64_t h = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
            return h ^ ((flags | f2) & 3);
        }
    };
};
}
}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp AltHashF_T;
typedef Scaleform::HashsetCachedEntry<NodeT, AltHashF_T> EntryT;
typedef Scaleform::HashSetBase<NodeT, AltHashF_T, AltHashF_T, Scaleform::AllocatorLH<NodeT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422dd7a0
template <>
template <>
void TargetHashSet::RemoveAlt<Scaleform::GFx::FontHandle* >(Scaleform::GFx::FontHandle* const& key)
{
    if (pTable == 0)
        return;

    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & pTable->SizeMask;

    EntryT* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == index) {
        if (!e->IsEndOfChain()) {
            EntryT* nextEntry = &E(e->NextInChain);
            e->Clear();
            new (e) EntryT(*nextEntry);
            e = nextEntry;
        }
    } else {
        E(prevIndex).NextInChain = e->NextInChain;
    }

    e->Clear();
    pTable->EntryCount--;
}
}   // namespace f4m_1422dd7a0

// @f4 0x1422dd910
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:567
namespace f4m_1422dd920 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace GFx {
class FontData {
public:
    virtual ~FontData();
    virtual const char* GetName() const;
    uint8_t unk08[0x14];
    uint32_t Flags;
};
class FontHandle {
public:
    uint8_t unk00[0x18];
    uint32_t OverriddenFontFlags;
    uint32_t unk1c;
    String FontName;
    uint64_t unk28;
    FontData* pFont;
};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool IsSearch;
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), IsSearch(o.IsSearch) {}
        bool operator==(const NodePtr& o) const;
    };
    struct NodePtrHashOp {
        __forceinline uint64_t operator()(const NodePtr& n) const {
            FontHandle* p = n.pNode;
            const char* name;
            if (p->FontName.GetSize() == 0) {
                name = p->pFont->GetName();
            } else {
                name = p->FontName.ToCStr();
            }
            uint32_t f1 = p->OverriddenFontFlags;
            uint32_t f2 = p->pFont->Flags;
            uint32_t flags = (f1 | f2) & 3;
            uint64_t h = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
            return h ^ ((flags | f2) & 3);
        }
    };
};
}
}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp AltHashF_T;
typedef Scaleform::HashsetCachedEntry<NodeT, AltHashF_T> EntryT;
typedef Scaleform::HashSetBase<NodeT, AltHashF_T, AltHashF_T, Scaleform::AllocatorLH<NodeT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422dd920
template <>
template <>
void TargetHashSet::Iterator::RemoveAlt<NodeT >(const NodeT& key)
{
    TargetHashSet* ph = pHash;
    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & ph->pTable->SizeMask;

    EntryT* e = &ph->E(index);

    if (e->IsEmpty() || (e->GetCachedHash(ph->pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(ph->pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &ph->E(index);
    }

    if (index == Index) {
        if (naturalIndex == index) {
            if (!e->IsEndOfChain()) {
                EntryT* nextEntry = &ph->E(e->NextInChain);
                e->Clear();
                new (e) EntryT(*nextEntry);
                Index--;
                e = nextEntry;
            }
        } else {
            ph->E(prevIndex).NextInChain = e->NextInChain;
        }

        e->Clear();
        ph->pTable->EntryCount--;
    }
}
}   // namespace f4m_1422dd920

// @f4 0x1422dda90
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:741
namespace f4m_1422ddaa0 {
// src: PC_PDB_2019 0x1422ddaa0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace GFx {
class FontHandle;
}

struct __declspec(align(16)) NodePtr
{
    GFx::FontHandle* pNode;
    bool SearchedForNonDeviceFont;

    NodePtr() { }
    NodePtr(GFx::FontHandle* pnode) : pNode(pnode), SearchedForNonDeviceFont(false) { }
    NodePtr(const NodePtr& o) : pNode(o.pNode), SearchedForNonDeviceFont(o.SearchedForNonDeviceFont) { }
};

struct CachedEntry
{
    SPInt NextInChain;
    UPInt HashValue;
    NodePtr Value;

    CachedEntry() : NextInChain(-2) { }
    CachedEntry(const NodePtr& key, SPInt next) : NextInChain(next), Value(key) { }
    CachedEntry(const CachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) { }
    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt mask) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
};

struct TableType
{
    UPInt EntryCount;
    UPInt SizeMask;
};

struct HashSetBaseView
{
    TableType* pTable;

    CachedEntry& E(UPInt index)
    {
        return *(((CachedEntry*) (pTable + 1)) + index);
    }
};

} // namespace Scaleform

extern "C" void Scaleform_HashSetBase_setRawCapacity(void* self, void* context, unsigned __int64 capacity);

// src: PC_PDB_2019 0x1422ddaa0
void Scaleform_HashSetBase_add(Scaleform::HashSetBaseView* self,
                   void* pmemAddr,
                   Scaleform::GFx::FontHandle* const& key,
                   Scaleform::UPInt hashValue)
{
    // CheckExpand (inlined)
    if (!self->pTable)
        Scaleform_HashSetBase_setRawCapacity(self, pmemAddr, 8);
    else if (self->pTable->EntryCount * 5 > self->pTable->SizeMask * 4 + 4)
        Scaleform_HashSetBase_setRawCapacity(self, pmemAddr, self->pTable->SizeMask * 2 + 2);

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;

    Scaleform::UPInt index = hashValue;
    Scaleform::CachedEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty())
    {
        new (naturalEntry) Scaleform::CachedEntry(Scaleform::NodePtr(key), -1);
    }
    else
    {
        Scaleform::UPInt blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        Scaleform::CachedEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index)
        {
            new (blankEntry) Scaleform::CachedEntry(*naturalEntry);
            unsigned char npbuf[16];
            *(Scaleform::GFx::FontHandle**)npbuf = key;
            npbuf[8] = 0;
            memcpy(&naturalEntry->Value, npbuf, 16);
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = (Scaleform::SPInt)naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;)
            {
                Scaleform::CachedEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (Scaleform::SPInt)index)
                {
                    new (blankEntry) Scaleform::CachedEntry(*naturalEntry);
                    e->NextInChain = (Scaleform::SPInt)blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            unsigned char npbuf[16];
            *(Scaleform::GFx::FontHandle**)npbuf = key;
            npbuf[8] = 0;
            memcpy(&naturalEntry->Value, npbuf, 16);
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_1422ddaa0

// @f4 0x1422ddc10
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:741
namespace f4m_1422ddc20 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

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
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx {
class FontHandle {};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool bFlag;
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), bFlag(o.bFlag) {}
    };
    struct NodePtrHashOp {};
};
}

typedef GFx::FontManager::NodePtr ValT;
typedef GFx::FontManager::NodePtrHashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorLH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422ddc20
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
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
}
}   // namespace f4m_1422ddc20

// @f4 0x1422ddd50
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:681
namespace f4m_1422ddd60 {
struct VTableObj_1422ddd60;

struct VTableObjVtbl_1422ddd60 {
    void* unk00;                                        
    const char* (*unk08)(VTableObj_1422ddd60* self);    
};

struct VTableObj_1422ddd60 {
    VTableObjVtbl_1422ddd60* vtbl;                      
    uint64_t unk08;                                     
    uint64_t unk10;                                     
    uint32_t unk18;                                     
    uint32_t flags1c;                                   
};

struct StringObj_1422ddd60 {
    uint64_t unk00;                                     
    uint32_t unk08;                                     
    char text[1];                                       
};

struct Node_1422ddd60 {
    uint64_t unk00;                                     
    uint64_t unk08;                                     
    uint64_t unk10;                                     
    uint32_t flags18;                                   
    uint32_t unk1c;                                     
    uint64_t taggedString;                              
    uint64_t unk28;                                     
    VTableObj_1422ddd60* obj30;                         
};

struct TableState_1422ddd60 {
    uint64_t unk00;                                     
    uint64_t mask;                                      
};

struct Table_1422ddd60 {
    TableState_1422ddd60* state;                        
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, size_t length, uint32_t seed);
uint64_t Scaleform_HashSetBase_findIndexCore(Table_1422ddd60* table, Node_1422ddd60** key, uint64_t value);

uint64_t Scaleform_HashSetBase_findIndex(Table_1422ddd60* table, Node_1422ddd60** key)
{
    if (table->state == 0)
        return (uint64_t)-1;

    Node_1422ddd60* node = *key;
    StringObj_1422ddd60* strObj = (StringObj_1422ddd60*)(node->taggedString & ~(uint64_t)3);
    const char* text;
    if ((strObj->unk00 & 0x7fffffffffffffffULL) == 0) {
        VTableObj_1422ddd60* obj = node->obj30;
        text = obj->vtbl->unk08(obj);
    } else {
        text = strObj->text;
    }

    VTableObj_1422ddd60* obj = node->obj30;
    uint32_t flags18 = node->flags18;
    uint32_t objFlags = obj->flags1c;
    uint32_t flags = (flags18 | objFlags) & 3;
    size_t length = strlen(text);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(text, length, 0x1505);
    uint64_t value = (hash ^ ((flags | objFlags) & 3)) & table->state->mask;
    return Scaleform_HashSetBase_findIndexCore(table, key, value);
}
}   // namespace f4m_1422ddd60

// @f4 0x1422dde10
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:681
namespace f4m_1422dde20 {
struct HashContext_1422dde20 {
    void* table;                 
};

struct NameInfo_1422dde20 {
    const char* name;            
    uint32_t flags;              
};

struct TableBlock_1422dde20 {
    uint64_t unk00;              
    uint64_t mask;               
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* name, size_t length, uint32_t seed);
uint64_t Scaleform_HashSetBase_findIndexCore_2(HashContext_1422dde20* context, NameInfo_1422dde20* info, uint64_t value);

uint64_t Scaleform_HashSetBase_findIndex_2(HashContext_1422dde20* context, NameInfo_1422dde20* info)
{
    if (context->table == 0)
        return (uint64_t)-1;

    const char* name = info->name;
    size_t length = strlen(name);

    uint32_t flags = info->flags;
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(name, length, 0x1505);
    uint64_t value = (hash ^ (flags & 3)) & ((TableBlock_1422dde20*)context->table)->mask;
    return Scaleform_HashSetBase_findIndexCore_2(context, info, value);
}
}   // namespace f4m_1422dde20

// @f4 0x1422dde90
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:700
namespace f4m_1422ddea0 {
// src: PC_PDB_2019 0x1422ddea0

namespace Scaleform {

class String {
public:
    static int CompareNoCase(const char* pstr1, const char* pstr2);
};

struct StringData {
    unsigned __int64 Size;
    long RefCount;
    char Data[1];
};

class StringLH {
    StringData* pData;

public:
    StringData* GetData() const
    {
        return (StringData*)((unsigned __int64)pData & ~(unsigned __int64)3);
    }
    bool IsEmpty() const
    {
        return (GetData()->Size & 0x7fffffffffffffffull) == 0;
    }
    const char* ToCStr() const { return GetData()->Data; }
};

namespace GFx {

class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;

    char pad0[0x14];
    unsigned FontFlags;

    unsigned GetFontFlags() const { return FontFlags; }
};

enum FontFlagBits {
    FF_CreateFont_Mask = 0x00000010,
    FF_DeviceFont      = 0x00000100,
    FF_BoldItalic      = 0x00000203
};

class FontHandle {
public:
    char pad0[0x18];
    unsigned OverridenFontFlags;
    unsigned pad1;
    StringLH FontName;
    float FontScaleFactor;
    unsigned pad2;
    Font* pFont;

    Font* GetFont() const { return pFont; }
    unsigned GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }
    const char* GetFontName() const
    {
        return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr();
    }
};

struct NodePtr {
    FontHandle* pNode;
    mutable bool SearchedForNonDeviceFont;

    NodePtr() { }
    NodePtr(FontHandle* pnode) : pNode(pnode), SearchedForNonDeviceFont(false) { }
    NodePtr(const NodePtr& other) : pNode(other.pNode),
        SearchedForNonDeviceFont(other.SearchedForNonDeviceFont) { }

    bool operator==(const NodePtr& other) const
    {
        if (pNode == other.pNode)
            return true;
        enum { FontFlagsMask = FF_CreateFont_Mask | FF_DeviceFont | FF_BoldItalic };
        unsigned ourFlags   = pNode->GetFontFlags() & FontFlagsMask;
        unsigned otherFlags = other.pNode->GetFontFlags() & FontFlagsMask;
        return ((ourFlags == otherFlags) &&
            !String::CompareNoCase(pNode->GetFontName(), other.pNode->GetFontName()));
    }
};

} // namespace GFx
} // namespace Scaleform

namespace Scaleform {

struct HashTableHeader {
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct CachedEntry {
    __int64 NextInChain;
    unsigned __int64 HashValue;
    GFx::NodePtr Value;
};

struct HashSetBaseView {
    HashTableHeader* pTable;

    const CachedEntry& E(unsigned __int64 index) const
    {
        return ((const CachedEntry*)(pTable + 1))[index];
    }
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1422ddea0
__int64 Scaleform_HashSetBase_findIndexCore(const Scaleform::HashSetBaseView* self,
                      Scaleform::GFx::FontHandle* const& key,
                      unsigned __int64 hashValue)
{
    unsigned __int64 index = hashValue;
    const Scaleform::CachedEntry* e = &self->E(index);

    if (e->NextInChain == -2 || e->HashValue != index)
        return -1;

    for (;;)
    {
        if (e->HashValue == hashValue && e->Value == key)
            return index;

        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            return -1;

        e = &self->E(index);
    }
}
}   // namespace f4m_1422ddea0

// @f4 0x1422ddfc0
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:700
namespace f4m_1422ddfd0 {
// src: PC_PDB_2019 0x1422ddfd0

namespace Scaleform {
class String {
public:
    static int CompareNoCase(const char* a, const char* b);
};
}

struct Font {
    virtual const char* slot0();
    virtual const char* getName();
    char pad08[0x14];               // +0x08..0x1b
    unsigned int Flags;             // +0x1c
};

struct Node {
    void* vptr;                     // +0x00
    char pad08[0x10];               // +0x08..0x17
    unsigned int FontStyle;         // +0x18
    char pad1c[4];                  // +0x1c
    uintptr_t NameData;             // +0x20
    char pad28[8];                  // +0x28..0x2f
    Font* pFont;                    // +0x30
    unsigned int fontFlags() const { return pFont->Flags; }
    const char* fontName() const { return pFont->getName(); }
};

struct FontKey {
    const char* pFontName;          // +0x00
    unsigned int FontStyle;         // +0x08
};

struct NodePtr {
    Node* pNode;                    // +0x00
    char pad08[8];                  // +0x08..0x0f
    bool operator==(const FontKey& key) const
    {
        unsigned int flags = key.FontStyle;
        unsigned int wanted = flags & 0x313u;
        unsigned int mask = ((flags & 0x300u) ? 0x300u : 0u) | (flags & 0x10u) | 3u;
        unsigned int allowed = pNode->fontFlags() | pNode->FontStyle;
        if ((mask & allowed) != wanted)
            return false;
        uintptr_t base = pNode->NameData & ~3ull;
        const char* name;
        if ((*(uint64_t*)base & 0x7fffffffffffffffULL) == 0)
            name = pNode->fontName();
        else
            name = (const char*)(base + 0xc);
        return Scaleform::String::CompareNoCase(name, key.pFontName) == 0;
    }
};

struct Entry {
    int64_t Next;                   // +0x00
    uint64_t Hash;                  // +0x08
    NodePtr Value;                  // +0x10 (16 bytes)
};
struct Table {
    char hdr[0x10];                 // +0x00
    Entry entries[1];               // +0x10
};
struct HashSet {
    Table* pTable;                  // +0x00
};

__int64 Scaleform_HashSetBase_findIndexCore_2(HashSet* self, const FontKey* key, uint64_t hashValue)
{
    uint64_t index = hashValue;
    const Entry* e = &self->pTable->entries[index];

    if (e->Next == -2 || e->Hash != index)
        return -1;

    for (;;)
    {
        if (e->Hash == hashValue && e->Value == *key)
            return index;

        index = e->Next;
        if (index == (uint64_t)-1)
            return -1;
        e = &self->pTable->entries[index];
    }
}
}   // namespace f4m_1422ddfd0

// @f4 0x1422de240
// Scaleform::GFx::FontHandle::FontHandle   gfx_fontmanager.h:63
namespace f4m_1422de250 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

extern unsigned char DAT_142edf9d0[];
void GFx_Resource_AddRef(void*);
void Text_FontHandle_ctor(void*, void*);

void* GFx_FontHandle_ctor(Object* apArg1, Object2* apArg2)
{
    Text_FontHandle_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142edf9d0;
    if (apArg2->m38 != 0)
    {
        GFx_Resource_AddRef(apArg2->m38);
    }
    apArg1->m38 = apArg2->m38;
    return apArg1;
}
}   // namespace f4m_1422de250

// @f4 0x1422de290
// Scaleform::Render::Text::FontHandle::FontHandle   text_fontmanager.h:81
namespace f4m_1422de2a0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422de2a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142edf9c8[];
void Scaleform_RefCountImpl_AddRef(uint8_t*);
void Scaleform_StringLH_CopyConstructHelper(uint8_t*, uint8_t*);

struct Vol1422de2a0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Text_FontHandle_ctor(uint8_t* a0, uint8_t* a1)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol1422de2a0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142edf9c8;
    *(uint64_t*)((a0 + 0x20) - 0x10) = *(uint64_t*)(a1 + 0x10);
    *(uint32_t*)((a0 + 0x20) - 0x8) = *(uint32_t*)(a1 + 0x18);
    Scaleform_StringLH_CopyConstructHelper((a0 + 0x20), (a1 + 0x20));
    *(uint32_t*)(a0 + 0x28) = *(uint32_t*)(a1 + 0x28);
    if ((*(uint64_t*)(a1 + 0x30) != (uint64_t)0)) {
        Scaleform_RefCountImpl_AddRef((uint8_t*)*(uint64_t*)(a1 + 0x30));
    }
    *(uint64_t*)(a0 + 0x30) = *(uint64_t*)(a1 + 0x30);
    return (uint64_t)a0;
}
}   // namespace f4m_1422de2a0

// @f4 0x1422de3c0
// Scaleform::GFx::FontManager::FontManager   gfx_fontmanager.cpp:98
namespace f4m_1422de3d0 {
// src: PC_PDB_2019 0x1422de3d0
// Scaleform::GFx::FontManager::FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate)
// (Scaleform/GFx/GFx_FontManager.cpp): a font manager that looks fonts up through a weak resource library.

extern const void* const DAT_142ee7c48[];   // Scaleform::GFx::FontManager vtable

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        String();
        ~String();

        void* pData;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    // src: Scaleform SDK (HashSetLH: a pointer to the table)
    template <class C>
    class HashSetLH
    {
    public:
        HashSetLH() : pTable(0) {}

        void* pTable;
    };

    // src: Scaleform SDK (Array: data, size, capacity)
    template <class T>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        size_t Size;
        size_t Capacity;
    };

namespace Render
{
namespace Text
{
    // src: PC_PDB_2019 (Scaleform::Render::Text::FontManagerBase, reduced)
    class __declspec(novtable) FontManagerBase : public RefCountImplCore
    {
    protected:
        // The final class's vtable is not named in the symbol map: it is passed in.
        FontManagerBase(const void* const* pvtable) { *reinterpret_cast<const void* const**>(this) = pvtable; }
    };
}
}

namespace GFx
{
    class MovieDataDef;
    class MovieDefImpl;
    class MovieImpl;
    class FontHandle;
    class ResourceWeakLib;
    class FontManagerStates;

    // src: PC_PDB_2019 (Scaleform::GFx::FontMap)
    class FontMap
    {
    public:
        enum MapFontFlags
        {
            MFF_Original = 0x10
        };

        // src: PC_PDB_2019 (Scaleform::GFx::FontMap::MapEntry)
        class MapEntry
        {
        public:
            MapEntry() : ScaleFactor(1.0f), Flags(MFF_Original) {}

            String Name;            // 00
            float ScaleFactor;      // 08
            MapFontFlags Flags;     // 0c
        };
    };

    // src: PC_PDB_2019 (Scaleform::GFx::FontManager)
    class __declspec(novtable) FontManager : public Render::Text::FontManagerBase
    {
    public:
        struct NodePtr;

        FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate);

    private:
        void commonInit();

        HashSetLH<NodePtr> CreatedFonts;            // 10
        Array<Ptr<MovieDataDef> > FontMovies;       // 18
        MovieDefImpl* pDefImpl;                     // 30
        ResourceWeakLib* pWeakLib;                  // 38
        FontManagerStates* pState;                  // 40
        Ptr<FontHandle> pEmptyFont;                 // 48
        FontMap::MapEntry FontMapEntry;             // 50
        MovieImpl* pMovie;                          // 60
        Ptr<FontHandle> pIMECandidateFont;          // 68
    };

    FontManager::FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate) throw()
        : FontManagerBase(DAT_142ee7c48)
    {
        pMovie = 0;
        pDefImpl = 0;
        pWeakLib = pweakLib;
        pState = pstate;
        commonInit();
    }
}
}
}   // namespace f4m_1422de3d0

// @f4 0x1422de4c0
// Scaleform::GFx::FontMap::MapEntry::MapEntry   gfx_loader.h:918
namespace f4m_1422de4d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void Scaleform_String_ctor(void*);

void* FontMap_MapEntry_ctor(Object* apArg1)
{
    Scaleform_String_ctor(apArg1);
    apArg1->m8 = 0x3f800000;
    apArg1->mc = 0x10;
    return apArg1;
}
}   // namespace f4m_1422de4d0

// @f4 0x1422de520
// Scaleform::GFx::MovieDefImpl::SearchInfo::SearchInfo
namespace f4m_1422de530 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void Scaleform_String_ctor(void*);

void* MovieDefImpl_SearchInfo_ctor(Object* apArg1)
{
    apArg1->m8 = 0;
    Scaleform_String_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_1422de530

// @f4 0x1422de550
// Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2,Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_1422de560 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1422de560

// @f4 0x1422de5c0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy> >::~ArrayBa
namespace f4m_1422de5d0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1422de5d0

// @f4 0x1422de630
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Ptr<Scale
namespace f4m_1422de640 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1422de640

// @f4 0x1422de6a0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,Scaleform::AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::P   sf_array.h:94
namespace f4m_1422de6b0 {
void GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace f4m_1422de6b0

// @f4 0x1422de710
// Scaleform::HashSet<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::NodePt   sf_hash.h:919
namespace f4m_1422de720 {
// src: PC_PDB_2019 0x1422de720
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap_1422de720
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap_1422de720* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

struct Entry_1422de720
{
    __int64 NextInChain;
    char rest[0x20 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType_1422de720
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1422de720
{
    Entry_1422de720& E(unsigned __int64 index) { return ((Entry_1422de720*)(pTable + 1))[index]; }
    ~HashSet_1422de720()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry_1422de720* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
    TableType_1422de720* pTable;
};

void Scaleform_HashSet_dtor(HashSet_1422de720* p)
{
    p->~HashSet_1422de720();
}
}   // namespace f4m_1422de720

// @f4 0x1422de780
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:202
namespace f4m_1422de790 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedEntry {};

namespace GFx {
namespace FontManager {

struct NodePtr
{
    char payload[0x18];
};
struct NodePtrHashOp {};

}
}

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    GFx::FontManager::NodePtr value;
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1422de790
template <>
HashSetBase<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp,
            AllocatorLH<GFx::FontManager::NodePtr, 2>, HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
                entry.nextInChain = -2;
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1422de790

// @f4 0x1422de7e0
// Scaleform::HashSetLH<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,2,Scaleform::HashsetCachedEntry<Scaleform::GFx::FontMana   sf_hash.h:976
namespace f4m_1422de7f0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedEntry {};

namespace GFx {
namespace FontManager {

struct NodePtr
{
    char payload[0x18];
};
struct NodePtrHashOp {};

}
}

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    GFx::FontManager::NodePtr value;
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase()
    {
        if (pTable)
        {
            uint64_t mask = pTable->sizeMask;
            for (uint64_t i = 0; i <= mask; ++i)
            {
                SetEntry& entry = pTable->entries[i];
                if (entry.nextInChain != -2)
                    entry.nextInChain = -2;
            }
            GlobalHeap::get().Free(pTable);
            pTable = 0;
        }
    }

    SetTable* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
public:
    ~HashSetLH();
};

// src: PC_PDB_2019 0x1422de7f0
template <>
HashSetLH<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp, 2,
          HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >::~HashSetLH()
{
}

}
}   // namespace f4m_1422de7f0

// @f4 0x1422de860
// Scaleform::GFx::FontManager::~FontManager   gfx_fontmanager.cpp:114
namespace f4m_1422de870 {
// src: PC_PDB_2019 0x1422de870

struct ScaleformHeap {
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
    virtual void Free(void* ptr);
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142ee7c48[];
extern void* DAT_142ee7c28[];

void Scaleform_RefCountImpl_Release(void* apRefCountVImpl);
void Scaleform_RefCountImplCore_dtor(void* apRefCountImplCore);

namespace Scaleform {

namespace GFx {
class Resource {
public:
    void Release();
};
class MovieDataDef : public Resource {};
class FontHandle;
class MovieDefImpl;
class ResourceWeakLib;
class FontManagerStates;
class MovieImpl;
} // namespace GFx

template <class T>
class RefPtr {
public:
    T* pObject;

    ~RefPtr() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }
};

template <class T>
class ResourcePtr {
public:
    T* pObject;

    ~ResourcePtr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

struct StringDataDesc {
    size_t Size;
    volatile long RefCount;
};

class String {
public:
    uintptr_t pData;

    ~String() {
        StringDataDesc* desc = reinterpret_cast<StringDataDesc*>(pData & ~uintptr_t(3));
        if (_InterlockedDecrement(&desc->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(desc);
        }
    }
};

struct HashEntry {
    intptr_t NextInChain;
    uint8_t pad08[0x18];
};

struct HashTable {
    size_t EntryCount;
    size_t SizeMask;
    HashEntry Entries[1];
};

class CreatedFontsHashSet {
public:
    HashTable* pTable;

    ~CreatedFontsHashSet() {
        if (pTable) {
            for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
                HashEntry& e = pTable->Entries[i];
                if (e.NextInChain != -2) {
                    e.NextInChain = -2;
                }
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
};

class FontMoviesArray {
public:
    ResourcePtr<GFx::MovieDataDef>* Data;
    size_t Size;
    size_t PolicyCapacity;

    ~FontMoviesArray() {
        size_t count = Size;
        ResourcePtr<GFx::MovieDataDef>* p = Data + count - 1;
        while (count) {
            p->~ResourcePtr<GFx::MovieDataDef>();
            --p;
            --count;
        }
        if (Data) {
            Scaleform_Memory_pGlobalHeap->Free(Data);
        }
    }
};

struct FontMapEntryStruct {
    String Name;
    uint64_t Extra;
};

struct FontManager {
    void** vtable;                                  // 00
    int32_t RefCount;                               // 08
    uint32_t pad0C;                                 // 0C
    CreatedFontsHashSet CreatedFonts;               // 10
    FontMoviesArray FontMovies;                     // 18
    GFx::MovieDefImpl* pDefImpl;                    // 30
    GFx::ResourceWeakLib* pWeakLib;                 // 38
    GFx::FontManagerStates* pState;                 // 40
    RefPtr<GFx::FontHandle> pEmptyFont;             // 48
    FontMapEntryStruct FontMapEntry;                // 50
    GFx::MovieImpl* pMovie;                         // 60
    RefPtr<GFx::FontHandle> pIMECandidateFont;      // 68

    void GFx_FontManager_dtor();
};

void FontManager::GFx_FontManager_dtor() {
    vtable = DAT_142ee7c48;
    pIMECandidateFont.~RefPtr<GFx::FontHandle>();
    FontMapEntry.Name.~String();
    pEmptyFont.~RefPtr<GFx::FontHandle>();
    FontMovies.~FontMoviesArray();
    CreatedFonts.~CreatedFontsHashSet();
    vtable = DAT_142ee7c28;
    Scaleform_RefCountImplCore_dtor(this);
}

} // namespace Scaleform
}   // namespace f4m_1422de870

// @f4 0x1422de9a0
// Scaleform::GFx::MovieDefImpl::SearchInfo::~SearchInfo
namespace f4m_1422de9b0 {
struct Object_1422de9b0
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

struct Owner_1422de9b0
{
    uint64_t unk00;
    uint64_t unk08;
    uintptr_t blockHandle;
};

extern Object_1422de9b0* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor(void* object);

void MovieDefImpl_SearchInfo_dtor(Owner_1422de9b0* owner)
{
    void* block = (void*)(owner->blockHandle & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)((uint8_t*)block + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    Scaleform_HashSetBase_dtor(&owner->unk08);
}
}   // namespace f4m_1422de9b0

// @f4 0x1422de9e0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,75>::operator new   sf_refcount.h:223
namespace f4m_1422de9f0 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x4b;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1422de9f0

// @f4 0x1422dea10
// Scaleform::Ptr<Scaleform::GFx::FontHandle>::operator=   sf_refcount.h:455
namespace f4m_1422dea20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422dea20

// @f4 0x1422dea50
// Scaleform::Ptr<Scaleform::GFx::FontLib>::operator=   sf_refcount.h:455
namespace f4m_1422dea60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_2(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422dea60

// @f4 0x1422dea90
// Scaleform::Ptr<Scaleform::GFx::FontMap>::operator=   sf_refcount.h:455
namespace f4m_1422deaa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_3(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422deaa0

// @f4 0x1422dead0
// Scaleform::Ptr<Scaleform::GFx::FontProvider>::operator=   sf_refcount.h:455
namespace f4m_1422deae0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_4(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422deae0

// @f4 0x1422deb10
// Scaleform::Ptr<Scaleform::GFx::Translator>::operator=   sf_refcount.h:455
namespace f4m_1422deb20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_5(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422deb20

// @f4 0x1422debf0
// Scaleform::GFx::FontManager::NodePtr::operator==   gfx_fontmanager.h:135
namespace f4m_1422dec00 {
namespace Scaleform {
    // src: PC_PDB_2019 (class name). The data pointer's low two bits are flags.
    class String {
    public:
        struct DataDesc {
            unsigned __int64 Size;   // top bit is a flag
            volatile int RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<unsigned __int64>(3)); }
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffffull; }
        const char* ToCStr() const { return GetData()->Data; }

        static int CompareNoCase(const char* a, const char* b);

        unsigned __int64 HeapTypeData;
    };

    namespace Render {
        // src: PC_PDB_2019 (class name)
        class Font {
        public:
            virtual ~Font();
            virtual const char* GetName() const;

            unsigned int GetFontFlags() const { return Flags; }

            uint8_t unk08[0x1c - 0x08];
            unsigned int Flags;
        };
    }

    namespace GFx {
        // src: PC_PDB_2019 (class name)
        class FontHandle {
        public:
            const char* GetFontName() const { return FontName.GetSize() == 0 ? pFont->GetName() : FontName.ToCStr(); }
            unsigned int GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }

            uint8_t unk00[0x18];
            unsigned int OverridenFontFlags;
            uint8_t unk1C[0x20 - 0x1c];
            String FontName;
            uint8_t unk28[0x30 - 0x28];
            Render::Font* pFont;
        };

        // src: PC_PDB_2019 (class name)
        class FontManager {
        public:
            enum {
                FontFlagsMask = 0x313
            };

            // src: PC_PDB_2019 (pNode, SearchedForNonDeviceFont)
            struct NodePtr {
                bool operator==(const NodePtr& other) const;

                FontHandle* pNode;
                bool SearchedForNonDeviceFont;
            };
        };
    }
}

// src: PC_PDB_2019 0x1422dec00
bool Scaleform::GFx::FontManager::NodePtr::operator==(const NodePtr& other) const
{
    if (pNode == other.pNode) {
        return true;
    }
    return ((pNode->GetFontFlags() ^ other.pNode->GetFontFlags()) & FontFlagsMask) == 0 &&
           String::CompareNoCase(pNode->GetFontName(), other.pNode->GetFontName()) == 0;
}
}   // namespace f4m_1422dec00

// @f4 0x1422decb0
// Scaleform::GFx::FontManager::NodePtr::operator==   gfx_fontmanager.h:149
namespace f4m_1422decc0 {
// src: PC_PDB_2019 0x1422decc0
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    unsigned __int64 HeapTypeBits;
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
    bool IsEmpty() const { return GetData()->GetSize() == 0; }
    static int CompareNoCase(const char* a, const char* b);
};

namespace GFx {

class Font
{
public:
    virtual ~Font();
    virtual const char* GetName() const;
    char pad[0x14];
    unsigned int Flags; // +0x1c
    unsigned int GetFontFlags() const { return Flags; }
};

class FontHandle
{
public:
    char pad[0x18];
    unsigned int OverridenFontFlags; // +0x18
    String FontName;                 // +0x20
    char pad28[8];
    Font* pFont;                     // +0x30
    const char* GetFontName() const { return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr(); }
    unsigned int GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }
};

class FontManager
{
public:
    struct FontKey
    {
        const char* pFontName;
        unsigned int FontStyle;
    };
    struct NodePtr
    {
        FontHandle* pNode;
        bool operator==(const FontKey& key) const;
    };
};

bool FontManager::NodePtr::operator==(const FontKey& key) const
{
    unsigned int matchFlags = ((key.FontStyle & 0x300) ? 0x300 : 0) | (key.FontStyle & 0x10) | 3;
    return ((matchFlags & pNode->GetFontFlags()) == (key.FontStyle & 0x313)) &&
           (String::CompareNoCase(pNode->GetFontName(), key.pFontName) == 0);
}

}
}
}   // namespace f4m_1422decc0

// @f4 0x1422def60
// Scaleform::GFx::FontManager::NodePtrHashOp::operator()   gfx_fontmanager.h:173
namespace f4m_1422def70 {
struct HashInput_1422def70
{
    const char* text;    
    uint32_t value;      
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, size_t length, uint32_t seed);

uint64_t FontManager_NodePtrHashOp_op_call(void* unused, HashInput_1422def70* input)
{
    const char* text = input->text;
    size_t length = strlen(text);
    uint32_t value = input->value;
    return Scaleform_String_BernsteinHashFunctionCIS(text, length, 0x1505) ^ (value & 3);
}
}   // namespace f4m_1422def70

// @f4 0x1422defa0
// Scaleform::GFx::FontManager::NodePtrHashOp::operator()   gfx_fontmanager.h:159
namespace f4m_1422defb0 {
namespace Scaleform
{
	class String
	{
	public:
		struct DataDesc
		{
			size_t Size;
			int RefCount;
			char Data[1];
		};

		DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<uintptr_t>(pData) & ~static_cast<uintptr_t>(3)); }
		bool IsEmpty() const { return (GetData()->Size & 0x7FFFFFFFFFFFFFFF) == 0; }
		const char* ToCStr() const { return GetData()->Data; }
		static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);

		void* pData;
	};

	namespace Render
	{
		class Font
		{
		public:
			virtual void Unk00();
			virtual const char* GetName() const;

			unsigned GetFontFlags() const { return Flags; }

			uint8_t unk08[0x14];
			unsigned Flags;
		};
	}

	namespace GFx
	{
		class FontHandle
		{
		public:
			const char* GetFontName() const { return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr(); }
			unsigned GetFontFlags() const { return FontFlags | pFont->GetFontFlags(); }

			uint8_t unk00[0x18];
			unsigned FontFlags;
			uint32_t pad1C;
			String FontName;
			uint64_t unk28;
			Render::Font* pFont;
		};

		class FontManager
		{
		public:
			struct NodePtr
			{
				FontHandle* pNode;
				bool SearchedForNonDeviceFont;
			};

			struct NodePtrHashOp
			{
				size_t operator()(const NodePtr& other) const;
			};
		};

		// src: PC_PDB_2019 0x1422defb0
		size_t FontManager::NodePtrHashOp::operator()(const NodePtr& other) const
		{
			const FontHandle* node = other.pNode;
			const char* name = node->GetFontName();
			const unsigned flags = node->FontFlags;
			const unsigned fontFlags = node->pFont->GetFontFlags();
			const unsigned mergedFlags = (flags | fontFlags) & 3;
			return String::BernsteinHashFunctionCIS(name, strlen(name)) ^ ((fontFlags | mergedFlags) & 3);
		}
	}
}
}   // namespace f4m_1422defb0

// @f4 0x1422df020
// Scaleform::GFx::FontManager::NodePtrHashOp::operator()   gfx_fontmanager.h:166
namespace f4m_1422df030 {
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        uintptr_t Size;     // 0x00
        int32_t RefCount;   // 0x08
        char Data[1];       // 0x0c
    };

    static uint64_t BernsteinHashFunctionCIS(const void* data, uint64_t size, uint64_t seed);

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(uintptr_t)3); }
    const char* ToCStr() const { return GetData()->Data; }
    uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }

    uintptr_t pData;
};

namespace GFx {

class Font
{
public:
    virtual void Slot0();
    virtual const char* GetName() const;        // 0x08

    char pad08[0x14];
    uint32_t FontFlags;                         // 0x1c
};

class FontHandle
{
public:
    char pad00[0x18];
    uint32_t Style;                             // 0x18
    char pad1c[4];
    String Name;                                // 0x20
    char pad28[8];
    Font* pFont;                                // 0x30
};

class FontManager
{
public:
    struct NodePtrHashOp
    {
        uint64_t operator()(const FontHandle* pnode) const;
    };
};

// src: PC_PDB_2019 0x1422df030
uint64_t FontManager::NodePtrHashOp::operator()(const FontHandle* pnode) const
{
    const char* name = pnode->Name.GetSize() == 0 ? pnode->pFont->GetName() : pnode->Name.ToCStr();
    uint32_t style = pnode->Style;
    uint32_t fontFlags = pnode->pFont->FontFlags;
    uint32_t combined = (style | fontFlags) & 3;
    uint64_t hash = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
    return hash ^ ((combined | fontFlags) & 3);
}

}}
}   // namespace f4m_1422df030

// @f4 0x1422df0a0
// Scaleform::Ptr<Scaleform::GFx::MovieDataDef>::`scalar deleting destructor'
namespace f4m_1422df0b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void op_delete(void*);
void GFx_Resource_Release(void*, int);

void* Scaleform_Ptr_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        GFx_Resource_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422df0b0

// @f4 0x1422df0e0
// Scaleform::RefCountBase<Scaleform::Render::Text::FontManagerBase,74>::`scalar deleting destructor'
namespace f4m_1422df0f0 {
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
}   // namespace f4m_1422df0f0

// @f4 0x1422df120
// Scaleform::GFx::FontManager::`scalar deleting destructor'
namespace f4m_1422df130 {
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
void GFx_FontManager_dtor(void*, int);

void* GFx_FontManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_FontManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422df130

// @f4 0x1422df160
// Scaleform::Render::Text::FontManagerBase::`scalar deleting destructor'
namespace f4m_1422df170 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee7c28[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Text_FontManagerBase_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee7c28;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422df170

// @f4 0x1422df1b0
// Scaleform::GFx::AddSearchInfo   gfx_fontmanager.cpp:290
namespace f4m_1422df1c0 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_StringBuffer_AppendString(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AddSearchInfo(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_FontFlagsToString(uint64_t);

void Scaleform_GFx_AddSearchInfo_2(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint32_t argument7)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    Scaleform_StringBuffer_ctor((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument5), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    value1 = Scaleform_GFx_FontFlagsToString((uint64_t)(argument7));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)DAT_142c4bb83;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    Scaleform_GFx_AddSearchInfo((uint64_t)(argument1), (uint64_t)(value2));
    Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  }
  return;
}
}   // namespace f4m_1422df1c0

// @f4 0x1422df2b0
// Scaleform::GFx::AddSearchInfo   gfx_fontmanager.cpp:249
namespace f4m_1422df2c0 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_StringBuffer_AppendString(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AddSearchInfo(uint64_t, uint64_t);

void Scaleform_GFx_AddSearchInfo_3(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t *value1;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    Scaleform_StringBuffer_ctor((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = (uint8_t *)DAT_142c4bb83;
    if (buffer38[0] != (uint8_t *)0x0) {
      value1 = buffer38[0];
    }
    Scaleform_GFx_AddSearchInfo((uint64_t)(argument1), (uint64_t)(value1));
    Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  }
  return;
}
}   // namespace f4m_1422df2c0

// @f4 0x1422df360
// Scaleform::GFx::AddSearchInfo   gfx_fontmanager.cpp:273
namespace f4m_1422df370 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_StringBuffer_AppendString(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AddSearchInfo(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_FontFlagsToString(uint64_t);

void Scaleform_GFx_AddSearchInfo_4(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8, uint32_t argument9)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    Scaleform_StringBuffer_ctor((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = Scaleform_GFx_FontFlagsToString((uint64_t)(argument5));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument7), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument8), (uint64_t)(0xffffffffffffffff));
    value1 = Scaleform_GFx_FontFlagsToString((uint64_t)(argument9));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)DAT_142c4bb83;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    Scaleform_GFx_AddSearchInfo((uint64_t)(argument1), (uint64_t)(value2));
    Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  }
  return;
}
}   // namespace f4m_1422df370

// @f4 0x1422df490
// Scaleform::GFx::AddSearchInfo   gfx_fontmanager.cpp:260
namespace f4m_1422df4a0 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_StringBuffer_AppendString(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AddSearchInfo(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_FontFlagsToString(uint64_t);

void Scaleform_GFx_AddSearchInfo_5(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,uint64_t argument6)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    Scaleform_StringBuffer_ctor((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = Scaleform_GFx_FontFlagsToString((uint64_t)(argument5));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)DAT_142c4bb83;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    Scaleform_GFx_AddSearchInfo((uint64_t)(argument1), (uint64_t)(value2));
    Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  }
  return;
}
}   // namespace f4m_1422df4a0

// @f4 0x1422dff40
// Scaleform::GFx::FontManager::FontKey::CalcHashCode   gfx_fontmanager.h:110
namespace f4m_1422dff50 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef uint32_t UInt32;

class String {
public:
    static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
};

namespace GFx {

class FontManager {
public:
    // A font's name and style, the key of the font cache.
    struct FontKey {
        // The style bits of the font flags that take part in the key.
        enum { FF_Style_Mask = 3 };

        static UPInt CalcHashCode(const char* pname, UPInt namelen, unsigned int fontFlags);

        const char* pFontName;
        unsigned int FontStyle;
    };
};

// The hash of a font key: the case-insensitive hash of the name mixed with the style bits.  src: PC_PDB_2019 0x1422dff50
UPInt FontManager::FontKey::CalcHashCode(const char* pname, UPInt namelen, unsigned int fontFlags)
{
    UPInt hash = String::BernsteinHashFunctionCIS(pname, namelen);
    return hash ^ (fontFlags & FF_Style_Mask);
}

}
}
}   // namespace f4m_1422dff50

// @f4 0x1422dff70
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:414
namespace f4m_1422dff80 {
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
}   // namespace f4m_1422dff80

// @f4 0x1422dffc0
// Scaleform::GFx::FontManagerStates::CheckStateChange   gfx_fontmanager.cpp:56
namespace f4m_1422dffd0 {
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform
{
namespace GFx
{

class FontLib;
class FontMap;
class FontProvider;
class Translator;

template <class T>
class Ptr_2dffd0
{
public:
    T* pObject;

    Ptr_2dffd0& operator=(T* p)
    {
        if (p != nullptr)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject != nullptr)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
        return *this;
    }

    bool operator!=(T* p) const
    {
        return pObject != p;
    }
};

class FontManagerStates
{
public:
    uint8_t pad00[0x18];
    Ptr_2dffd0<FontLib> pFontLib;
    Ptr_2dffd0<FontMap> pFontMap;
    Ptr_2dffd0<FontProvider> pFontProvider;
    Ptr_2dffd0<Translator> pTranslator;
    void* pDelegate;

    unsigned char CheckStateChange(FontLib* pfontLib, FontMap* pfontMap, FontProvider* pfontProvider, Translator* ptranslator);
};

// src: PC_PDB_2019 0x1422dffd0
unsigned char FontManagerStates::CheckStateChange(FontLib* pfontLib, FontMap* pfontMap, FontProvider* pfontProvider, Translator* ptranslator)
{
    unsigned char changed = 0;

    if (pFontLib != pfontLib)
    {
        changed = 1;
        pFontLib = pfontLib;
    }
    if (pFontMap != pfontMap)
    {
        changed |= 2;
        pFontMap = pfontMap;
    }
    if (pFontProvider != pfontProvider)
    {
        changed |= 4;
        pFontProvider = pfontProvider;
    }
    if (pTranslator != ptranslator)
    {
        changed |= 8;
        pTranslator = ptranslator;
    }
    return changed;
}

}
}
}   // namespace f4m_1422dffd0

// @f4 0x1422e00b0
// Scaleform::GFx::FontManager::CleanCache   gfx_fontmanager.cpp:773
namespace f4m_1422e00c0 {
// src: PC_PDB_2019 0x1422e00c0

extern "C" void* const Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct FontHandle {
    char base[0x10];
    void* pFontManager;
};

struct NodePtr {
    FontHandle* pNode;
    bool SearchedForNonDeviceFont;
    char pad[7];
};

struct HashsetCachedEntry {
    SPInt NextInChain;
    UPInt HashValue;
    NodePtr Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType {
    UPInt EntryCount;
    UPInt SizeMask;
    HashsetCachedEntry Entries[1];
};

struct AllocNode {
    void** vtbl;
};

class HashSetLH {
public:
    TableType* pTable;

    HashsetCachedEntry& E(UPInt i) { return pTable->Entries[i]; }
    const HashsetCachedEntry& E(UPInt i) const { return pTable->Entries[i]; }

    struct ConstIterator {
        const HashSetLH* pHash;
        SPInt Index;

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetLH* h, SPInt index) : pHash(h), Index(index) {}

        const NodePtr& operator*() const { return pHash->E((UPInt)Index).Value; }
        const NodePtr* operator->() const { return &operator*(); }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                ++Index;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E((UPInt)Index).IsEmpty())
                    ++Index;
            }
        }

        bool IsEnd() const
        {
            return pHash == 0 || pHash->pTable == 0 ||
                   Index > (SPInt)pHash->pTable->SizeMask;
        }
        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd()) return true;
            return pHash == it.pHash && Index == it.Index;
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }
    };

    struct Iterator : public ConstIterator {
        Iterator() : ConstIterator(0, 0) {}
        Iterator(const HashSetLH* h, SPInt index) : ConstIterator(h, index) {}
        NodePtr& operator*() const
        {
            return const_cast<HashSetLH*>(ConstIterator::pHash)->E((UPInt)ConstIterator::Index).Value;
        }
        NodePtr* operator->() const { return &operator*(); }
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            ++i0;
        return Iterator(this, (SPInt)i0);
    }
    Iterator End() { return Iterator(0, 0); }

    void Clear()
    {
        if (pTable)
        {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; ++i)
            {
                HashsetCachedEntry* e = &E(i);
                if (!e->IsEmpty())
                    e->NextInChain = -2;
            }
            AllocNode* heap = (AllocNode*)Scaleform_Memory_pGlobalHeap;
            void** vt = heap->vtbl;
            ((void(__fastcall*)(AllocNode*, void*))vt[12])(heap, pTable);
            pTable = 0;
        }
    }
};

class FontManager {
    char basePad[8];
    HashSetLH CreatedFonts;
public:
    virtual void CleanCache();
};

void FontManager::CleanCache()
{
    for (HashSetLH::Iterator it = CreatedFonts.Begin(); it != CreatedFonts.End(); ++it)
    {
        FontHandle* phandle = it->pNode;
        phandle->pFontManager = 0;
    }
    CreatedFonts.Clear();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422e00c0

// @f4 0x1422e01a0
// Scaleform::GFx::FontManager::CleanCacheFor   gfx_fontmanager.cpp:783
namespace f4m_1422e01b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontManager.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422e01b0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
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
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringLH : public String
{
};
class StringBuffer
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt       NextInChain;
    UPInt       HashValue;
    C           Value;
    bool    IsEmpty() const          { return NextInChain == -2;  }
    bool    IsEndOfChain() const     ;
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    Clear();
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C&    operator * () const
        {
            return pHash->E(Index).Value;
        }
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
        void Remove()
        {
            RemoveAlt(operator*());
        }
        template <class K>
        void RemoveAlt(const K& key)
        {
            SelfType*   phash = const_cast<SelfType*>(ConstIterator::pHash);
            UPInt       hashValue = AltHashF()(key);
            SPInt       index     = hashValue & phash->pTable->SizeMask;
            Entry*      e = &phash->E(index);
            if (e->IsEmpty() || (e->GetCachedHash(phash->pTable->SizeMask) != (UPInt)index))
                return;
            SPInt   naturalIndex = index;
            SPInt   prevIndex    = -1;
            while ((e->GetCachedHash(phash->pTable->SizeMask) != (UPInt)naturalIndex) || !(e->Value == key))
            {
                prevIndex   = index;
                index       = e->NextInChain;
                if (index == -1)
                    return;
                e = &phash->E(index);
            }
            if (index == (SPInt)ConstIterator::Index)
            {
                if (naturalIndex == index)
                {
                    if (!e->IsEndOfChain())
                    {
                        Entry*  enext = &phash->E(e->NextInChain);
                        e->Clear();
                        new (e) Entry(*enext);
                        e = enext;
                        --ConstIterator::Index;
                    }
                }
                else
                {
                    phash->E(prevIndex).NextInChain = e->NextInChain;
                }
                e->Clear();
                phash->pTable->EntryCount --;
            }
            else
                ((void)0);
        }
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
private:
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
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
struct ASStringNodeHolder
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic               = 0x0001,
        FF_Bold                 = 0x0002,
        FF_BoldItalic           = FF_Bold | FF_Italic,
        FF_Style_Mask           = FF_BoldItalic,
        FF_DeviceFont           = 0x0010,
        FF_NativeHinting        = 0x0020,
        FF_NotResolved          = 0x0040,
        FF_RasterOnly           = 0x0080,
        FF_CodePage_Mask        = 0x0300,
        FF_CodePage_Unicode     = 0x0000,
        FF_CodePage_Ansi        = 0x0100,
        FF_CodePage_ShiftJis    = 0x0200,
        FF_CreateFont_Mask     = FF_Style_Mask | FF_CodePage_Mask,
        FF_GlyphShapesStripped  = 0x1000,
        FF_HasLayout            = 0x2000,
        FF_WideCodes            = 0x4000,
        FF_PixelAligned         = 0x8000,
        FF_DistanceFieldAlpha   = 0x10000
    };
};
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding
{
    friend class MovieDefImpl;
};
}}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
    FontManagerBase*    pFontManager;
    unsigned            OverridenFontFlags;
    StringLH            FontName;
    float               FontScaleFactor;
    Ptr<Font>           pFont;
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace GFx {
class FontHandle : public Render::Text::FontHandle
{
    friend class FontManager;
public:
    Ptr<MovieDef>   pSourceMovieDef;
};
class FontManager : public Render::Text::FontManagerBase
{
public:
    struct NodePtr
    {
        FontHandle* pNode;
        mutable bool SearchedForNonDeviceFont;
        bool operator == (const NodePtr& other) const;
    };
    struct NodePtrHashOp
    {
        UPInt  operator() (const NodePtr& other) const;
    };
    typedef HashSetLH<NodePtr, NodePtrHashOp, NodePtrHashOp> FontSet;
protected:
    FontSet                 CreatedFonts;
public:
    void                    CleanCacheFor(MovieDefImpl* pdefImpl);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl : public MovieDef
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
}}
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
}
namespace Scaleform { namespace GFx {
void FontManager::CleanCacheFor(MovieDefImpl* pdefImpl)
{
    for(FontSet::Iterator it = CreatedFonts.Begin(); it != CreatedFonts.End(); ++it)
    {
        FontHandle* phandle = it->pNode;
        if (phandle->pSourceMovieDef == pdefImpl)
        {
            phandle->pFontManager = 0;
            it.Remove();
        }
    }
}
}}
}   // namespace f4m_1422e01b0

// @f4 0x1422e0280
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:236
namespace f4m_1422e0290 {
// src: PC_PDB_2019 0x1422e0290 (Scaleform/GFx/GFx_FontManager.cpp)

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
class AllocatorLH
{
public:
    static void Free(void* p) { Memory::Free(p); }
};

// src: Scaleform SDK (HashsetCachedEntry)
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

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void Clear()
    {
        if (pTable) {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++) {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }

    TableType* pTable;
};

namespace GFx {

class FontManager
{
public:
    struct Node;

    // src: PC_PDB_2019 (FontManager::NodePtr)
    struct NodePtr
    {
        Node* pNode;
        UPInt unk08;   // second word (the hash entry stride is 0x20)
    };

    struct NodePtrHashOp
    {
    };
};

}

template class HashSetBase<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp,
                           AllocatorLH<GFx::FontManager::NodePtr, 2>,
                           HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >;

}
}   // namespace f4m_1422e0290

// @f4 0x1422e06f0
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDataDef> >::DestructArray   sf_allocator.h:365
namespace f4m_1422e0700 {
namespace Scaleform {

namespace GFx {
struct MovieDataDef;
}

template <typename T>
struct Ptr {
    T* pObject; // src: PC_PDB_2019 0x1422e0700
};

template <typename T>
struct ConstructorMov {
    static void DestructArray(T* p, unsigned __int64 count); // src: PC_PDB_2019 0x1422e0700
};

} // namespace Scaleform

void GFx_Resource_Release(void* resource);

void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>>::DestructArray(
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef>* p,
    unsigned __int64 count)
{
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef>* current = p + count - 1;

    if (count == 0)
        return;

    do
    {
        Scaleform::GFx::MovieDataDef* object = current->pObject;
        if (object != nullptr)
            GFx_Resource_Release(object);
        --current;
        --count;
    } while (count != 0);
}
}   // namespace f4m_1422e0700

// @f4 0x1422e16c0
// Scaleform::GFx::FontFlagsToString   gfx_fontmanager.cpp:141
namespace f4m_1422e16d0 {
extern char* StrFlags;
extern char* DAT_1438718a8;
extern char* DAT_1438718b0;
extern char* DAT_1438718b8;
extern char* DAT_1438718c0;
extern char* DAT_1438718c8;
extern char* DAT_1438718d0;
extern char* DAT_1438718d8;

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x1422e16d0
const char* FontFlagsToString(unsigned int matchFontFlags)
{
    if (matchFontFlags == 0)
        return StrFlags;
    unsigned style = matchFontFlags & 3;
    if (matchFontFlags & 0x10)
    {
        if ((unsigned char)style == 3)
            return DAT_1438718d8;
        if (matchFontFlags & 2)
            return DAT_1438718c8;
        char* r = DAT_1438718c0;
        if (matchFontFlags & 1)
            r = DAT_1438718d0;
        return r;
    }
    if ((unsigned char)style == 3)
        return DAT_1438718b8;
    if (matchFontFlags & 2)
        return DAT_1438718a8;
    char* r = StrFlags;
    if (matchFontFlags & 1)
        r = DAT_1438718b0;
    return r;
}

}}
}   // namespace f4m_1422e16d0

// @f4 0x1422e1730
// Scaleform::HashsetCachedEntry<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp>::Free   sf_hash.h:172
namespace f4m_1422e1740 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
};


void Scaleform_HashsetCachedEntry_Free(Object* apArg1)
{
    apArg1->m0 = -2;
}
}   // namespace f4m_1422e1740

// @f4 0x1422e1740
// Scaleform::HashsetCachedEntry<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp>::GetCachedHash   sf_hash.h:162
namespace f4m_1422e1750 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedEntry_GetCachedHash();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedEntry_GetCachedHash()
{
    return form;
}
}   // namespace f4m_1422e1750

// @f4 0x1422e1750
// Scaleform::GFx::FontManager::GetEmptyFont   gfx_fontmanager.cpp:767
namespace f4m_1422e1760 {
extern void Scaleform_RefCountImpl_AddRef(uint64_t);

uint64_t GFx_FontManager_GetEmptyFont(int64_t argument1)
{
  Scaleform_RefCountImpl_AddRef((uint64_t)(*(uint64_t *)(argument1 + 0x48)));
  return *(uint64_t *)(argument1 + 0x48);
}
}   // namespace f4m_1422e1760

// @f4 0x1422e1880
// Scaleform::GFx::FontManagerStates::GetStateAddRef   gfx_fontmanager.cpp:25
namespace f4m_1422e1890 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

void Scaleform_RefCountImpl_AddRef(void*, int);

void* GFx_FontManagerStates_GetStateAddRef(Object* apArg1, int apArg2)
{
    if (apArg2 == 0x14)
    {
        if (apArg1->m8 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg1->m8, apArg2);
        }
        return apArg1->m8;
    }
    if (apArg2 == 0x17)
    {
        if (apArg1->m10 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg1->m10, apArg2);
        }
        return apArg1->m10;
    }
    if (apArg2 == 0x16)
    {
        if (apArg1->m18 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg1->m18, apArg2);
        }
        return apArg1->m18;
    }
    if (apArg2 == 1)
    {
        if (apArg1->m20 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg1->m20, apArg2);
        }
        return apArg1->m20;
    }
    return apArg1->m28->vf3(apArg2);
}
}   // namespace f4m_1422e1890

// @f4 0x1422e1990
// Scaleform::GFx::FontManager::RemoveFontHandle   gfx_fontmanager.cpp:121
namespace f4m_1422e19a0 {
extern void Scaleform_HashSetBase_RemoveAlt(uint64_t, uint64_t);

void GFx_FontManager_RemoveFontHandle(int64_t argument1,int64_t argument2)
{

  if (argument2 != *(int64_t *)(argument1 + 0x48)) {
    Scaleform_HashSetBase_RemoveAlt((uint64_t)(argument1 + 0x10), (uint64_t)(&argument2));
  }
  return;
}
}   // namespace f4m_1422e19a0

// @f4 0x1422e19c0
// Scaleform::SFstrncpy   sf_std.h:156
namespace f4m_1422e19d0 {
void strncpy_s(void*);

void* Scaleform_SFstrncpy(void* apArg1)
{
    strncpy_s(apArg1);
    return apArg1;
}
}   // namespace f4m_1422e19d0

// @f4 0x1422e19f0
// Scaleform::GFx::FontManager::SetIMECandidateFont   gfx_fontmanager.cpp:747
namespace f4m_1422e1a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void GFx_FontManager_SetIMECandidateFont(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    apArg1->m68 = apArg2;
}
}   // namespace f4m_1422e1a00

// @f4 0x1422e1bb0
// Scaleform::HashSetBase<Scaleform::GFx::FontManager::NodePtr,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::GFx::FontManager::NodePtrHashOp,Scaleform::AllocatorLH<Scaleform::GFx::FontManager::No   sf_hash.h:829
namespace f4m_1422e1bc0 {
// src: PC_PDB_2019 0x1422e1bc0

extern "C" void Scaleform_RefCountImpl_Release(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform {
class String {
public:
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;
    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);
};

namespace GFx {
class Font {
public:
    virtual void vfn0();
    virtual const char* GetName();
    uint64_t fields[2];
    uint32_t flagsPad;
    uint32_t Flags;
};

class FontHandle {
public:
    uint64_t baseFields[3];
    uint32_t OverriddenFontFlags;
    String FontName;
    uint64_t handleMember;
    Font* pFont;
};

struct FontManager {
    struct NodePtr {
        FontHandle* pNode;
        bool SearchedForNonDeviceFont;
    };
    struct NodePtrHashOp {
        __forceinline size_t operator()(const NodePtr& data) const {
            FontHandle* node = data.pNode;
            String::DataDesc* desc = reinterpret_cast<String::DataDesc*>(
                node->FontName.HeapTypeBits & ~uintptr_t(3));
            const char* name;
            if ((desc->Size & 0x7fffffffffffffffULL) == 0) {
                name = node->pFont->GetName();
            } else {
                name = desc->Data;
            }
            uint32_t fontFlags = node->pFont->Flags;
            uint32_t matchFlags = (node->OverriddenFontFlags | fontFlags) & 3;
            size_t len = strlen(name);
            size_t h = String::BernsteinHashFunctionCIS(name, len, 5381);
            return h ^ ((matchFlags | fontFlags) & 3);
        }
    };
};
}}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp HashFT;
typedef Scaleform::AllocatorLH<NodeT, 2> AllocT;
typedef Scaleform::HashsetCachedEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, HashFT, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1422e1bc0

// @f4 0x142b241b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b241c0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b241c0
