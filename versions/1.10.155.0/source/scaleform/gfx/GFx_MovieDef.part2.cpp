#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421ee690
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:741
namespace f4m_1421ee6a0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

namespace GFx { class ResourceId { public: uint32_t Id; }; }

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee6a0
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
}   // namespace f4m_1421ee6a0

// @f4 0x1421ee800
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:741
namespace f4m_1421ee810 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee810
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
}   // namespace f4m_1421ee810

// @f4 0x1421ee950
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:741
namespace f4m_1421ee960 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee960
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
}   // namespace f4m_1421ee960

// @f4 0x1421eeaa0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:741
namespace f4m_1421eeab0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH_HashNode& operator=(const StringLH_HashNode& src);
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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
class Resource {
public:
    void AddRef();
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ResourceHandle(const ResourceHandle& src) : HType(src.HType), pResource(src.pResource) {
        if (HType == 0 && pResource) {
            pResource->AddRef();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {};
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421eeab0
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
}   // namespace f4m_1421eeab0

// @f4 0x1421eefc0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >,Scaleform::HashNode<Scaleform::GFx::ResourceId,Scalefor   sf_hash.h:741
namespace f4m_1421eefd0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

namespace GFx { class ResourceId { public: uint32_t Id; }; }

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421eefd0
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace f4m_1421eefd0

// @f4 0x1421ef170
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>,Scaleform::HashNode<Scaleform::String,bool,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scal   sf_hash.h:741
namespace f4m_1421ef180 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef180
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace f4m_1421ef180

// @f4 0x1421ef300
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<unsigned int,Scaleform::String::NoCaseHashFunctor>::NodeHashF,Scalef   sf_hash.h:741
namespace f4m_1421ef310 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef310
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace f4m_1421ef310

// @f4 0x1421ef490
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:741
namespace f4m_1421ef4a0 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    void operator=(const NodeRef& src);

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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
class Resource {
public:
    void AddRef();
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ResourceHandle(const ResourceHandle& src) : HType(src.HType), pResource(src.pResource) {
        if (HType == 0 && pResource) {
            pResource->AddRef();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {};
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef4a0
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace f4m_1421ef4a0

// @f4 0x1421ef620
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:741
namespace f4m_1421ef630 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef630
template <>
template <>
void TargetHashSet::add<String >(void* pmemAddr, const String& key, uint64_t hashValue)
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
}   // namespace f4m_1421ef630

// @f4 0x1421ef770
// Scaleform::HashSetBase<Scaleform::String,Scaleform::String::NoCaseHashFunctor,Scaleform::String::NoCaseHashFunctor,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::HashsetCachedEntry<Scaleform::   sf_hash.h:741
namespace f4m_1421ef780 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef780
template <>
template <>
void TargetHashSet::add<StringLH >(void* pmemAddr, const StringLH& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace f4m_1421ef780

// @f4 0x1421f11c0
// Scaleform::GFx::MovieDefImpl::BindTaskData::BindTaskData   gfx_moviedef.cpp:1847
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f11d0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDefImpl::BindTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca368[];
// GFx::LoadUpdateSync vftable (no symbol-map name)
extern const void* const DAT_142eca278[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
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
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }

        DataDesc* pData;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        char Data[40];
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class K, class V, int SID>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class ShapeMeshProvider;
    }

    namespace GFx
    {
        class MovieDefImpl;
        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
        };

        class ResourceBinding
        {
        public:
            ResourceBinding(MemoryHeap* pheap);
            void SetOwnerDefImpl(MovieDefImpl* powner)
            {
                Lock::Locker lock(&ResourceLock);
                pOwnerDefImpl = powner;
            }

            MemoryHeap* pHeap;
            unsigned ResourceCount;
            void* pResources;
            Lock ResourceLock;
            bool Frozen;
            MovieDefImpl* pOwnerDefImpl;
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& path, bool* usebilinearSmoothing = 0, bool* pisVideo = 0);
        };

        class MovieDataDef : public Resource
        {
        public:
            enum MovieDataType
            {
                MT_Empty,
                MT_Flash,
                MT_Image
            };

            struct LoadTaskData
            {
                char Pad[72];
                String FileURL;
                unsigned FileBytes;
            };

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
            virtual void vf60();
            virtual void vf68();
            virtual void vf70();
            virtual void vf78();
            virtual unsigned GetLoadingFrame() const;

            const char* GetFileURL() const { return pData->FileURL.ToCStr(); }

            char Pad[48];
            MovieDataType MovieType;
            LoadTaskData* pData;
        };

        class SF_NOVTABLE LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        public:
            LoadUpdateSync() : RefCountBase<LoadUpdateSync, 264>(DAT_142eca278), LoadFinished(false) {}

            Mutex mMutex;
            WaitCondition WC;
            bool LoadFinished;
        };

        class MovieDefImpl
        {
        public:
            class SF_NOVTABLE BindTaskData : public RefCountBase<BindTaskData, 2>
            {
            public:
                BindTaskData(MemoryHeap* pheap, MovieDataDef* pdataDef, MovieDefImpl* pdefImpl, unsigned loadFlags, bool fullyLoaded);

                MemoryHeap* pHeap;
                Ptr<MovieDataDef> pDataDef;
                MovieDefImpl* pDefImpl_Unsafe;
                unsigned LoadFlags;
                ResourceBinding mResourceBinding;
                ArrayLH<Ptr<MovieDefImpl>, 264> ImportSourceMovies;
                Lock ImportSourceLock;
                ArrayLH<Ptr<MovieDefImpl>, 264> ResourceImports;
                HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider>, 2> BoundShapeMeshProviders;
                volatile unsigned BindState;
                Ptr<LoadUpdateSync> pBindUpdate;
                volatile unsigned BindingFrame;
                volatile unsigned long BytesLoaded;
                volatile bool BindingCanceled;
            };
        };

        // src: PC_PDB_2019 0x1421f11d0
        MovieDefImpl::BindTaskData::BindTaskData(MemoryHeap* pheap, MovieDataDef* pdataDef, MovieDefImpl* pdefImpl, unsigned loadFlags, bool fullyLoaded)
            : RefCountBase<BindTaskData, 2>(DAT_142eca368), pHeap(pheap), pDataDef(pdataDef), pDefImpl_Unsafe(pdefImpl), mResourceBinding(pheap)
        {
            mResourceBinding.SetOwnerDefImpl(pdefImpl);
            LoadFlags = loadFlags;
            BindingCanceled = false;
            BindingFrame = 0;
            BytesLoaded = 0;
            BindState = 0;

            if (pdataDef->MovieType != MovieDataDef::MT_Image || !LoaderImpl::IsProtocolImage(pdataDef->GetFileURL()))
                pBindUpdate = *new LoadUpdateSync();

            if (fullyLoaded)
            {
                BindingFrame = pDataDef->GetLoadingFrame();
                BytesLoaded = pDataDef->pData->FileBytes;
            }
        }
    }
}
}   // namespace f4m_1421f11d0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f15f0
// Scaleform::GFx::GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData   gfx_moviedef.cpp:1068
namespace f4m_1421f1600 {
// src: PC_PDB_2019 0x1421f1600
// Scaleform/GFx/GFx_MovieDef.cpp: the key of a loaded movie data definition (file name, modify time, file opener
// and image creator).

namespace Scaleform
{
    class RefCountVImpl;
}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* object);   // Scaleform::RefCountVImpl::AddRef (not bound yet)
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* object);   // Scaleform::RefCountVImpl::Release (not bound yet)
extern const void* const DAT_142eca730[];               // GFxMovieDataDefFileKeyData vtable

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        String();
        void operator=(const char* pstr);

        void* pData;
    };

    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;          // 08
    };

    // src: Scaleform (RefCountVImpl: AddRef/Release of virtually released objects)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
        void Release() { Scaleform_RefCountImpl_Release(this); }
    };

    // src: Scaleform (Ptr<C>)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr& operator=(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pobj;
            return *this;
        }

        C* pObject;
    };

namespace GFx
{
    // src: PC_PDB_2019 (reduced)
    class FileOpener : public RefCountVImpl
    {
    };

    // src: PC_PDB_2019 (reduced)
    class ImageCreator : public RefCountVImpl
    {
    };

    // src: Scaleform (RefCountBase<C, Stat>); the final class's vtable has no name in the map, so the store the
    // compiler makes once the bases are built is written here.
    template <class C, int Stat>
    class __declspec(novtable) RefCountBase : public RefCountImplCore
    {
    public:
        RefCountBase() { *reinterpret_cast<const void* const**>(this) = DAT_142eca730; }
    };

    // src: PC_PDB_2019
    class __declspec(novtable) GFxMovieDataDefFileKeyData : public RefCountBase<GFxMovieDataDefFileKeyData, 2>
    {
    public:
        GFxMovieDataDefFileKeyData(const char* pfilename, __int64 modifyTime, FileOpener* pfileOpener,
                                   ImageCreator* pimageCreator);

        String FileName;                    // 10
        Ptr<FileOpener> pFileOpener;        // 18
        __int64 ModifyTime;                 // 20
        Ptr<ImageCreator> pImageCreator;    // 28
    };

    GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData(const char* pfilename, __int64 modifyTime,
                                                           FileOpener* pfileOpener, ImageCreator* pimageCreator)
    {
        FileName = pfilename;
        ModifyTime = modifyTime;
        pFileOpener = pfileOpener;
        pImageCreator = pimageCreator;
    }
}
}
}   // namespace f4m_1421f1600

// @f4 0x1421f16d0
// Scaleform::GFx::GFxMovieDefImplKey::GFxMovieDefImplKey   gfx_moviedef.cpp:2271
namespace f4m_1421f16e0 {
extern void* DAT_142eca8b0;

namespace Scaleform {

class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore
{
public:
    RefCountImpl() { *reinterpret_cast<void**>(this) = &DAT_142eca8b0; }
};

namespace GFx {

class Resource
{
public:
    void AddRef();
};

class MovieDataDef : public Resource
{
};

class MovieDefBindStates
{
public:
    void Scaleform_RefCountImpl_AddRef();
    void AddRef() { Scaleform_RefCountImpl_AddRef(); }
};

}

template <class C>
class Ptr
{
public:
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    C* pObject;
};

namespace GFx {

class __declspec(novtable) GFxMovieDefImplKey : public RefCountImpl
{
public:
    GFxMovieDefImplKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates);

    Ptr<MovieDataDef> pDataDef;
    Ptr<MovieDefBindStates> pBindStates;
};

// src: PC_PDB_2019 0x1421f16e0
GFxMovieDefImplKey::GFxMovieDefImplKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates)
    : pDataDef(pdataDef), pBindStates(pbindStates)
{
}

}
}
}   // namespace f4m_1421f16e0

// @f4 0x1421f18e0
// Scaleform::GFx::MovieDataDef::LoadTaskData::LoadTaskData   gfx_moviedef.cpp:284
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f18f0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDataDef::LoadTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca290[];
// GFx::LoadUpdateSync vftable (no symbol-map name)
extern const void* const DAT_142eca278[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        void AddRef();
        void Release();
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(C& robj) : pObject(&robj) {}
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }

        DataDesc* pData;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        char Data[40];
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class K, class V, int SID>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };


    class StringLH : public String
    {
    public:
        StringLH(const char* pdata);
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        volatile T Value;
    };

    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() { this->Value = 0; }
    };

    template <class T>
    class AutoPtr
    {
    public:
        AutoPtr() : pObject(0), Owner(true) {}

        T* pObject;
        bool Owner;
    };

    template <class K, class V>
    class HashUncachedLH
    {
    public:
        HashUncachedLH() : pTable(0) {}

        void* pTable;
    };

    template <int StatType>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap* pheap);
        void operator delete(void* p);
    };

    namespace Render
    {
        class SF_NOVTABLE ShapeDataInterface : public RefCountBase<ShapeDataInterface, 2>
        {
        public:
            void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* pheap);
            void operator delete(void* p);
        };
    }

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void AddRef();
            void Release();
            void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* pheap);
            void operator delete(void* p);
        };

        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                IdType_InternalConstant = 0x10000,
                IdType_GradientImage = 0x50000
            };

            ResourceId(unsigned id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class CharacterDef : public Resource
        {
        public:
            enum
            {
                CharId_EmptyMovieClip = ResourceId::IdType_InternalConstant | 1,
                CharId_EmptyTextField = ResourceId::IdType_InternalConstant | 2,
                CharId_EmptyButton = ResourceId::IdType_InternalConstant | 3,
                CharId_EmptyShape = ResourceId::IdType_InternalConstant | 4
            };
        };

        class MovieDataDef;

        class SpriteDef : public CharacterDef
        {
        public:
            SpriteDef(MovieDataDef* pdataDef);
            void InitEmptyClipDef();

            char Pad[0x58];
        };

        class TextFieldDef : public CharacterDef
        {
        public:
            TextFieldDef();
            void InitEmptyTextDef();

            char Pad[0x88];
        };

        class ButtonDef : public CharacterDef
        {
        public:
            ButtonDef();

            char Pad[0x58];
        };

        class ShapeDataBase : public Render::ShapeDataInterface
        {
        public:
            enum EmptyShape
            {
                Empty_Shape
            };

            ShapeDataBase(EmptyShape);

            const unsigned char* Paths;
            unsigned char Flags;
        };

        class ConstShapeNoStyles : public ShapeDataBase
        {
        public:
            ConstShapeNoStyles() : ShapeDataBase(Empty_Shape) {}
            virtual ~ConstShapeNoStyles();
        };

        class SwfShapeCharacterDef : public CharacterDef
        {
        public:
            SwfShapeCharacterDef(ShapeDataBase* shapeData);

            char Pad[0x28];
        };

        class PathAllocator : public NewOverrideBase<258>
        {
        public:
            PathAllocator(unsigned pageSize = 0x2000);

            void* pFirstPage;
            void* pLastPage;
            unsigned short FreeBytes;
            unsigned short DefaultPageSize;
        };

        class DataAllocator
        {
        public:
            DataAllocator(MemoryHeap* pheap) : pHeap(pheap)
            {
                pAllocations = 0;
                pCurrent = 0;
                BytesLeft = 0;
            }

            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        class MovieHeaderData
        {
        public:
            MovieHeaderData();

            char Data[128];
        };

        class LoaderImpl
        {
        public:
            static bool IsProtocolImage(const String& path, bool* usebilinearSmoothing = 0, bool* pisVideo = 0);
        };

        class SF_NOVTABLE LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        public:
            LoadUpdateSync() : RefCountBase<LoadUpdateSync, 264>(DAT_142eca278), LoadFinished(false) {}

            Mutex mMutex;
            WaitCondition WC;
            bool LoadFinished;
        };

        class MovieDef : public Resource
        {
        };
        struct FrameBindData;
        struct ImportData;
        struct FontDataUseNode;
        struct ResourceDataNode;

        class MovieDataDef : public Resource
        {
        public:
            enum MovieDataType
            {
                MT_Empty,
                MT_Flash,
                MT_Image
            };

            enum MovieLoadState
            {
                LS_Uninitialized,
                LS_LoadingFrames,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            struct DefBindingData
            {
                AtomicPtr<FrameBindData> pFrameData;
                FrameBindData* pFrameDataLast;
                AtomicPtr<ImportData> pImports;
                ImportData* pImportsLast;
                AtomicPtr<FontDataUseNode> pFonts;
                FontDataUseNode* pFontsLast;
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;

                DefBindingData() : pFrameDataLast(0), pImportsLast(0), pFontsLast(0), pResourceNodesLast(0) {}
            };

            class SF_NOVTABLE LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 2>
            {
            public:
                LoadTaskDataBase(MemoryHeap* pheap) : TagMemAllocator(pheap), pPathAllocator(0) {}

                DataAllocator TagMemAllocator;
                PathAllocator* pPathAllocator;
            };

            struct Frame
            {
                void* pTagPtrList;
                UPInt TagCount;
            };

            struct SceneInfo;

            class SF_NOVTABLE LoadTaskData : public LoadTaskDataBase
            {
            public:
                LoadTaskData(MovieDataDef* pdataDef, const char* purl, MemoryHeap* pheap);

                void AddResource(ResourceId rid, Resource* pres);

                MemoryHeap* pHeap;
                Ptr<MemoryHeap> pImageHeap;
                StringLH FileURL;
                MovieHeaderData Header;
                unsigned FileAttributes;
                unsigned char* pMetadata;
                unsigned MetadataSize;
                MovieLoadState LoadState;
                unsigned LoadingFrame;
                volatile bool LoadingCanceled;
                unsigned TagCount;
                Ptr<LoadUpdateSync> pFrameUpdate;
                DefBindingData BindData;
                unsigned ResIndexCounter;
                Lock ResourceLock;
                Ptr<MovieDef> pExtMovieDef;
                HashUncachedLH<ResourceId, void*> Resources;
                HashLH<String, void*, 2> Exports;
                HashLH<ResourceId, StringLH, 2> InvExports;
                Lock PlaylistLock;
                ArrayLH<Frame, 2> Playlist;
                ArrayLH<Frame, 2> InitActionList;
                int InitActionsCnt;
                HashLH<String, unsigned, 2> NamedFrames;
                ResourceId GradientIdGenerator;
                unsigned long SwdHandle;
                AutoPtr<ArrayLH<SceneInfo, 2> > Scenes;
            };

            char Pad[48];
            MovieDataType MovieType;
        };

        // src: PC_PDB_2019 0x1421f18f0
        MovieDataDef::LoadTaskData::LoadTaskData(MovieDataDef* pdataDef, const char* purl, MemoryHeap* pheap)
            : LoadTaskDataBase(pheap), pHeap((*reinterpret_cast<const void* const**>(this) = DAT_142eca290, pheap)), FileURL(purl),
              GradientIdGenerator(ResourceId::IdType_GradientImage)
        {
            FileAttributes = 0;
            pMetadata = 0;
            MetadataSize = 0;
            pPathAllocator = new (pHeap) PathAllocator();
            LoadState = LS_Uninitialized;
            LoadingFrame = 0;
            TagCount = 0;
            LoadingCanceled = false;
            ResIndexCounter = 0;
            InitActionsCnt = 0;

            if (pdataDef->MovieType != MT_Image || !LoaderImpl::IsProtocolImage(purl))
                pFrameUpdate = *new LoadUpdateSync();

            Ptr<SpriteDef> pemptySprite = *new (pHeap) SpriteDef(pdataDef);
            pemptySprite->InitEmptyClipDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyMovieClip), pemptySprite);

            Ptr<TextFieldDef> pemptyTextField = *new (pHeap) TextFieldDef();
            pemptyTextField->InitEmptyTextDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyTextField), pemptyTextField);

            Ptr<ButtonDef> pemptyButton = *new (pHeap) ButtonDef();
            AddResource(ResourceId(CharacterDef::CharId_EmptyButton), pemptyButton);

            Ptr<SwfShapeCharacterDef> pemptyShape = *new (pHeap) SwfShapeCharacterDef(Ptr<ShapeDataBase>(*new (pHeap) ConstShapeNoStyles()));
            AddResource(ResourceId(CharacterDef::CharId_EmptyShape), pemptyShape);
        }
    }
}
}   // namespace f4m_1421f18f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f1db0
// Scaleform::GFx::MovieBindProcess::MovieBindProcess   gfx_moviedef.cpp:1228
namespace f4m_1421f1dc0 {
extern void* DAT_142eca480;

namespace Scaleform {

class MemoryHeap {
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
    virtual void* Alloc(size_t size, void* pinfo = 0);
    virtual void vf58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountVImpl {
public:
    void AddRef();
};

class RefCountNTSImpl {
public:
    virtual void vf00();
    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src) {
        if (src.pObject) {
            src.pObject->AddRef();
        }
        pObject = src.pObject;
    }

    Ptr<C>& operator=(C* psrc) {
        if (pObject) {
            pObject->Release();
        }
        pObject = psrc;
        return *this;
    }

    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];
    };

    union {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    String();
    ~String() {
        DataDesc* pdata = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
        if (_InterlockedDecrement(&pdata->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(pdata);
        }
    }
};

class Log;

namespace GFx {

class LoadStates;
class MovieDefImpl;
class MovieDataDef;
class FrameBindData;
class ImagePacker;
class MovieDefBindStates;
class LogState;
class TempBindData;
class ImageFileHandlerRegistry;
class FileOpenerBase;
class ImageCreator;
class ResourceId {
public:
    uint32_t Id;
    ResourceId(uint32_t id) : Id(id) {}
};

class ImageCreateInfo {
public:
    uint32_t Type;
    uint32_t pad04;
    MemoryHeap* pHeap;
    uint32_t Use;
    uint32_t RUse;
    Log* pLog;
    FileOpenerBase* pFileOpener;
    ImageFileHandlerRegistry* pImageFileHandlerRegistry;
    void* pRenderSync;
    uint64_t unk38;
    uint64_t unk40;
    String ExportName;
    uint64_t unk50;

    ImageCreateInfo(uint32_t type)
        : Type(type), pHeap(0), Use(1), RUse(1), pLog(0),
          pFileOpener(0), pImageFileHandlerRegistry(0), pRenderSync(0) {}

    void SetStates(Log* plog, FileOpenerBase* pfo, ImageFileHandlerRegistry* pifhr) {
        pLog = plog;
        pFileOpener = pfo;
        pImageFileHandlerRegistry = pifhr;
    }
};

class Task {
public:
    enum TaskId {
        Id_MovieBind = 0x20003
    };
};

class LoaderTask {
public:
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    LoaderTask(LoadStates* pls, Task::TaskId id);
};

class LoaderImpl {
public:
    struct LoadStackItem {
        MovieDefImpl* pDefImpl;
        LoadStackItem* pNext;
    };
};

class ImagePacker : public RefCountNTSImpl {
public:
    virtual void SetBindData(void* pbindData);
};

class ImagePackParamsBase {
public:
    virtual void vf00();
    virtual void vf08();
    virtual ImagePacker* Begin(ResourceId* pidGen, ImageCreator* pcreator, ImageCreateInfo* pinfo);
};

class MovieDataDef {
public:
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80();
    virtual uint32_t GetSWFFlags();
};

class MovieDefBindStates {
public:
    uint64_t unk00;
    uint64_t unk08;
    FileOpenerBase* pFileOpener;
    uint64_t unk18;
    ImageCreator* pImageCreator;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ImagePackParamsBase* pImagePackParams;
};

class LogState {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Log* pLog;
};

class LoadStates {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieDefBindStates* pBindStates;
    LogState* pLog;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ImageFileHandlerRegistry* pImageFileHandlerRegistry;

    Log* GetLog() const;
};

class MovieDefImpl {
public:
    class BindTaskData : public RefCountVImpl {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        MovieDataDef* pDataDef;
    };

    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88();
    virtual MemoryHeap* GetHeap();

    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    uint64_t unk28; uint64_t unk30;
    Ptr<BindTaskData> pBindData;
};

class TempBindData {
public:
    uint64_t unk00;
    TempBindData() : unk00(0) {}
    void* operator new(size_t size) {
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
    }
};

class LoaderTaskVtable : public LoaderTask {
public:
    LoaderTaskVtable(LoadStates* pls, Task::TaskId id) : LoaderTask(pls, id) {
        pVtable = &DAT_142eca480;
    }
};

class MovieBindProcess : public LoaderTaskVtable {
public:
    FrameBindData* pFrameBindData;
    ResourceId GlyphTextureIdGen;
    Ptr<ImagePacker> pImagePacker;
    Ptr<MovieDefImpl::BindTaskData> pBindData;
    MovieDataDef* pDataDef;
    bool Stripped;
    LoaderImpl::LoadStackItem* pLoadStack;
    TempBindData* pTempBindData;

    MovieBindProcess(LoadStates* pls, MovieDefImpl* pdefImpl, LoaderImpl::LoadStackItem* ploadStack);
};

}
}

extern Scaleform::Log* Scaleform_Log_GetGlobalLog();

inline Scaleform::Log* Scaleform::GFx::LoadStates::GetLog() const {
    if (pLog) {
        return pLog->pLog ? pLog->pLog : Scaleform_Log_GetGlobalLog();
    }
    return 0;
}

// src: PC_PDB_2019 0x1421f1dc0
Scaleform::GFx::MovieBindProcess::MovieBindProcess(Scaleform::GFx::LoadStates* pls,
                                                   Scaleform::GFx::MovieDefImpl* pdefImpl,
                                                   Scaleform::GFx::LoaderImpl::LoadStackItem* ploadStack)
    : LoaderTaskVtable(pls, Task::Id_MovieBind),
      pFrameBindData(0),
      GlyphTextureIdGen(0x90000),
      pImagePacker(),
      pBindData(pdefImpl->pBindData),
      pLoadStack(ploadStack)
{
    pDataDef = pBindData->pDataDef;
    Stripped = ((pDataDef->GetSWFFlags() >> 4) & 1) != 0;

    ImagePackParamsBase* ppackParams = pls->pBindStates->pImagePackParams;
    if (ppackParams && !Stripped) {
        ImageCreateInfo icreateInfo(2);
        ImageFileHandlerRegistry* pifhr = pls->pImageFileHandlerRegistry;
        FileOpenerBase* pfo = pls->pBindStates->pFileOpener;
        Log* plog = pls->GetLog();
        icreateInfo.SetStates(plog, pfo, pifhr);
        icreateInfo.pHeap = pdefImpl->GetHeap();

        ImageCreator* pcreator = pls->pBindStates->pImageCreator;
        pImagePacker = ppackParams->Begin(&GlyphTextureIdGen, pcreator, &icreateInfo);
        pImagePacker->SetBindData(pBindData);

        pTempBindData = new TempBindData();
    } else {
        pTempBindData = 0;
    }
}
}   // namespace f4m_1421f1dc0

// @f4 0x1421f2170
// Scaleform::GFx::MovieDefImpl::MovieDefImpl   gfx_moviedef.cpp:1178
namespace f4m_1421f2180 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Value (Kernel/SF_Atomic.h:733).
// src: PC_PDB_2019 0x1421f2180
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
public:
    volatile T  Value;
    inline AtomicValueBase()                  { }
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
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
enum HeapId
{
    HeapId_Global      = HeapId_Default,
    HeapId_MovieDef,
    HeapId_MovieView,
    HeapId_MovieData,
    HeapId_Images,
    HeapId_OtherHeaps,
    HeapId_HUDHeaps,
    HeapId_Video,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum HeapFlags
    {
        Heap_ThreadUnsafe       = 0x0001,
        Heap_FastTinyBlocks     = 0x0002,
        Heap_FixedGranularity   = 0x0004,
        Heap_Root               = 0x0008,
        Heap_NoDebugInfo        = 0x0010,
        Heap_UserDebug          = 0x1000
    };
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
        HeapDesc(unsigned  flags = 0,
                 UPInt minAlign = 16,
                 UPInt granularity = 8*1024,
                 UPInt reserve = 8*1024,
                 UPInt threshold=~UPInt(0),
                 UPInt limit = 0,
                 UPInt heapId = 0,
                 UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign),
              Granularity(granularity), Reserve(reserve),
              Threshold(threshold), Limit(limit),
              HeapId(heapId), Arena(arena)
        { }
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    void            ReleaseOnFree(void *ptr);
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void* __stdcall Alloc(UPInt size)                                       { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
public:
     void    AddRef();
     void    Release();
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
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc(sz); return p; } void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }         void operator delete(void *p) ;   void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free(this);
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const char* data1, const char* pdata2, const char* pdata3 = 0);
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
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
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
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
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    Resource()
    {
        RefCount.Value = 1;
        pLib           = 0;
    }
    virtual ~Resource();
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
struct ResourceBindData
{
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
};
}}
namespace Scaleform {
class FileConstants
{
};
const char* __cdecl GetShortFilename(const char* purl);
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
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll             = 0x00000000,
        LoadWaitCompletion  = 0x00000001,
        LoadWaitFrame1      = 0x00000002,
        LoadOrdered         = 0x00000010,
        LoadOnThread        = 0x00000040,
        LoadKeepBindData    = 0x00000080,
        LoadImageFiles      = 0x00010000,
        LoadDisableSWF      = 0x00080000,
        LoadDisableImports  = 0x00100000,
        LoadQuietOpen       = 0x00200000,
        LoadDebugHeap       = 0x10000000
    };
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
struct MovieHeaderData
{
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    Ptr<StateBagImpl> pDelegate;
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
    typedef HashSet<StatePtr, StatePtrHashOp> StateHash;
    StateHash       States;
    mutable Lock   StateLock;
public:
    StateBagImpl(StateBagImpl *pdelegate);
};
class LoaderTask : public Task
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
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
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace Render
{
    class ShapeMeshProvider;
}
namespace GFx {
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*         pHeap;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
    public:
        const char* GetFileURL() const                  { return FileURL.ToCStr(); }
    };
    Ptr<LoadTaskData>  pData;
    const char*         GetFileURL() const          { return pData->GetFileURL(); }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ResourceImports;
        HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider> > BoundShapeMeshProviders;
        unsigned           BindState;
        Ptr<LoadUpdateSync>         pBindUpdate;
        unsigned           BindingFrame;
        UInt32             BytesLoaded;
        bool               BindingCanceled;
    public:
        BindTaskData(MemoryHeap *pheap,
                     MovieDataDef *pdataDef,
                     MovieDefImpl *pdefImpl,
                     unsigned loadFlags, bool fullyLoaded);
    };
    Ptr<BindTaskData>  pBindData;
    MovieDefImpl(MovieDataDef* pdataDef,
                    MovieDefBindStates* pstates,
                    LoaderImpl* ploaderImpl,
                    unsigned loadConstantFlags,
                    StateBagImpl *pdelegateState = 0,
                    MemoryHeap* pargHeap = 0,
                    bool fullyLoaded = 0,
                    UPInt memoryArena = 0);
};
}}
namespace Scaleform { namespace GFx {
MovieDefImpl::MovieDefImpl(MovieDataDef* pdataDef,
                           MovieDefBindStates* pstates,
                           LoaderImpl* ploaderImpl,
                           unsigned loadConstantFlags,
                           StateBagImpl *pdelegateState,
                           MemoryHeap* pargHeap,
                           bool fullyLoaded,
                           UPInt memoryArena)
{
    MemoryHeap*  pheap = pargHeap;
    if (!pheap)
    {
        String heapName("MovieDef  \"", GetShortFilename(pdataDef->GetFileURL()), "\"");
        unsigned    heapFlags = (loadConstantFlags & Loader::LoadDebugHeap) ?
                            MemoryHeap::Heap_UserDebug : 0;
        MemoryHeap::HeapDesc desc(heapFlags, 16, 4*1024, 4*1024);
        desc.HeapId = HeapId_MovieDef;
        desc.Arena  = memoryArena;
        pheap = Memory::GetGlobalHeap()->CreateHeap(heapName.ToCStr(), desc);
    }
    pBindData = *new(pheap) BindTaskData(pheap, pdataDef, this,
                                               loadConstantFlags, fullyLoaded);
    if (!pargHeap)
        pheap->ReleaseOnFree(pBindData.GetPtr());
    pLoaderImpl = ploaderImpl;
    pBindStates  = pstates;
    pStateBag = *new StateBagImpl(pdelegateState);
}
}}
}   // namespace f4m_1421f2180

// @f4 0x1421f36d0
// Scaleform::GFx::MovieDataDef::DefBindingData::~DefBindingData   gfx_moviedef.cpp:156
namespace f4m_1421f36e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::DefBindingData::~DefBindingData
// src: PC_PDB_2019 0x1421f36e0
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733).

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void  Slot10() {}
    virtual void  Slot11() {}
    virtual void  Free(void* p);                    // +0x60
};

template<class T>
class AtomicPtr
{
public:
    T* volatile Value;
    inline AtomicPtr() { Value = 0; }
    inline T* Load_Acquire() const { return Value; }
    inline T* operator -> () const { return this->Load_Acquire(); }
    inline operator T* () const { return this->Load_Acquire(); }
    inline T* operator = (T* val) { Value = val; return val; }
};

class String
{
public:
    struct DataDesc
    {
        UPInt Size;
        long  RefCount;
        char  Data[1];
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)3);
        return u.pData;
    }
    ~String() { GetData()->Release(); }
};

class StringLH : public String {};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();
};

template<class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) pObject->Release(); }
};

struct AllocatorLH_Symbol;

template<class T>
struct ArrayLH
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
    ~ArrayLH()
    {
        DestructArray(Data, Size);
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

namespace GFx {

class Font : public RefCountVImpl {};
struct ResourceId { unsigned Id; };

class ResourceData
{
public:
    class DataInterface
    {
    public:
        virtual ~DataInterface() { }
        virtual void AddRef(void* hdata) { }
        virtual void Release(void* hdata) { }
    };
protected:
    DataInterface* pInterface;
    void*          hData;
public:
    ~ResourceData()
    {
        if (pInterface)
            pInterface->Release(hData);
    }
};

struct FrameBindData;
class ImportData;

class ImportData
{
public:
    struct Symbol
    {
        String   SymbolName;
        int      CharacterId;
        unsigned BindIndex;
    };

    ArrayLH<Symbol> Imports;
    StringLH        SourceUrl;
    unsigned        Frame;
    unsigned        ImportIndex;
    AtomicPtr<ImportData> pNext;
};

struct ResourceDataNode
{
    ResourceData      Data;
    unsigned          BindIndex;
    AtomicPtr<ResourceDataNode> pNext;
};

struct FontDataUseNode
{
    ResourceId      Id;
    Ptr<Font>       pFontData;
    unsigned        BindIndex;
    AtomicPtr<FontDataUseNode> pNext;
};

struct FrameBindData
{
    unsigned            Frame;
    unsigned            BytesLoaded;
    unsigned            FontCount;
    unsigned            ImportCount;
    unsigned            ResourceCount;
    ImportData*         pImportData;
    FontDataUseNode*    pFontData;
    ResourceDataNode*   pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};

class MovieDataDef
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>   pFrameData;
        FrameBindData*             pFrameDataLast;
        AtomicPtr<ImportData>      pImports;
        ImportData*                pImportsLast;
        AtomicPtr<FontDataUseNode> pFonts;
        FontDataUseNode*           pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*          pResourceNodesLast;

        ~DefBindingData();
    };
};

MovieDataDef::DefBindingData::~DefBindingData()
{
    // Destroy bind frames.
    FrameBindData* pframeData = pFrameData;
    pFrameData = 0;
    while (pframeData)
    {
        FrameBindData* pframeNext = pframeData->pNextFrame;
        pframeData = pframeNext;
    }

    // Destroy imports.
    while (pImports)
    {
        ImportData* pimport = pImports;
        pImports = pImports->pNext;
        pimport->~ImportData();
    }

    // Destroy bind data.
    while (pResourceNodes)
    {
        ResourceDataNode* pnode = pResourceNodes;
        pResourceNodes = pResourceNodes->pNext;
        pnode->~ResourceDataNode();
    }

    // Destroy fonts data nodes.
    while (pFonts)
    {
        FontDataUseNode* pnode = pFonts;
        pFonts = pFonts->pNext;
        pnode->~FontDataUseNode();
    }
}

}}
}   // namespace f4m_1421f36e0

// @f4 0x1421f39e0
// Scaleform::GFx::MovieDataDef::LoadTaskData::~LoadTaskData   gfx_moviedef.cpp:333
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421f39f0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::MovieDataDef::LoadTaskData vftable (no symbol-map name)
extern const void* const DAT_142eca290[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void Release();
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
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <int Stat>
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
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

    template <class C>
    class AutoPtr
    {
    public:
        ~AutoPtr()
        {
            if (pObject)
            {
                if (Owner)
                {
                    Owner = false;
                    delete pObject;
                }
                pObject = 0;
            }
            Owner = false;
        }

        C* pObject;
        bool Owner;
    };

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile long RefCount;
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    class Lock
    {
    public:
        ~Lock();
        void DoLock() const { ::EnterCriticalSection(&cs); }
        void Unlock() const { ::LeaveCriticalSection(&cs); }

        mutable CRITICAL_SECTION cs;
    };

    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock, bool doLock)
            {
                pLock = 0;
                if (doLock)
                {
                    pLock = plock;
                    pLock->DoLock();
                }
            }
            ~Locker()
            {
                if (pLock)
                    pLock->Unlock();
            }

            Lock* pLock;
        };
    };
    template <class T>
    struct ConstructorMov
    {
        static void DestructArray(T* prange, UPInt count);
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class T, int SID>
    struct AllocatorLH_Mov
    {
        static void DestructArray(T* prange, UPInt count) { ConstructorMov<T>::DestructArray(prange, count); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ~ArrayLH() { AllocatorLH<T, SID>::Free(Data); }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayLH_Mov : public NewOverrideBase<SID>
    {
    public:
        ~ArrayLH_Mov()
        {
            AllocatorLH_Mov<T, SID>::DestructArray(Data, Size);
            AllocatorLH_Mov<T, SID>::Free(Data);
        }

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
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
        ~HashSetBase();

        void* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };

        class Resource
        {
        public:
            void Release();
        };

        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer,
                RH_Index
            };

            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            HandleType HType;
            union
            {
                Resource* pResource;
                unsigned BindIndex;
            };
        };

        // HashUncachedLH<ResourceId, ResourceHandle, FixedSizeHash<ResourceId> > (inlined clear)
        class ResourceHash
        {
        public:
            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                void Free()
                {
                    Value.~ResourceHandle();
                    NextInChain = -2;
                }

                SPInt NextInChain;
                ResourceId Key;
                ResourceHandle Value;
            };

            struct TableType
            {
                UPInt EntryCount;
                UPInt SizeMask;
            };

            ~ResourceHash() { Clear(); }
            void Clear()
            {
                if (pTable)
                {
                    for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
                    {
                        Entry* e = &E(i);
                        if (!e->IsEmpty())
                            e->Free();
                    }
                    AllocatorLH<ResourceId, 2>::Free(pTable);
                    pTable = 0;
                }
            }
            Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

            TableType* pTable;
        };

        typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NamedFrameNode;
        typedef HashSetBase<NamedFrameNode, NamedFrameNode::NodeHashF, NamedFrameNode::NodeAltHashF, AllocatorLH<unsigned int, 2>,
                            HashsetCachedNodeEntry<NamedFrameNode, NamedFrameNode::NodeHashF> >
            NamedFrameHash;
        typedef StringLH_HashNode<ResourceHandle, String::NoCaseHashFunctor> ExportNode;
        typedef HashSetBase<ExportNode, ExportNode::NodeHashF, ExportNode::NodeAltHashF, AllocatorLH<ResourceHandle, 2>,
                            HashsetCachedNodeEntry<ExportNode, ExportNode::NodeHashF> >
            ExportHash;
        typedef HashNode<ResourceId, StringLH, FixedSizeHash<ResourceId> > InvExportNode;
        typedef HashSetBase<InvExportNode, InvExportNode::NodeHashF, InvExportNode::NodeAltHashF, AllocatorLH<ResourceId, 2>,
                            HashsetCachedNodeEntry<InvExportNode, InvExportNode::NodeHashF> >
            InvExportHash;

        class PathAllocator : public NewOverrideBase<258>
        {
        public:
            ~PathAllocator();

            void* pFirstPage;
            void* pLastPage;
            unsigned short FreeBytes;
            unsigned short DefaultPageSize;
        };

        class DataAllocator
        {
        public:
            ~DataAllocator()
            {
                while (pAllocations)
                {
                    void* pnext = *reinterpret_cast<void**>(pAllocations);
                    Scaleform_Memory_pGlobalHeap->Free(pAllocations);
                    pAllocations = pnext;
                }
            }

            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        class MovieHeaderData
        {
        public:
            struct ExporterInfoImpl
            {
                ~ExporterInfoImpl()
                {
                    if (pCodeOffsets)
                        Scaleform_Memory_pGlobalHeap->Free(pCodeOffsets);
                }

                StringLH Prefix;
                StringLH SWFName;
                unsigned* pCodeOffsets;
                UPInt CodeOffsetsSize;
                UPInt CodeOffsetsCap;
            };

            char Data[0x50];
            ExporterInfoImpl mExporterInfo;
            char Pad[8];
        };

        class MovieDef;
        class LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
        {
        };

        class TimelineDef
        {
        public:
            class Frame
            {
            public:
                void DestroyTags();

                void* pTagPtrList;
                UPInt TagCount;
            };
        };

        class MovieDataDef
        {
        public:
            enum MovieLoadState
            {
                LS_Uninitialized,
                LS_LoadingFrames,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            struct DefBindingData
            {
                ~DefBindingData();

                void* Data[8];
            };

            struct SceneInfo;

            class SF_NOVTABLE LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 2>
            {
            public:
                DataAllocator TagMemAllocator;
                PathAllocator* pPathAllocator;
            };

            class SF_NOVTABLE LoadTaskData : public LoadTaskDataBase
            {
            public:
                class ResourceLocker
                {
                public:
                    ResourceLocker(const LoadTaskData* ptaskData)
                    {
                        pTaskData = 0;
                        if (ptaskData->LoadState < LS_LoadFinished)
                        {
                            pTaskData = ptaskData;
                            pTaskData->ResourceLock.DoLock();
                        }
                    }
                    ~ResourceLocker()
                    {
                        if (pTaskData)
                            pTaskData->ResourceLock.Unlock();
                    }

                    const LoadTaskData* pTaskData;
                };

                ~LoadTaskData();

                MemoryHeap* pHeap;
                Ptr<MemoryHeap> pImageHeap;
                StringLH FileURL;
                MovieHeaderData Header;
                unsigned FileAttributes;
                unsigned char* pMetadata;
                unsigned MetadataSize;
                MovieLoadState LoadState;
                unsigned LoadingFrame;
                volatile bool LoadingCanceled;
                unsigned TagCount;
                Ptr<LoadUpdateSync> pFrameUpdate;
                DefBindingData BindData;
                unsigned ResIndexCounter;
                Lock ResourceLock;
                Ptr<Resource> pExtMovieDef;
                ResourceHash Resources;
                ExportHash Exports;
                InvExportHash InvExports;
                Lock PlaylistLock;
                ArrayLH<TimelineDef::Frame, 2> Playlist;
                ArrayLH<TimelineDef::Frame, 2> InitActionList;
                int InitActionsCnt;
                NamedFrameHash NamedFrames;
                ResourceId GradientIdGenerator;
                unsigned long SwdHandle;
                AutoPtr<ArrayLH_Mov<SceneInfo, 2> > Scenes;
            };
        };

        // src: PC_PDB_2019 0x1421f39f0
        MovieDataDef::LoadTaskData::~LoadTaskData()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142eca290;

            {
                ResourceLocker lock(this);

                for (unsigned i = 0; i < Playlist.Size; i++)
                    Playlist.Data[i].DestroyTags();
                for (unsigned i = 0; i < InitActionList.Size; i++)
                    InitActionList.Data[i].DestroyTags();

                if (pPathAllocator)
                    delete pPathAllocator;
                if (pMetadata)
                {
                    Scaleform_Memory_pGlobalHeap->Free(pMetadata);
                    pMetadata = 0;
                }

            }
        }
    }
}
}   // namespace f4m_1421f39f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421f65a0
// Scaleform::GFx::MovieDataDef::LoadTaskData::AddScene   gfx_moviedef.cpp:966
namespace f4m_1421f65b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::AddScene
// src: PC_PDB_2019 0x1421f65b0

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned int UInt32;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Slot9();
    virtual void* Alloc(UPInt size, void* info);
    virtual void Slot11();
    virtual void Free(void* p);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct StringData { UPInt Size; long RefCount; char Data[1]; };

class String
{
public:
    UPInt HData;
    ~String()
    {
        StringData* d = (StringData*)(HData & ~(UPInt)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }
};

class StringDH : public String
{
    MemoryHeap* pHeap;
public:
    void Scaleform_StringDH_CopyConstructHelper(const String& src, MemoryHeap* heap);
    inline StringDH(MemoryHeap* heap, const String& src) { Scaleform_StringDH_CopyConstructHelper(src, heap); }
    inline StringDH(const StringDH& s) { Scaleform_StringDH_CopyConstructHelper(s, s.pHeap); }
    inline MemoryHeap* GetHeap() const { return pHeap; }
};

namespace GFx {

struct FrameLabelInfo;

struct ArrayDataDH_FLI
{
    FrameLabelInfo* Data;
    UPInt Size;
    UPInt Capacity;
    MemoryHeap* pHeap;
    void Scaleform_ArrayDataDH_Append(const FrameLabelInfo* src, UPInt count);
    void Scaleform_ArrayDataBase_dtor();
};

struct ArrayDH_FLI : ArrayDataDH_FLI
{
    inline ArrayDH_FLI(MemoryHeap* heap) { Data = 0; Size = 0; Capacity = 0; pHeap = heap; }
    inline ArrayDH_FLI(const ArrayDH_FLI& a) { Data = 0; Size = 0; Capacity = 0; pHeap = a.pHeap; Scaleform_ArrayDataDH_Append(a.Data, a.Size); }
    inline ~ArrayDH_FLI() { Scaleform_ArrayDataBase_dtor(); }
};

class MovieDataDef
{
public:
    struct SceneInfo
    {
        StringDH      Name;
        UInt32        Offset;
        UInt32        NumFrames;
        ArrayDH_FLI   Labels;

        SceneInfo(MemoryHeap* heap, const String& n, UInt32 off)
            : Name(heap, n), Offset(off), NumFrames(0), Labels(heap) {}
        SceneInfo(const SceneInfo& s) : Name(s.Name), Offset(s.Offset), NumFrames(s.NumFrames), Labels(s.Labels) {}
    };

    struct SceneArray
    {
        SceneInfo* Data;
        UPInt Size;
        UPInt Capacity;
        SceneArray() : Data(0), Size(0), Capacity(0) {}
        void Scaleform_ArrayDataBase_ResizeNoConstruct(const void* heapAddr, UPInt newSize);
        inline void PushBack(const SceneInfo& val)
        {
            Scaleform_ArrayDataBase_ResizeNoConstruct(this, Size + 1);
            new(&Data[Size - 1]) SceneInfo(val);
        }
    };

    struct SceneArrayPtr
    {
        SceneArray* pObject;
        void Scaleform_AutoPtr_op_assign(SceneArray* p);
        inline void operator=(SceneArray* p) { Scaleform_AutoPtr_op_assign(p); }
    };

    class LoadTaskData
    {
        char pad0[0x38];
    public:
        MemoryHeap* pHeap;
    private:
        char pad1[0x200 - 0x40];
    public:
        SceneArrayPtr Scenes;

        void MovieDataDef_LoadTaskData_AddScene(const String& name, UInt32 off);
    };
};

void MovieDataDef::LoadTaskData::MovieDataDef_LoadTaskData_AddScene(const String& name, UInt32 off)
{
    if (!Scenes.pObject)
    {
        void* mem = pHeap->Alloc(sizeof(SceneArray), 0);
        SceneArray* a = mem ? new(mem) SceneArray() : 0;
        Scenes = a;
    }
    Scenes.pObject->PushBack(SceneInfo(pHeap, name, off));
}

}}
}   // namespace f4m_1421f65b0

// @f4 0x1421f66f0
// Scaleform::GFx::MovieDefImpl::BindTaskData::AddShapeMeshProvider   gfx_moviedef.cpp:2222
namespace f4m_1421f6700 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f6700
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
struct AllocInfo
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
class String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    void Set(void* pmemAddr, const CRef& key);
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
public:
    Container   mHash;
public:
    inline void    Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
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
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
struct ResourceBindData
{
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace Render
{
    class ShapeMeshProvider;
}
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
};
class MovieDefImpl : public MovieDef
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ResourceImports;
        HashLH<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider> > BoundShapeMeshProviders;
    public:
        void                AddShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv,
                                                 Render::ShapeMeshProvider* resolvedMeshProv);
    };
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
};
}}
namespace Scaleform { namespace GFx {
void MovieDefImpl::BindTaskData::AddShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv,
                                                      Render::ShapeMeshProvider* resolvedMeshProv)
{
    Lock::Locker loc(&ImportSourceLock);
    BoundShapeMeshProviders.Set(defMeshProv, resolvedMeshProv);
}
}}
}   // namespace f4m_1421f6700

// @f4 0x1421f6b30
// Scaleform::GFx::MovieBindProcess::BindNextFrame   gfx_moviedef.cpp:1304
namespace f4m_1421f6b40 {
// src: PC_PDB_2019 0x1421f6b40 (function name, local names loadStack, loc, bd, fonts and rbd)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(size_t amount) { return Scaleform_Memory_pGlobalHeap->Alloc(amount); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
};

// src: PDB 1.10.155 (class template, the new and delete operators in the global heap)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class, GetGlobalLog)
class Log
{
public:
    // Log::GetGlobalLog (src: PDB 1.10.155): the shared map has no name at this address.
    static Log* Scaleform_Log_GetGlobalLog();
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the comparison, the assignments, the accessors); the library declares every member forced inline
template <class Elem>
class Ptr
{
protected:
    Elem* pObject;

public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(Elem* target)
    {
        if (target)
            target->AddRef();
        pObject = target;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline bool operator==(const Ptr& peer) const { return pObject == peer.pObject; }
    __forceinline const Ptr<Elem>& operator=(const Ptr<Elem>& from)
    {
        if (from)
            from->AddRef();
        if (pObject)
            pObject->Release();
        pObject = from;
        return *this;
    }
    __forceinline const Ptr<Elem>& operator=(Elem* from)
    {
        if (from)
            from->AddRef();
        if (pObject)
            pObject->Release();
        pObject = from;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }
};

// src: PDB 1.10.155 (struct, member Capacity, the constructor, GetCapacity)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t GetCapacity() const { return Capacity; }

    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator and its Free)
template <int StatTag>
class AllocatorBaseGH
{
public:
    // an empty array has no storage to give back
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the local-heap array allocator)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (class template, the copy into place and the destruction of movable elements, last to first)
template <class Elem>
class ConstructorMov
{
public:
    static void Construct(void* place, const Elem& from)
    {
        ::new (place) Elem(from);
    }
    static void DestructArray(Elem* last, size_t number)
    {
        last += number - 1;
        for (size_t done = 0; done < number; ++done, --last)
            last->~Elem();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH : AllocatorBaseGH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the constructor, the destructor, Reserve, ResizeNoConstruct)
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0) {}
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }

    void Reserve(const void*, unsigned __int64);

    void ResizeNoConstruct(const void* owner, unsigned __int64 wanted)
    {
        unsigned __int64 before = Size;

        if (wanted < before)
        {
            AllocType::DestructArray(Data + wanted, before - wanted);
            if (wanted < (Policy.GetCapacity() >> 1))
            {
                Reserve(owner, wanted);
            }
        }
        else if (wanted > Policy.GetCapacity())
        {
            Reserve(owner, wanted + (wanted >> 2));
        }
        Size = wanted;
    }

    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base, the constructor, PushBack)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
    typedef Elem Item;

    ArrayData() : ArrayDataBase<Elem, AllocType, PolicyType>() {}

    void PushBack(const Elem& item)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        AllocType::Construct(this->Data + this->Size - 1, item);
    }
};

// src: PDB 1.10.155 (class template, member Data, the constructor, GetSize, the element access, PushBack)
template <class DataType>
class ArrayBase
{
public:
    ArrayBase() : Data() {}

    size_t GetSize() const { return Data.Size; }
    const typename DataType::Item& operator[](size_t at) const { return Data.Data[at]; }
    void PushBack(const typename DataType::Item& item) { Data.PushBack(item); }

protected:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class Elem, int StatTag = 2, class Policy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >
{
public:
    Array() : ArrayBase<ArrayData<Elem, AllocatorGH<Elem, StatTag>, Policy> >() {}
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag = 2, class Policy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, bases)
template <class Owner, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word, the releasing store, the acquiring load)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
    static void Store_Release(volatile Elem* target, Elem value) { *target = value; }
    static Elem Load_Acquire(const volatile Elem* source) { return *source; }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor with its size and release; the constructors, Clear, AppendString and CompareNoCase are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
        // the size without the top flag bit
        size_t GetSize() const { return Size & ~(static_cast<size_t>(1) << 63); }
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->GetSize(); }
    void Clear();
    void AppendString(const char*, __int64 = -1);
    void operator+=(const char* text) { AppendString(text); }
    bool operator==(const char* text) const { return strcmp(GetData()->Data, text) == 0; }
    static int CompareNoCase(const char*, const char*);
};

// src: PDB 1.10.155 (class, base)
class StringLH : public String
{
};

// src: PDB 1.10.155 (class template, the atomic value, its acquiring load)
template <class Elem>
class AtomicValueBase
{
public:
    Elem Load_Acquire() const { return AtomicOps<Elem>::Load_Acquire(&Value); }

    volatile Elem Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem>
class AtomicInt : public AtomicValueBase<Elem>
{
};

// src: PDB 1.10.155 (class template, base, the pointer access)
template <class Elem>
class AtomicPtr : public AtomicValueBase<Elem*>
{
public:
    Elem* operator->() const { return this->Load_Acquire(); }
    operator Elem*() const { return this->Load_Acquire(); }
};

class MutexImpl;
class WaitConditionImpl;

// src: PDB 1.10.155 (class, its bases and member pImpl as one gap, DoLock, Unlock, the scoped locker)
class Mutex
{
    unsigned char unknown000[0x28];

public:
    void DoLock();
    void Unlock();

    // src: PDB 1.10.155 (class, member pMutex, the constructor, the destructor)
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* target)
        {
            pMutex = target;
            pMutex->DoLock();
        }
        ~Locker() { pMutex->Unlock(); }
    };
};

// src: PDB 1.10.155 (class, member pImpl, Wait, NotifyAll)
class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    bool Wait(Mutex*, unsigned int = 0xffffffff);
    void NotifyAll();
};

namespace Render
{
template <class Coord>
class Rect;
template <class Coord>
class Point;
class Font;
}

namespace GFx
{
class ImageCreator;
class ImageFileHandlerRegistry;
class ParseControl;
class TaskManager;
class ZlibSupportBase;
class ASSupport;
class ResourceWeakLib;
class FileOpener;
class URLBuilder;
class FontPackParams;
class FontCompactorParams;
class ImagePackParamsBase;
class ResourceKey;
class ResourceLibBase;
class DisplayContext;
class DisplayObjectBase;
class MovieDefImpl;
class LoaderImpl;
class StateBagImpl;
class TempBindData;
class LoadStates;
class MovieBindProcess;

// src: PDB 1.10.155 (class template, the virtual destructor, LogError and LogWarning)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char*, ...) const;
    void LogWarning(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the font library's state type, member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_FontLib = 20
    };

protected:
    StateType SType;
};

class FontLib;

// src: PDB 1.10.155 (class, base, the first virtual slots, GetDefaultFontLibName, GetFontLib)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(State::StateType, State*);
    virtual State* GetStateAddRef(State::StateType) const;

    inline Ptr<FontLib> GetFontLib() const;
    const char* GetDefaultFontLibName() const;
};

// src: PDB 1.10.155 (class, bases, member pLog, GetLog)
class LogState : public State, public LogBase<LogState>
{
    Ptr<Log> pLog;

public:
    Log* GetLog() const { return pLog ? pLog.GetPtr() : Log::Scaleform_Log_GetGlobalLog(); }
};

// src: PDB 1.10.155 (class, base)
class FontLib : public State
{
};

// src: PDB 1.10.155 (StateBag::GetFontLib, defined after the font library's class)
inline Ptr<FontLib> StateBag::GetFontLib() const
{
    return *(FontLib*)GetStateAddRef(State::State_FontLib);
}

class ImportVisitor;

// src: PDB 1.10.155 (class, base, members pFileOpener, pURLBulider, pImageCreator, pImageFileHandlerRegistry, pImportVisitor, pFontPackParams, pFontCompactorParams and pImagePackParams)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    Ptr<URLBuilder> pURLBulider;
    Ptr<ImageCreator> pImageCreator;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ImportVisitor> pImportVisitor;
    Ptr<FontPackParams> pFontPackParams;
    Ptr<FontCompactorParams> pFontCompactorParams;
    Ptr<ImagePackParamsBase> pImagePackParams;
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadWaitCompletion = 1,
        LoadDisableImports = 0x100000
    };
};

// src: PDB 1.10.155 (class, base, the uses of a file, the location of a file)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1
    };

    struct LocationInfo
    {
        FileUse Use;
        String FileName;
        String ParentPath;

        LocationInfo(FileUse kind, const String& name = "", const String& parent = "")
            : Use(kind), FileName(name), ParentPath(parent)
        {
        }
    };
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
private:
    unsigned long Id;
};

class ResourceReport;

// src: PDB 1.10.155 (class, base, its friend ResourceWeakLib, the image type and the bitmap use, members RefCount and pLib, the first virtual slots, AddRef, Release, GetResourceType, GetResourceUse)
class Resource : public NewOverrideBase<2>
{
    friend class ResourceWeakLib;

public:
    enum ResourceType
    {
        RT_Image = 1
    };
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned int GetResourceTypeCode() const;
    virtual ResourceReport* GetResourceReport();

    void AddRef();
    void Release();

    // the type code's second byte
    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xff00) >> 8); }
    // the type code's low byte
    ResourceUse GetResourceUse() const { return (ResourceUse)(GetResourceTypeCode() & 0xff); }

private:
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base)
class ImageResource : public Resource
{
};

// src: PDB 1.10.155 (class, base, ResolveTextureGlyphs)
class FontResource : public Resource
{
public:
    void ResolveTextureGlyphs();
};

// src: PDB 1.10.155 (class, base, the definition type, the identifier, its virtual slots)
class CharacterDef : public Resource
{
    ResourceId Id;

public:
    enum CharacterDefType
    {
        Unknown = 0
    };

    virtual CharacterDefType GetType() const;
    virtual void Display(DisplayContext&, DisplayObjectBase*);
    virtual bool DefPointTestLocal(const Render::Point<float>&, bool, const DisplayObjectBase*) const;
    virtual Render::Rect<float> GetBoundsLocal(float) const;
    virtual Render::Rect<float> GetRectBoundsLocal(float) const;
};

// src: PDB 1.10.155 (class, base, GetVersion and GetFrameCount)
class TimelineDef : public CharacterDef
{
public:
    virtual unsigned int GetVersion() const;
    virtual unsigned int GetFrameCount() const;
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (class, bases, the import visitor interface, the ActionScript 3 attribute, the pure virtual slots up to GetFileAttributes)
class MovieDef : public Resource, public StateBag
{
public:
    // src: PDB 1.10.155 (struct, the virtual destructor and Visit)
    struct ImportVisitor
    {
        virtual ~ImportVisitor() {}
        virtual void Visit(MovieDef*, MovieDef*, const char*) = 0;
    };

    enum FileAttrFlags
    {
        FileAttr_UseActionScript3 = 0x8
    };

    virtual unsigned int GetVersion() const = 0;
    virtual unsigned int GetLoadingFrame() const = 0;
    virtual float GetWidth() const = 0;
    virtual float GetHeight() const = 0;
    virtual unsigned int GetFrameCount() const = 0;
    virtual float GetFrameRate() const = 0;
    virtual Render::Rect<float> GetFrameRect() const = 0;
    virtual unsigned int GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void WaitForLoadFinish(bool) const = 0;
    virtual void WaitForFrame(unsigned int) const = 0;
    virtual unsigned int GetFileAttributesA() const = 0;
};

// src: PDB 1.10.155 (class, bases, Visit)
class ImportVisitor : public State, public MovieDef::ImportVisitor, public FileTypeConstants
{
public:
    virtual void Visit(MovieDef*, MovieDef*, const char*) = 0;
};

// src: PDB 1.10.155 (class, base, the progress information, ProgressUpdate)
class ProgressHandler : public State
{
public:
    // src: PDB 1.10.155 (struct, members FileUrl, BytesLoaded, TotalBytes, FrameLoading and TotalFrames, the constructor)
    struct Info
    {
        String FileUrl;
        unsigned int BytesLoaded;
        unsigned int TotalBytes;
        unsigned int FrameLoading;
        unsigned int TotalFrames;

        Info(const String& url, unsigned int loaded, unsigned int total, unsigned int loading, unsigned int frames)
            : FileUrl(url), BytesLoaded(loaded), TotalBytes(total), FrameLoading(loading), TotalFrames(frames)
        {
        }
    };

    virtual void ProgressUpdate(const Info&) = 0;
};

class ResourceBinding;

// src: PDB 1.10.155 (struct, members pResource and pBinding, the constructor, the assignment)
struct ResourceBindData
{
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;

    ResourceBindData()
    {
        pBinding = 0;
    }
    ResourceBindData& operator=(const ResourceBindData& from)
    {
        pResource = from.pResource;
        pBinding = from.pBinding;
        return *this;
    }
};

// src: PDB 1.10.155 (class, members pHeap, ResourceCount, pResources and Frozen with the lock as a gap, its friend MovieDefImpl, SetBindData, GetResourceData_Locked, GetResourceData)
class ResourceBinding
{
    friend class MovieDefImpl;

private:
    MemoryHeap* pHeap;
    volatile unsigned int ResourceCount;
    ResourceBindData* volatile pResources;
    unsigned char unknown018[0x28];
    volatile bool Frozen;
    unsigned char unknown048[0x8];

public:
    void SetBindData(unsigned int, const ResourceBindData&);
    void GetResourceData_Locked(ResourceBindData*, unsigned int) const;
    inline void GetResourceData(ResourceBindData* into, unsigned int slot) const
    {
        if (Frozen && (slot < ResourceCount))
            *into = pResources[slot];
        else
            GetResourceData_Locked(into, slot);
    }
};

// src: PDB 1.10.155 (class, the data interface with its slots up to CreateResource, members pInterface and hData, IsValid, CreateResource)
class ResourceData
{
public:
    class DataInterface
    {
    public:
        virtual ~DataInterface() {}
        virtual void AddRef(void*);
        virtual void Release(void*);
        virtual bool CreateResource(void*, ResourceBindData*, LoadStates*, MemoryHeap*) const = 0;
    };

protected:
    DataInterface* pInterface;
    void* hData;

public:
    bool IsValid() const { return pInterface != 0; }
    bool CreateResource(ResourceBindData* into, LoadStates* states, MemoryHeap* heap) const
    {
        return pInterface ? pInterface->CreateResource(hData, into, states, heap) : 0;
    }
};

// src: PDB 1.10.155 (class, the imported symbol, members Imports, SourceUrl, Frame, ImportIndex and pNext)
class ImportData
{
public:
    struct Symbol
    {
        String SymbolName;
        int CharacterId;
        unsigned int BindIndex;
    };

    ArrayLH<Symbol> Imports;
    StringLH SourceUrl;
    unsigned int Frame;
    unsigned int ImportIndex;
    AtomicPtr<ImportData> pNext;
};

// src: PDB 1.10.155 (struct, members Data, BindIndex and pNext)
struct ResourceDataNode
{
    ResourceData Data;
    unsigned int BindIndex;
    AtomicPtr<ResourceDataNode> pNext;
};

// src: PDB 1.10.155 (struct, members Id, pFontData, BindIndex and pNext)
struct FontDataUseNode
{
    ResourceId Id;
    Ptr<Render::Font> pFontData;
    unsigned int BindIndex;
    AtomicPtr<FontDataUseNode> pNext;
};

// src: PDB 1.10.155 (struct, members Frame, BytesLoaded, FontCount, ImportCount, ResourceCount, pImportData, pFontData, pResourceData and pNextFrame)
struct FrameBindData
{
    unsigned int Frame;
    unsigned int BytesLoaded;
    unsigned int FontCount;
    unsigned int ImportCount;
    unsigned int ResourceCount;
    ImportData* pImportData;
    FontDataUseNode* pFontData;
    ResourceDataNode* pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};

// src: PDB 1.10.155 (class, base, members mMutex, WC and LoadFinished, GetMutex, UpdateNotify, WaitForNotify, NotifyLoadFinished)
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, 264>
{
    Mutex mMutex;
    WaitCondition WC;
    bool LoadFinished;

public:
    Mutex& GetMutex() { return mMutex; }
    void UpdateNotify() { WC.NotifyAll(); }
    void WaitForNotify() { WC.Wait(&mMutex); }
    void NotifyLoadFinished()
    {
        Mutex::Locker guard(&mMutex);
        LoadFinished = true;
        WC.NotifyAll();
    }
};

// src: PDB 1.10.155 (struct, the file length; the rest of the header as one gap)
struct MovieHeaderData
{
    unsigned long FileLength;
    unsigned char unknown004[0x7c];
};

// src: PDB 1.10.155 (class, bases, the load states, the binding data, member pData, its load data, GetFileBytes, GetFileAttributes)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized = 0,
        LS_LoadingFrames = 1,
        LS_LoadFinished = 2,
        LS_LoadCanceled = 3
    };

    // src: PDB 1.10.155 (struct, members pFrameData, pFrameDataLast, pImports, pImportsLast, pFonts, pFontsLast, pResourceNodes and pResourceNodesLast)
    struct DefBindingData
    {
        AtomicPtr<FrameBindData> pFrameData;
        FrameBindData* pFrameDataLast;
        AtomicPtr<ImportData> pImports;
        ImportData* pImportsLast;
        AtomicPtr<FontDataUseNode> pFonts;
        FontDataUseNode* pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode* pResourceNodesLast;
    };

    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    protected:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, members FileURL, Header, FileAttributes, LoadState, pFrameUpdate and BindData with gaps, its friends, the public GetFirstFrameBindData)
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;
        friend class LoadProcess;
        friend class MovieDefImpl;
        friend class MovieBindProcess;

        unsigned char unknown038[0x10];
        StringLH FileURL;
        MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char unknown0d4[0x10];
        MovieLoadState LoadState;
        unsigned char unknown0e8[0x10];
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData BindData;
        unsigned char unknown140[0xd0];

    public:
        FrameBindData* GetFirstFrameBindData() const { return BindData.pFrameData; }
    };

    unsigned long GetFileBytes() const { return pData->Header.FileLength; }
    unsigned int GetFileAttributesA() const { return pData->FileAttributes; }

    unsigned char unknown028[0x18];
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, base, the bind states, members pStateBag, pLoaderImpl, pBindStates and pBindData, the binding data)
class MovieDefImpl : public MovieDef
{
public:
    enum BindStateType
    {
        BS_NotStarted = 0,
        BS_InProgress = 1,
        BS_Finished = 2,
        BS_Canceled = 3,
        BS_Error = 4,
        BS_StateMask = 0xf,
        BSF_Frame1Loaded = 0x100,
        BSF_LastFrameLoaded = 0x200
    };

    // src: PDB 1.10.155 (class, base, its friends, members pHeap, pDataDef, pDefImpl_Unsafe, LoadFlags, ResourceBinding, BindState, pBindUpdate, BindingFrame, BytesLoaded and BindingCanceled with the import tables as one gap, the accessors, GetMovieDefImplAddRef, SetBindState, ResolveImport, ResolveImportThroughFontLib)
    class BindTaskData : public RefCountBase<BindTaskData, 2>
    {
        friend class MovieDefImpl;
        friend class MovieBindProcess;

        MemoryHeap* pHeap;
        Ptr<MovieDataDef> pDataDef;
        MovieDefImpl* pDefImpl_Unsafe;
        unsigned int LoadFlags;
        GFx::ResourceBinding ResourceBinding;
        unsigned char unknown080[0x60];
        volatile unsigned int BindState;
        Ptr<LoadUpdateSync> pBindUpdate;
        volatile unsigned int BindingFrame;
        volatile unsigned long BytesLoaded;
        volatile bool BindingCanceled;

    public:
        MemoryHeap* GetBindDataHeap() const { return pHeap; }
        MovieDataDef* GetDataDef() const { return pDataDef; }
        MovieDefImpl* GetMovieDefImplAddRef();
        void SetBindState(unsigned int);
        unsigned int GetBindState() const { return BindState; }
        BindStateType GetBindStateType() const { return (BindStateType)(BindState & BS_StateMask); }
        unsigned int GetBindStateFlags() const { return BindState & ~BS_StateMask; }
        LoadUpdateSync* GetBindUpdateSync() const { return pBindUpdate; }
        void ResolveImport(ImportData*, MovieDefImpl*, LoadStates*, bool);
        bool ResolveImportThroughFontLib(ImportData*);
    };

    Ptr<StateBagImpl> pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<BindTaskData> pBindData;
};

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pProgressHandler, pTaskManager, RelativePath and ThreadedLoading with gaps, CloneForImport and the accessors)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    Ptr<ProgressHandler> pProgressHandler;
    Ptr<TaskManager> pTaskManager;
    unsigned char unknown038[0x30];
    String RelativePath;
    bool ThreadedLoading;
    unsigned char unknown078[0x18];

    LoadStates* CloneForImport() const;

    MovieDefBindStates* GetBindStates() const { return pBindStates.GetPtr(); }
    LogState* GetLogState() const { return pLog; }
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
    ProgressHandler* GetProgressHandler() const { return pProgressHandler; }
    FontPackParams* GetFontPackParams() const { return pBindStates->pFontPackParams; }
    const String& GetRelativePath() const { return RelativePath; }
    bool IsThreadedLoading() const { return ThreadedLoading || pTaskManager; }
};

// src: PDB 1.10.155 (class, bases, the load stack item, CreateMovie_LoadState)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    // src: PDB 1.10.155 (struct, members pDefImpl and pNext, the constructor)
    struct LoadStackItem
    {
        LoadStackItem(MovieDefImpl* owner) : pDefImpl(owner), pNext(NULL) {}
        MovieDefImpl* pDefImpl;
        LoadStackItem* pNext;
    };

    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned int, LoadStackItem* = 0,
                                               size_t = 0);
};

// src: PDB 1.10.155 (class, base, the virtual destructor and Execute; the task id and state as one gap)
class Task : public RefCountBase<Task, 2>
{
public:
    virtual ~Task();
    virtual void Execute() = 0;

protected:
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (class, base, member pLoadStates)
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates> pLoadStates;
};

// src: PDB 1.10.155 (class, its virtual slots up to AddResource; its reference-count base is not written, the function never counts it)
class ImagePacker
{
public:
    virtual ~ImagePacker();
    virtual void SetBindData(MovieDefImpl::BindTaskData*) = 0;
    virtual void AddImageFromResource(ImageResource*, const char*) = 0;
    virtual void AddResource(ResourceDataNode*, ImageResource*) = 0;
};

// src: PDB 1.10.155 (class, base, members pFrameBindData, GlyphTextureIdGen, pImagePacker, pBindData, pDataDef, Stripped, pLoadStack and pTempBindData, BindNextFrame, the bind state accessors, GetNextFrameBindData, FinishBinding)
class MovieBindProcess : public LoaderTask
{
    FrameBindData* pFrameBindData;
    ResourceId GlyphTextureIdGen;
    Ptr<ImagePacker> pImagePacker;
    Ptr<MovieDefImpl::BindTaskData> pBindData;
    MovieDataDef* pDataDef;
    bool Stripped;
    LoaderImpl::LoadStackItem* pLoadStack;
    TempBindData* pTempBindData;

public:
    MovieDefImpl::BindStateType BindNextFrame();

    void SetBindState(unsigned int state)
    {
        if (pBindData)
            pBindData->SetBindState(state);
    }
    unsigned int GetBindState() const { return pBindData->GetBindState(); }
    MovieDefImpl::BindStateType GetBindStateType() const { return pBindData->GetBindStateType(); }
    unsigned int GetBindStateFlags() const { return pBindData->GetBindStateFlags(); }

    FrameBindData* GetNextFrameBindData()
    {
        if (pFrameBindData)
            return pFrameBindData->pNextFrame;
        return pDataDef->pData->GetFirstFrameBindData();
    }

    void FinishBinding();
};

void GFx_GenerateFontBitmaps(FontPackParams*, const Array<FontResource*, 2, ArrayDefaultPolicy>&, ImageCreator*, Log*, ResourceId*,
                             MemoryHeap*, bool);

// MatchFileNames (src: PDB 1.10.155): the shared map's only name at this address is a placeholder-kind name, not the
// function's own.
bool Scaleform_GFx_MatchFileNames(const String&, const String&);

// src: PC_PDB_2019 0x1421f6b40
MovieDefImpl::BindStateType MovieBindProcess::BindNextFrame()
{
    // after a cancel the bind data may already be gone
    if (!pBindData)
        return MovieDefImpl::BS_Canceled;

    MovieDefImpl::BindStateType first = GetBindStateType();

    if (first != MovieDefImpl::BS_InProgress)
    {
        if (first == MovieDefImpl::BS_NotStarted)
        {
            SetBindState(MovieDefImpl::BS_InProgress | GetBindStateFlags());
        }
        else
        {
            return first;
        }
    }

    // the next frame's data, waiting for the loader when it is not there yet
    FrameBindData* frame = GetNextFrameBindData();

    if (!frame)
    {
        MovieDataDef::LoadTaskData* loading = pDataDef->pData;

        Mutex::Locker guard(&loading->pFrameUpdate->GetMutex());
        frame = GetNextFrameBindData();
        while ((frame == 0) &&
               (loading->LoadState == MovieDataDef::LS_LoadingFrames) &&
               !pBindData->BindingCanceled)
        {
            loading->pFrameUpdate->WaitForNotify();
            frame = GetNextFrameBindData();
        }
        if (loading->LoadState == MovieDataDef::LS_LoadCanceled)
            pBindData->BindingCanceled = true;
    }

    if (!frame || pBindData->BindingCanceled)
    {
        // a failed load ends the binding too
        FinishBinding();
        MovieDefImpl::BindStateType ending = pBindData->BindingCanceled ?
                        MovieDefImpl::BS_Canceled : MovieDefImpl::BS_Error;
        SetBindState(ending | GetBindStateFlags());
        Ptr<LoadUpdateSync> sync = pBindData->GetBindUpdateSync();
        pBindData = 0;
        sync->NotifyLoadFinished();
        return ending;
    }

    pFrameBindData = frame;

    LoadStates* states = pLoadStates;
    unsigned int flags = pBindData->LoadFlags;

    // the frame's imports
    if (!(flags & Loader::LoadDisableImports))
    {
        unsigned int index;
        ImportData* import = frame->pImportData;

        Ptr<FontLib> fontLib;
        Ptr<MovieDefImpl> self = *pBindData->GetMovieDefImplAddRef();
        if (self)
        {
            fontLib = self->GetFontLib();
        }

        for (index = 0; index < frame->ImportCount;
                        index++, import = import->pNext)
        {
            const String& url = import->SourceUrl;

            // the IME candidate list font, or a font library file, is taken from the font library
            if ((import->Imports.GetSize() > 0 && import->Imports[0].SymbolName == "$IMECandidateListFont") ||
                (fontLib && ((self && Scaleform_GFx_MatchFileNames(url, self->GetDefaultFontLibName())) ||
                             Scaleform_GFx_MatchFileNames(url, String("gfxfontlib.swf")))))
            {
                pBindData->ResolveImportThroughFontLib(import);
                continue;
            }

            MovieDefImpl* imported = 0;

            Ptr<LoadStates> importStates = *states->CloneForImport();
            unsigned int importFlags = flags | Loader::LoadWaitCompletion;

            // this file joins the load stack while its import loads
            LoaderImpl::LoadStackItem loadStack(pBindData->pDefImpl_Unsafe);
            if (!pLoadStack)
                pLoadStack = &loadStack;
            else
            {
                LoaderImpl::LoadStackItem* last = pLoadStack;
                while (last->pNext)
                    last = last->pNext;
                last->pNext = &loadStack;
            }

            // a stripped file tries the import's .gfx file first
            if (Stripped && (url.GetSize() > 4) &&
                    (String::CompareNoCase(url.ToCStr() +
                    (url.GetSize() - 4), ".swf") == 0))
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Import,
                                             url, states->GetRelativePath());
                loc.FileName.Clear();
                loc.FileName.AppendString(url.ToCStr(), url.GetSize() - 4);
                loc.FileName += ".gfx";

                imported = LoaderImpl::CreateMovie_LoadState(importStates,
                                                             loc, importFlags, pLoadStack);
            }

            if (!imported)
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Import,
                                             url, states->GetRelativePath());
                imported = LoaderImpl::CreateMovie_LoadState(importStates,
                                                             loc, importFlags, pLoadStack);
            }

            // and leaves it again
            if (pLoadStack == &loadStack)
                pLoadStack = NULL;
            else
            {
                LoaderImpl::LoadStackItem* last = pLoadStack;
                while (last->pNext)
                {
                    if (last->pNext == &loadStack)
                    {
                        last->pNext = last->pNext->pNext;
                        break;
                    }
                    last = last->pNext;
                }
            }

            // an import must use the same ActionScript version as this file
            if (imported &&
                ((imported->GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3) !=
                 (pDataDef->GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3)))
            {
                imported->Release();
                imported = NULL;
                if (states->GetLogState())
                    states->GetLogState()->LogError("ActionScript version mismatched between main and import '%s' files",
                        url.ToCStr());
            }

            if (!imported)
            {
                FinishBinding();
                SetBindState(MovieDefImpl::BS_Error | GetBindStateFlags());
                return MovieDefImpl::BS_Error;
            }
            else
            {
                bool itself = (imported->pBindData == pBindData);
                if (itself && states->GetLogState())
                    states->GetLogState()->LogWarning("Self recursive import detected in '%s'",
                                                      url.ToCStr());

                pBindData->ResolveImport(import, imported, states, itself);

                // the import visitor hears of each resolved import
                ImportVisitor* visitor = states->GetBindStates()->pImportVisitor;
                if (visitor)
                {
                    Ptr<MovieDefImpl> owner = *pBindData->GetMovieDefImplAddRef();
                    if (owner)
                        visitor->Visit(owner, imported, url.ToCStr());
                }

                imported->Release();
            }
        }
    }

    // the frame's resources
    ResourceDataNode* node = frame->pResourceData;
    unsigned int made;
    ResourceBinding& binding = pBindData->ResourceBinding;
    MemoryHeap* heap = pBindData->GetBindDataHeap();

    for (made = 0; made < frame->ResourceCount; made++, node = node->pNext)
    {
        // a node without data keeps its slot empty
        if (node->Data.IsValid())
        {
            ResourceBindData bd;
            bd.pBinding = &binding;
            bd.pResource = 0;

            if (!pBindData->BindingCanceled && node->Data.CreateResource(&bd, states, heap))
            {
                if (pImagePacker && bd.pResource->GetResourceType() == Resource::RT_Image)
                {
                    if (bd.pResource->GetResourceUse() == Resource::Use_Bitmap)
                    {
                        ImageResource* image = (ImageResource*)(Resource*)bd.pResource;
                        pImagePacker->AddResource(node, image);
                    }
                }

                binding.SetBindData(node->BindIndex, bd);
            }
            else
            {
                if (pBindData->BindingCanceled)
                {
                    FinishBinding();
                    SetBindState(MovieDefImpl::BS_Canceled | GetBindStateFlags());
                    Ptr<LoadUpdateSync> sync = pBindData->GetBindUpdateSync();
                    pBindData = 0;
                    sync->NotifyLoadFinished();
                    return MovieDefImpl::BS_Canceled;
                }

                binding.SetBindData(node->BindIndex, bd);
            }
        }
    }

    // the fonts of this frame
    if (frame->FontCount)
    {
        Array<FontResource*> fonts;

        FontDataUseNode* use = frame->pFontData;
        unsigned int seen;

        for (seen = 0; seen < frame->FontCount;
                       seen++, use = use->pNext)
        {
            ResourceBindData rbd;
            binding.GetResourceData(&rbd, use->BindIndex);

            if (rbd.pResource)
            {
                FontResource* font = (FontResource*)rbd.pResource.GetPtr();
                font->ResolveTextureGlyphs();
                fonts.PushBack(font);
            }
        }

        if (fonts.GetSize())
        {
            if (states->GetFontPackParams() != 0)
            {
                GFx_GenerateFontBitmaps(states->GetFontPackParams(), fonts,
                    states->GetBindStates()->pImageCreator,
                    states->GetLog(),
                    &GlyphTextureIdGen,
                    heap,
                    states->IsThreadedLoading());
            }
        }
    }

    // the frame is bound: advance
    pBindData->BytesLoaded = frame->BytesLoaded;

    AtomicOps<unsigned int>::Store_Release(&pBindData->BindingFrame, pBindData->BindingFrame + 1);

    if (pBindData->BindingFrame == 1)
    {
        SetBindState(GetBindState() | MovieDefImpl::BSF_Frame1Loaded);
    }

    if (pBindData->BindingFrame == pDataDef->GetFrameCount())
    {
        // the last frame counts the whole file
        pBindData->BytesLoaded = pDataDef->GetFileBytes();

        FinishBinding();
        SetBindState(MovieDefImpl::BS_Finished |
                     GetBindStateFlags() | MovieDefImpl::BSF_LastFrameLoaded);
    }

    ProgressHandler* progress = states->GetProgressHandler();
    if (progress)
    {
        progress->ProgressUpdate(ProgressHandler::Info(pBindData->GetDataDef()->pData->FileURL,
            pBindData->BytesLoaded, pBindData->GetDataDef()->GetFileBytes(),
            pBindData->BindingFrame, pBindData->GetDataDef()->GetFrameCount()));
    }

    return GetBindStateType();
}

// @f4-second-body 0x1421fddf0
// src: PC_PDB_2019 0x1421fddf0
void MovieDefImpl::BindTaskData::SetBindState(unsigned int state)
{
    if (pBindUpdate)
    {
        Mutex::Locker guard(&pBindUpdate->GetMutex());
        BindState = state;
        pBindUpdate->UpdateNotify();
    }
    else
        BindState = state;
}
}
}
}   // namespace f4m_1421f6b40

// @f4 0x1421f7ce0
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:236
namespace f4m_1421f7cf0 {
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

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
public:
    ~StringLH()
    {
        DataDesc* data = const_cast<DataDesc*>(GetData());
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

namespace GFx
{
class Resource
{
public:
    void Release();
};

class ResourceHandle
{
public:
    ~ResourceHandle()
    {
        if (Flags == 0 && pResource)
            pResource->Release();
    }

    unsigned int Flags;
    Resource* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class V, class Hash>
struct StringLH_HashNode
{
    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    StringLH First;
    V Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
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

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;
typedef HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;

// src: PC_PDB_2019 0x1421f7cf0
template <>
void HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                 AllocatorLH<GFx::ResourceHandle, 2>, ResourceEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<GFx::ResourceHandle, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1421f7cf0

// @f4 0x1421f8180
// Scaleform::GFx::MovieDefImpl::CreateInstance   gfx_moviedef.cpp:1779
namespace f4m_1421f8190 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f8190
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Scaleform_RefCountImpl_Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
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
public:
     void    Scaleform_RefCountImpl_Release();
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    Scaleform_RefCountImpl_Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const char* data1, const char* pdata2, const char* pdata3 = 0);
    ~String()
    {
        GetData()->Scaleform_RefCountImpl_Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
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
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceReport;
class FileTypeConstants
{
};
class ResourceKey
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    ResourceLibBase* pLib;
public:
    virtual ~Resource();
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    virtual ResourceReport* GetResourceReport()          ;
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform {
const char* __cdecl GetShortFilename(const char* purl);
}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  MemoryParams;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ActionControl : public State
{
};
class UserEventHandler : public State
{
public:
    virtual void HandleEvent(class Movie* pmovie, const class Event& event) = 0;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
};
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll             = 0x00000000,
        LoadWaitCompletion  = 0x00000001,
        LoadWaitFrame1      = 0x00000002,
        LoadOrdered         = 0x00000010,
        LoadOnThread        = 0x00000040,
        LoadKeepBindData    = 0x00000080,
        LoadImageFiles      = 0x00010000,
        LoadDisableSWF      = 0x00080000,
        LoadDisableImports  = 0x00100000,
        LoadQuietOpen       = 0x00200000,
        LoadDebugHeap       = 0x10000000
    };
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderTask : public Task
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem>
{
};
class MovieDef : public Resource, public StateBag
{
public:
    virtual unsigned    GetVersion() const = 0;
    virtual unsigned    GetLoadingFrame() const = 0;
    virtual float       GetWidth() const = 0;
    virtual float       GetHeight() const = 0;
    virtual unsigned    GetFrameCount() const = 0;
    virtual float       GetFrameRate() const = 0;
    virtual RectF       GetFrameRect() const = 0;
    virtual unsigned    GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void        WaitForLoadFinish(bool cancel = false) const = 0;
    virtual void        WaitForFrame(unsigned frame) const = 0;
    virtual unsigned    GetFileAttributesA() const = 0;
    virtual unsigned    GetMetadata(char *pbuff, unsigned buffSize) const = 0;
    virtual MemoryHeap* GetLoadDataHeap() const = 0;
    virtual MemoryHeap* GetBindDataHeap() const = 0;
    virtual MemoryHeap* GetImageHeap() const = 0;
    virtual Resource* GetMovieDataResource() const = 0;
    virtual const ExporterInfo*  GetExporterInfo() const  = 0;
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
    virtual Movie*   CreateInstance(const MemoryParams& memParams, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0)  = 0;
    virtual Movie*   CreateInstance(MemoryContext* memContext, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0) = 0;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
    };
    Ptr<BindTaskData>  pBindData;
    Movie*          CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* renderQueue);
    Movie*          CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* renderQueue);
    inline unsigned     GetLoadFlags() const        { return pBindData->LoadFlags; }
};
}}
namespace Scaleform { namespace GFx {
Movie* MovieDefImpl::CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue)
{
    String heapName("MovieView \"", GetShortFilename(GetFileURL()), "\"");
    MemoryContext* memContext = CreateMemoryContext(heapName.ToCStr(), memParams,
                                                (GetLoadFlags() & Loader::LoadDebugHeap) != 0);
    if (memContext)
    {
        Movie* movieView = CreateInstance(memContext, initFirstFrame, actionControl, queue);
        memContext->Scaleform_RefCountImpl_Release();
        return movieView;
    }
    return 0;
}
}}
}   // namespace f4m_1421f8190

// @f4 0x1421f8260
// Scaleform::GFx::MovieDefImpl::CreateInstance   gfx_moviedef.cpp:1796
namespace f4m_1421f8270 {
// src: PC_PDB_2019 0x1421f8270 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
    class MemoryHeap;
    class AmpMovieObjectDesc;

    // src: PDB 1.10.155 (class, the count of the shared objects with the virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(Obj& robj) : pObject(&robj) {}
        Ptr(Obj* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr<Obj>& source)
        {
            if (source.pObject)
                source.pObject->AddRef();
            pObject = source.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }

    protected:
        Obj* pObject;
    };

    namespace Render
    {
        class ThreadCommandQueue;
    }

    namespace GFx
    {
        class MovieDef;
    }

    // src: PDB 1.10.155 (class, base, the slots up to SetMovieDef; the earlier ones are named by offset)
    class AmpStats : public RefCountBase<AmpStats, 2>
    {
    public:
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void SetMovieDef(GFx::MovieDef* pmovieDef) = 0;
    };

    namespace GFx
    {
        class MemoryContext;
        class MemoryParams;
        class ExporterInfo;
        class ResourceReport;
        class StateBagImpl;
        class LoaderImpl;
        class MovieDefBindStates;
        class ResourceBinding;
        class MovieDefImpl;
        class MovieImpl;

        // src: PDB 1.10.155 (class, base, the state type and the state kinds the text names)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ActionControl = 3,
                State_AS2Support = 0x26,
                State_AS3Support = 0x27
            };

            virtual ~State();

        protected:
            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, the action flags)
        class ActionControl : public State
        {
        public:
            unsigned int ActionFlags;
        };

        // src: PDB 1.10.155 (class, base, the movie creation slot)
        class ASSupport : public State
        {
        public:
            virtual MovieImpl* CreateMovie(MemoryContext* memContext) = 0;
        };

        // src: PDB 1.10.155 (class, empty base)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, base, the first four slots, the state accessors the text uses)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            inline void SetActionControl(ActionControl* pac) { SetState(State::State_ActionControl, pac); }
            inline Ptr<ASSupport> GetAS2Support() const { return *static_cast<ASSupport*>(GetStateAddRef(State::State_AS2Support)); }
            inline Ptr<ASSupport> GetAS3Support() const { return *static_cast<ASSupport*>(GetStateAddRef(State::State_AS3Support)); }
        };

        // src: PDB 1.10.155 (class, the base of the interface to the movie definition)
        class MovieDef;
        class Movie;

        // src: PDB 1.10.155 (class, base, the root of the script side; the slots before Init are named by offset)
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();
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
            virtual void unknown060() = 0;
            virtual void unknown068() = 0;
            virtual void unknown070() = 0;
            virtual void unknown078() = 0;
            virtual void unknown080() = 0;
            virtual bool Init(MovieDefImpl* pmovieDef) = 0;

            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
            unsigned char AVMVersion;
        };

        // src: PDB 1.10.155 (class, bases, members; the slots before Advance are named by offset)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            virtual ~Movie();
            virtual MovieDef* GetMovieDef() const = 0;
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
            virtual void unknown060() = 0;
            virtual void unknown068() = 0;
            virtual void unknown070() = 0;
            virtual void unknown078() = 0;
            virtual void unknown080() = 0;
            virtual void unknown088() = 0;
            virtual void unknown090() = 0;
            virtual void unknown098() = 0;
            virtual void unknown0a0() = 0;
            virtual void unknown0a8() = 0;
            virtual void unknown0b0() = 0;
            virtual void unknown0b8() = 0;
            virtual float Advance(float deltaT, unsigned int frameCatchUpCount, bool capture) = 0;

            void Release();

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, base, members AdvanceStats and pRTCommandQueue, Init, SetThreadCommandQueue); the rest are gaps
        class MovieImpl : public Movie
        {
        public:
            bool Init(MovieDefImpl* pmovieDef)
            {
                return pASMovieRoot->Init(pmovieDef);
            }

            void SetThreadCommandQueue(Render::ThreadCommandQueue* p) { pRTCommandQueue = p; }

            unsigned char unknown020[0x10];
            Ptr<AmpStats> AdvanceStats;
            unsigned char unknown038[0x30c8];
            Render::ThreadCommandQueue* pRTCommandQueue;
            unsigned char unknown3108[0x38];
        };

        // src: PDB 1.10.155 (struct ResourceKey)
        struct ResourceKey
        {
            struct KeyInterface;

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (class Resource: the first slots and the count)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;
            virtual ResourceReport* GetResourceReport();

            unsigned char unknown008[0x8];
            void* pLib;
        };

        // src: PDB 1.10.155 (class MovieDataDef: the data pointer; its nested LoadTaskData holds the header and the file attributes)
        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
                friend class MovieDataDef;

            public:
                enum FileAttrType
                {
                    FileAttr_UseActionScript3 = 8
                };

            private:
                unsigned char unknown000[0xd0];
                unsigned int FileAttributes;
                unsigned char unknown0d4[0x13c];
            };

            int GetASVersion() const { return (pData->FileAttributes & LoadTaskData::FileAttr_UseActionScript3) ? 3 : 2; }

            unsigned char unknown000[0x38];
            int MovieType;
            unsigned char unknown03c[0x4];
            Ptr<LoadTaskData> pData;
        };

        // src: PDB 1.10.155 (class MovieDef: the pure virtual slots 4 to 27, declared where the PDB declares them)
        class MovieDef : public Resource, public StateBag
        {
        public:
            class ImportVisitor;
            class ResourceVisitor;

            virtual unsigned int GetVersion() const = 0;
            virtual unsigned int GetLoadingFrame() const = 0;
            virtual float GetWidth() const = 0;
            virtual float GetHeight() const = 0;
            virtual unsigned int GetFrameCount() const = 0;
            virtual float GetFrameRate() const = 0;
            virtual unsigned int GetSWFFlags() const = 0;
            virtual const char* GetFileURL() const = 0;
            virtual void WaitForLoadFinish(bool cancel) const = 0;
            virtual void WaitForFrame(unsigned int frame) const = 0;
            virtual unsigned int GetFileAttributesA() const = 0;
            virtual unsigned int GetMetadata(char* pbuff, unsigned int buffSize) const = 0;
            virtual MemoryHeap* GetLoadDataHeap() const = 0;
            virtual MemoryHeap* GetBindDataHeap() const = 0;
            virtual MemoryHeap* GetImageHeap() const = 0;
            virtual Resource* GetMovieDataResource() const = 0;
            virtual const ExporterInfo* GetExporterInfo() const = 0;
            virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap) = 0;
            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue) = 0;
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue) = 0;
        };

        // src: PDB 1.10.155 (class MovieDefImpl: the bind data holds the data definition)
        class MovieDefImpl : public MovieDef
        {
        public:
            class BindTaskData : public RefCountBase<BindTaskData, 2>
            {
            public:
                MovieDataDef* GetDataDef() const { return pDataDef; }

                MemoryHeap* pHeap;
                Ptr<MovieDataDef> pDataDef;
                unsigned char unknown020[0xe0];
            };

            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue);

            MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }
            Ptr<ASSupport> GetASSupport() const;

            Ptr<StateBagImpl> pStateBag;
            Ptr<LoaderImpl> pLoaderImpl;
            Ptr<MovieDefBindStates> pBindStates;
            Ptr<BindTaskData> pBindData;
        };

        // src: PC_PDB_2019 0x1421f9400 (function name)
        // @f4-second-body 0x1421f9400
        Ptr<ASSupport> MovieDefImpl::GetASSupport() const
        {
            int avmVersion = GetDataDef()->GetASVersion();
            ASSupport* chosen = 0;
            if (avmVersion <= 2)
                chosen = GetAS2Support();
            else
                chosen = GetAS3Support();
            if (chosen == 0)
                return 0;
            return chosen;
        }

        // src: PC_PDB_2019 0x1421f8270
        Movie* MovieDefImpl::CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue)
        {
            ASSupport* scriptSupport = GetASSupport();
            if (scriptSupport == 0)
                return 0;

            MovieImpl* newMovie = scriptSupport->CreateMovie(memContext);
            if (newMovie == 0)
                return 0;

            if (actionControl != 0)
                newMovie->SetActionControl(actionControl);

            if (!newMovie->Init(this))
            {
                newMovie->Release();
                return 0;
            }

            if (newMovie->AdvanceStats)
                newMovie->AdvanceStats->SetMovieDef(newMovie->GetMovieDef());

            newMovie->SetThreadCommandQueue(queue);

            if (initFirstFrame)
                newMovie->Advance(0.0f, 0, true);

            return newMovie;
        }
    }
}
}   // namespace f4m_1421f8270

// @f4 0x1421f8390
// Scaleform::GFx::MovieDefImpl::CreateMemoryContext   gfx_moviedef.cpp:1766
namespace f4m_1421f83a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f83a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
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
public:
     void    Scaleform_RefCountImpl_AddRef();
     void    Scaleform_RefCountImpl_Release();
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->Scaleform_RefCountImpl_AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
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
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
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
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    virtual ResourceKey  GetKey()                        ;
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class	ASIMEManager;
struct  MemoryParams;
class   MemoryContext;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class ASSupport : public State
{
public:
    virtual MovieImpl* CreateMovie(MemoryContext*) =0;
	virtual Ptr<GFx::ASIMEManager> CreateASIMEManager() = 0;
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    virtual ~StateBag () ;
    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    inline Ptr<ASSupport>       GetAS2Support() const         { return *(ASSupport*) GetStateAddRef(State::State_AS2Support); }
    inline Ptr<ASSupport>       GetAS3Support() const         { return *(ASSupport*) GetStateAddRef(State::State_AS3Support); }
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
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
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
public:
    enum FileAttrFlags
    {
        FileAttr_UseNetwork         = 0x0001,
        FileAttr_UseActionScript3   = 0x0008,
        FileAttr_HasMetadata        = 0x0010
    };
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
};
}}
namespace Scaleform {
namespace GFx {
class DataAllocator
{
    struct Block
    {
    };
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;
        MemoryHeap*         pHeap;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
    };
    Ptr<LoadTaskData>  pData;
    int                 GetASVersion() const
    {
        return (GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3) ? 3 : 2;
    }
    unsigned            GetFileAttributesA() const   { return pData->FileAttributes; }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MemoryContext*  CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap);
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    Ptr<ASSupport>          GetASSupport() const;
};
}}
namespace Scaleform { namespace GFx {
MemoryContext* MovieDefImpl::CreateMemoryContext(const char* heapName,
                                                 const MemoryParams& memParams,
                                                 bool debugHeap)
{
    ASSupport* pASSupport = GetASSupport();
    if (pASSupport == 0)
    {
        return 0;
    }
    return pASSupport->CreateMemoryContext(heapName, memParams, debugHeap);
}
Ptr<ASSupport> MovieDefImpl::GetASSupport() const
{
    int asver = GetDataDef()->GetASVersion();
    ASSupport* pASSupport = 0;
    if (asver <= 2)
    {
        pASSupport = GetAS2Support();
    }
    else
    {
        pASSupport = GetAS3Support();
    }
    if (pASSupport == 0)
    {
        return 0;
    }
    return pASSupport;
}
}}
}   // namespace f4m_1421f83a0

// @f4 0x1421f8660
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::SceneInfo>::DestructArray   sf_allocator.h:365
namespace f4m_1421f8670 {
// src: PC_PDB_2019 0x1421f8670
// Scaleform ConstructorMov<GFx::MovieDataDef::SceneInfo>::DestructArray: destroys count scene records (their frame
// labels, the label block and the scene name), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }

        unsigned __int64 Size;
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    ~ArrayData()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

namespace GFx
{
class MovieDataDef
{
public:
    struct FrameLabelInfo
    {
        String Name;
        unsigned int Number;
        unsigned __int64 Pad;
    };

    struct SceneInfo
    {
        String Name;
        unsigned int Offset;
        unsigned int NumFrames;
        unsigned __int64 Pad10;
        ArrayData<FrameLabelInfo, AllocatorLH<FrameLabelInfo, 2>, ArrayDefaultPolicy> Labels;
        unsigned __int64 Pad30;
    };
};
}

template <>
void ConstructorMov<GFx::MovieDataDef::SceneInfo>::DestructArray(GFx::MovieDataDef::SceneInfo* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~SceneInfo();
}
}
}   // namespace f4m_1421f8670

// @f4 0x1421f8ef0
// Scaleform::GFx::MovieBindProcess::FinishBinding   gfx_moviedef.cpp:1732
namespace f4m_1421f8f00 {
extern "C" {
extern void (__stdcall * imp_EnterCriticalSection)(void*);
extern void (__stdcall * imp_LeaveCriticalSection)(void*);
extern void* DAT_142eca820[];
extern void* DAT_142eca150[];
}

namespace Scaleform
{
namespace GFx
{

class Resource
{
public:
    virtual ~Resource();
    bool AddRef_NotZero();
    void Release();
};

class ImagePacker
{
public:
    virtual void Reset();
    virtual void AddImage();
    virtual void AddSubImage();
    virtual void SetParams();
    virtual void Pack();
    virtual void Finish();
};

class TempBindData;

// Stack-allocated visitor passed to MovieDefImpl::VisitResources during binding.
struct ResourceVisitor
{
    void** pVtable;
    ImagePacker* pImagePacker;
    TempBindData* pTempBindData;

    ~ResourceVisitor()
    {
        pVtable = DAT_142eca150;
    }
};

class MovieDefImpl : public Resource
{
public:
    virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25();
    virtual void VisitResources(ResourceVisitor* pVisitor, unsigned int visitMask);
};

// Shared cross-thread state for a background MovieBindProcess loader task.
class BindTaskData
{
public:
    uint8_t headerData[0x20];
    MovieDefImpl* pMovieDef;
    uint8_t stateData[0x48];
    volatile bool BindingComplete;
    uint8_t trailingData[0x27];
    uint8_t lockStorage[0x28];
};

// RAII critical-section guard for BindTaskData's lock.
struct CriticalSectionLocker
{
    void* pLock;

    explicit CriticalSectionLocker(void* pCriticalSection)
        : pLock(pCriticalSection)
    {
        imp_EnterCriticalSection(pLock);
    }

    ~CriticalSectionLocker()
    {
        imp_LeaveCriticalSection(pLock);
    }
};

// src: PC_PDB_2019 Scaleform::GFx::MovieBindProcess
class MovieBindProcess
{
public:
    uint8_t baseFields[0x30];
    ImagePacker* pImagePacker;
    BindTaskData* pBindData;
    uint8_t loaderFields[0x18];
    TempBindData* pTempBindData;

    void FinishBinding();
};

} // namespace GFx
} // namespace Scaleform

static inline Scaleform::GFx::MovieDefImpl* AcquireBoundMovieDef(Scaleform::GFx::BindTaskData* pBindData)
{
    Scaleform::GFx::CriticalSectionLocker lock(pBindData->lockStorage);
    if (pBindData->pMovieDef && pBindData->pMovieDef->AddRef_NotZero())
    {
        return pBindData->pMovieDef;
    }
    return 0;
}

// Finishes packing bound movie resources if an image packer is active, then marks
// the shared BindTaskData as complete for waiting threads.
// src: PC_PDB_2019 0x1421f8f00
void Scaleform::GFx::MovieBindProcess::FinishBinding()
{
    if (pImagePacker)
    {
        ResourceVisitor visitor;
        visitor.pVtable = DAT_142eca820;
        visitor.pImagePacker = pImagePacker;
        visitor.pTempBindData = pTempBindData;

        MovieDefImpl* pMovieDef = AcquireBoundMovieDef(pBindData);
        pMovieDef->VisitResources(&visitor, 2);
        pImagePacker->Finish();
        if (pMovieDef)
        {
            pMovieDef->Release();
        }
    }
    pBindData->BindingComplete = true;
}
}   // namespace f4m_1421f8f00

// @f4 0x1421f8fd0
// Scaleform::GFx::MovieDataDef::LoadTaskData::FinishLoadingFrame   gfx_moviedef.cpp:673
namespace f4m_1421f8fe0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Load_Acquire (Kernel/SF_Atomic.h:666), Store_Release (Kernel/SF_Atomic.h:719), Load_Acquire (Kernel/SF_Atomic.h:720).
// src: PC_PDB_2019 0x1421f8fe0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
    inline void  Store_Release(T val)               { Ops::Store_Release(&Value, val); }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline operator T* () const        { return this->Load_Acquire(); }
    inline T* operator = (T* val)  { this->Store_Release(val); return val; }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    TryAcquireCancel();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
public:
     void  DoLock();
     void  Unlock();
    class Locker
    {
    public:
        Mutex *pMutex;
        Locker(Mutex *pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};
class WaitCondition
{
public:
     void    NotifyAll();
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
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
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace GFx {
class LoadStates;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class FileConstants
{
};
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class   TaskManager;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ParseControl : public State
{
};
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
class Stream : public LogBase<Stream>
{
public:
    inline int   Tell();
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    StringDH        FileName;
    enum {
        Stream_TagStackSize = 2,
        Stream_BufferSize   = 512,
    };
    int             TagStack[Stream_TagStackSize];
    unsigned        TagStackEntryCount;
    unsigned        Pos;
    unsigned        DataSize;
    unsigned        FilePos;
    bool            ResyncFile;
    UByte*          pBuffer;
    unsigned        BufferSize;
    UByte           BuiltinBuffer[Stream_BufferSize];
};
int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
    enum TaskId
    {
        Id_Unknown          = Type_Computation | 1,
        Id_MovieDecoding    = Type_Computation | 2,
        Id_MovieDataLoad    = Type_IO | 1,
        Id_MovieImageLoad   = Type_IO | 2,
        Id_MovieBind        = Type_IO | 3,
    };
protected:
    TaskId               ThisTaskId;
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileStartPos;
    MovieHeaderData  Header;
    UInt16           FileAttributes;
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform {
namespace GFx {
struct TempBindData;
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
    unsigned            Frame;
    unsigned            BytesLoaded;
    unsigned            FontCount;
    unsigned            ImportCount;
    unsigned            ResourceCount;
    ImportData*         pImportData;
    FontDataUseNode*    pFontData;
    ResourceDataNode*   pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
    Mutex           mMutex;
    WaitCondition   WC;
public:
    Mutex&          GetMutex()      { return mMutex; }
    void            UpdateNotify()  { WC.NotifyAll(); }
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieBindProcess;
        MemoryHeap*         pHeap;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
    public:
        bool                FinishLoadingFrame(LoadProcess* plp, bool finished = 0);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
    MovieDataDef*           pDataDef_Unsafe;
    SWFProcessInfo          ProcessInfo;
    Ptr<Render::JPEG::TablesHeader> pJpegTables;
    unsigned                LoadFlags;
    TempBindData*           pTempBindData;
    unsigned                ImportDataCount;
    unsigned                ResourceDataCount;
    unsigned                FontDataCount;
    ImportData*          pImportDataLast;
    ImportData*          pImportData;
    ResourceDataNode*    pResourceData;
    ResourceDataNode*    pResourceDataLast;
    FontDataUseNode*     pFontData;
    FontDataUseNode*     pFontDataLast;
    enum LoadStateType
    {
        LS_LoadingRoot      = 0,
        LS_LoadingSprite    = 1,
        LS_LoadState_Count
    };
    LoadStateType           LoadState;
    TimelineIODef*           pTimelineDef;
    typedef ArrayConstPolicy<32, 16, false> SizePolicyType;
    typedef Array<ExecuteTag*, Stat_Default_Mem, SizePolicyType> ExecuteTagArrayType;
    ExecuteTagArrayType     FrameTags[LS_LoadState_Count];
    ExecuteTagArrayType     InitActionTags;
    unsigned                ASInitActionTagsNum;
    Stream*                 pAltStream;
public:
    const SWFProcessInfo&   GetProcessInfo() const     { return ProcessInfo; }
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    FrameBindData* CreateFrameBindData();
    void            CommitFrameTags();
};
}}
namespace Scaleform { namespace GFx {
bool    MovieDataDef::LoadTaskData::FinishLoadingFrame(LoadProcess *plp, bool finished)
{
    plp->CommitFrameTags();
    bool    success = true;
    FrameBindData* pfdata = plp->CreateFrameBindData();
    if (pfdata)
    {
        pfdata->Frame       = LoadingFrame;
        pfdata->BytesLoaded = plp->GetStream()->Tell() -
                              plp->GetProcessInfo().FileStartPos;
    }
    Mutex::Locker lock(&pFrameUpdate->GetMutex());
    if (pfdata)
    {
        if (!BindData.pFrameData)
            BindData.pFrameData = pfdata;
        else
            BindData.pFrameDataLast->pNextFrame = pfdata;
        BindData.pFrameDataLast = pfdata;
        LoadingFrame++;
        if (finished)
            LoadState = LS_LoadFinished;
    }
    else
    {
        LoadState = LS_LoadError;
        success   = false;
    }
    if (finished || !success)
        pFrameUpdate->UpdateNotify();
    return success;
}
}}
}   // namespace f4m_1421f8fe0

// @f4 0x1421f93f0
// Scaleform::GFx::MovieDefImpl::GetASSupport   gfx_moviedef.cpp:2428
namespace f4m_1421f9400 {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 0x14210ebf0
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release(); // src: PC_PDB_2019 0x14210ec90

private:
    int RefCount; // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019 0x1421f9400
template <class T>
class Ptr {
public:
    Ptr(T* object)
    {
        if (object) {
            object->AddRef();
            pObject = object;
        } else {
            pObject = nullptr;
        }
    }

    Ptr(const Ptr& other) : Ptr(other.pObject) {}

    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace GFx {

class ResourceLibBase;
class LoadUpdateSync;
class StateBagImpl;
class LoaderImpl;
class MovieDefBindStates;
class ExecuteTag;
struct FrameBindData; // src: PC_PDB_2019 0x1421f9e10

// src: PC_PDB_2019 0x1421281b0
class Resource {
public:
    virtual ~Resource();

private:
    int RefCount;           // src: reasoned name for the resource reference count
    ResourceLibBase* pLib; // src: reasoned name for the owning resource library
};

// src: PC_PDB_2019 0x1421016c0
class State : public RefCountVImpl {
public:
    enum StateType {
        State_AS2Support = 0x26,
        State_AS3Support = 0x27,
    };
};

class ASSupport : public State {}; // src: PC_PDB_2019 0x142113870

// src: PC_PDB_2019 0x1421fb8f0
class StateBag {
public:
    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(State::StateType type, State* state);
    virtual State* GetStateAddRef(State::StateType type) const;

    // src: reasoned name for selecting the ActionScript support state
    State* GetASSupportAddRef(int version) const
    {
        if (version <= 2)
            return GetStateAddRef(State::State_AS2Support);
        return GetStateAddRef(State::State_AS3Support);
    }
};

// src: PC_PDB_2019 0x142113000
class MovieDef : public Resource, public StateBag {};

// src: PC_PDB_2019 0x142137170
class CharacterDef : public Resource {
    unsigned int Id;
};

// src: PC_PDB_2019 0x14239d820
class TimelineDef : public CharacterDef {
protected:
    struct Frame {
        ExecuteTag** pTags;
        unsigned int TagCount;
    };
};

// src: PC_PDB_2019 0x1421f6b10
struct MovieHeaderData {
    float FrameRectLeft;
    float FrameRectTop;
    float FrameRectRight;
    float FrameRectBottom;
    float FrameRate;
    unsigned int FrameCount;
    unsigned int Version;
    unsigned int SWFFlags;
    unsigned int FileLength;
    unsigned int TagStart;
};

// src: PC_PDB_2019 0x1421fb6b0
class MovieDataDef : public TimelineDef {
public:
    // src: PC_PDB_2019 0x1421f3d20
    class LoadTaskDataBase : public RefCountVImpl {
    protected:
        // src: reasoned names for the frame lists and their storage
        struct FrameArray {
            Frame* Data;
            size_t Size;
            size_t Capacity;
        };

        FrameArray Playlist;
        FrameArray InitActions;
    };

    // src: PC_PDB_2019 0x142135fe0
    struct SceneInfo; // src: PC_PDB_2019 0x1421f65b0

    class LoadTaskData : public LoadTaskDataBase {
    public:
        unsigned int GetFileAttributesA() const { return FileAttributes; }

    private:
        // src: reasoned names for the loading resources and frame data
        MovieDataDef* pMovieDataDef;
        MemoryHeap* pHeap;
        Ptr<LoadUpdateSync> pFrameUpdateSync;
        const char* pFileURL;
        void* pResources;
        void* pExportedResources;
        void* pFrameLabels;
        SceneInfo* pSceneInfo;
        FrameBindData* pFirstFrameBindData;
        FrameBindData* pLastFrameBindData;
        char* pMetadata;
        unsigned int MetadataSize;
        unsigned int LoadingFrame;
        unsigned int LoadState;
        unsigned int ResourceCount;
        MovieHeaderData Header;
        unsigned int FileAttributes;
    };

    const LoadTaskData* GetLoadTaskData() const { return pData.GetPtr(); }

private:
    // src: reasoned names for the resource key and load task
    struct ResourceKey {
        const void* pInterface;
        void* pHandle;
    };
    ResourceKey Key;
    MemoryHeap* pHeap;
    Ptr<LoadUpdateSync> pFrameUpdateSync;
    Ptr<LoadTaskData> pData;
};

// src: PC_PDB_2019 0x1421f9400
class MovieDefImpl : public MovieDef {
public:
    Ptr<ASSupport> GetASSupport() const;

private:
    // src: PC_PDB_2019 0x1421fafe0
    class BindTaskData : public RefCountVImpl {
    public:
        MovieDefImpl* pMovieDef;
        Ptr<MovieDataDef> pDataDef;
    };

    Ptr<StateBagImpl> pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<BindTaskData> pBindData;
};

// src: PC_PDB_2019 0x1421f9400
Ptr<ASSupport> MovieDefImpl::GetASSupport() const
{
    const unsigned int attributes =
        pBindData->pDataDef->GetLoadTaskData()->GetFileAttributesA();
    const int version = ((attributes & 8) | 0x10) >> 3;
    State* support = GetASSupportAddRef(version);
    if (support) {
        support->Release();
        return static_cast<ASSupport*>(support);
    }
    return nullptr;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f9400

// @f4 0x1421f9760
// Scaleform::GFx::MovieDefImpl::GetCharacterCreateInfo   gfx_moviedef.cpp:2453
namespace f4m_1421f9770 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ResourceCount (GFx/GFx_ResourceHandle.h:222), pResources (GFx/GFx_ResourceHandle.h:223), Frozen (GFx/GFx_ResourceHandle.h:232).
// src: PC_PDB_2019 0x1421f9770
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct ConstIterator
    {
        const C*    operator -> () const;
        bool    operator != (const ConstIterator& it) const;
    };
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    U   Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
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
public:
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   End() const          ;
    ConstIterator   Find(const C& key) const    ;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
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
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
    class HashOp
    {
    };
};
class FileTypeConstants
{
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        AddRef();
    void        Release();
    virtual ~Resource();
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x0080,
        RT_None             = 0,
        RT_Image,
        RT_Font,
        RT_MovieDef,
        RT_SoundSample,
        RT_MovieDataDef     = RT_CharacterDef_Bit | 0,
        RT_ButtonDef,
        RT_TextDef,
        RT_EditTextDef,
        RT_SpriteDef,
        RT_ShapeDef,
        RT_VideoDef,
        RT_TypeCode_Mask    = 0xFF00,
        RT_TypeCode_Shift   = 8
    };
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    inline ResourceType    GetResourceType() const
    {
        return (ResourceType)
            ((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    ResourceHandle()
    {
        HType       = RH_Pointer;
        pResource   = 0;
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    ResourceHandle& operator = (const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType       = src.HType;
        pResource   = src.pResource;
        return *this;
    }
    inline Resource*    GetResourceAndBinding(ResourceBinding* pbindings, ResourceBinding** presBinding) const;
};
struct ResourceBindData
{
    Ptr<Resource>       pResource;
    ResourceBinding*    pBinding;
    ResourceBindData()
    {
        pBinding = 0;
    }
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    volatile unsigned               ResourceCount;
    ResourceBindData* volatile      pResources;
    mutable Lock                    ResourceLock;
    volatile bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
public:
    class MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }
    void            GetResourceData_Locked(ResourceBindData *pdata, unsigned index) const;
    inline void     GetResourceData(ResourceBindData *pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
};
inline Resource* ResourceHandle::GetResourceAndBinding(ResourceBinding* pbinding,
                                                       ResourceBinding** presBinding) const
{
    if (HType == RH_Pointer)
    {
        *presBinding = pbinding;
        return pResource;
    }
    ResourceBindData rbd;
    pbinding->GetResourceData(&rbd, BindIndex);
    *presBinding = rbd.pBinding;
    return  rbd.pResource;
}
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        ResourceHash        Resources;
    public:
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
        struct ResourceLocker
        {
            ResourceLocker(const LoadTaskData* ploadData);
        };
    };
    Ptr<LoadTaskData>  pData;
    bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
    {
        return pData->GetResourceHandle(phandle, rid);
    }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
struct CharacterCreateInfo
{
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource*     pResource;
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
};
}}
namespace Scaleform { namespace GFx {
// @f4-second-body 0x1421fb4e0
bool    MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
{
    ResourceLocker lock(this);
    ResourceHash::ConstIterator ir = Resources.Find(rid);
    if (ir != Resources.End())
    {
        *phandle = ir->Second;
        return 1;
    }
    return 0;
}
CharacterCreateInfo     MovieDefImpl::GetCharacterCreateInfo(ResourceId rid)
{
    ResourceHandle      rh;
    CharacterCreateInfo ccinfo;
    ccinfo.pCharDef     = 0;
    ccinfo.pBindDefImpl = 0;
    ccinfo.pResource    = 0;
    if (GetDataDef()->GetResourceHandle(&rh, rid))
    {
        ResourceBinding* pbinding;
        Resource*        pres =
            rh.GetResourceAndBinding(&pBindData->ResourceBinding, &pbinding);
        if (pres)
        {
            ccinfo.pResource = pres;
            if (pres->GetResourceType() & Resource::RT_CharacterDef_Bit)
            {
                ccinfo.pBindDefImpl = pbinding->GetOwnerDefImpl();
                ccinfo.pCharDef     = (CharacterDef*) pres;
            }
        }
    }
    return ccinfo;
}
}}
}   // namespace f4m_1421f9770

// @f4 0x1421f98e0
// Scaleform::GFx::MovieDefImpl::GetExportedResource   gfx_moviedef.cpp:2338
namespace f4m_1421f98f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f98f0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    AllocInfo(unsigned statId, const char*, unsigned) ;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                ;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
public:
    enum { StatId = SID };
    static void*   Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
    static void*   Realloc(void *p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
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
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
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
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
    inline Ptr() ;
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
public:
    const char* ToCStr() const          ;
    UPInt       GetSize() const         ;
    static UPInt __stdcall BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    struct NoCaseKey
    {
        const String* pStr;
        NoCaseKey(const String &str) ;
    };
    struct NoCaseHashFunctor
    {
        UPInt  operator()(const NoCaseKey& data) const
        {
            UPInt  size = data.pStr->GetSize();
            return String::BernsteinHashFunctionCIS((const char*)data.pStr->ToCStr(), size);
        }
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    struct Iterator : public ConstIterator
    {
    };
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;
    const Entry& E(UPInt index) const;
    struct TableType
    {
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    C     Value;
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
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
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    class HashOp
    {
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        AddRef();
    void        Release();
    virtual ResourceKey  GetKey()                        ;
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    ResourceHandle()
    {
        HType       = RH_Pointer;
        pResource   = 0;
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    ResourceHandle& operator = (const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType       = src.HType;
        pResource   = src.pResource;
        return *this;
    }
    inline bool         IsIndex() const         { return (HType == RH_Index); }
    inline unsigned     GetBindIndex() const    { ((void)0); return BindIndex; }
    inline Resource*    GetResource(const ResourceBinding* pbindings) const;
};
struct ResourceBindData
{
    Ptr<Resource>       pResource;
    ResourceBinding*    pBinding;
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
public:
    void            GetResourceData_Locked(ResourceBindData *pdata, unsigned index) const;
    inline void     GetResourceData(ResourceBindData *pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
};
inline Resource* ResourceHandle::GetResource(const ResourceBinding* pbinding) const
{
    if (HType == RH_Pointer)
        return pResource;
    ResourceBindData rbd;
    pbinding->GetResourceData(&rbd, BindIndex);
    return  rbd.pResource;
}
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    U          Second;
    template<class K>
    static UPInt __stdcall CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt  operator()(const K& data) const { return StringLH_HashNode<U,HashF>::CalcHash(data); }
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
public:
    template<class K>
    bool    GetAlt(const K& key, U* pvalue) const
    {
        const HashNode* p = mHash.GetAlt(key);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
    bool    GetCaseInsensitive(const String& key, U* pvalue) const
    {
        String::NoCaseKey ikey(key);
        return GetAlt(ikey, pvalue);
    }
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class   TaskManager;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderTask : public Task
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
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
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDefImpl;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
    public:
        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;
            ResourceLocker(const LoadTaskData* ploadData)
            {
                pLoadData = 0;
                if (ploadData->LoadState < LS_LoadFinished)
                {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };
    Ptr<LoadTaskData>  pData;
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    bool                    GetExportedResource(ResourceBindData *pdata, const String& symbol, MovieDefImpl* ignoreDef = 0);
};
}}
namespace Scaleform { namespace GFx {
bool MovieDefImpl::GetExportedResource(ResourceBindData *pdata, const String& symbol, MovieDefImpl* ignoreDef)
{
    ResourceHandle hres;
    bool              exportFound = 0;
    {
        MovieDataDef::LoadTaskData::ResourceLocker lock(GetDataDef()->pData);
        exportFound = GetDataDef()->pData->Exports.GetCaseInsensitive(symbol, &hres);
    }
    if (exportFound)
    {
        if (hres.IsIndex())
        {
            pBindData->ResourceBinding.GetResourceData(pdata, hres.GetBindIndex());
        }
        else
        {
            pdata->pBinding = &pBindData->ResourceBinding;
            pdata->pResource= hres.GetResource(&pBindData->ResourceBinding);
        }
        return (pdata->pResource.GetPtr() != 0);
    }
    else
    {
        Array<Ptr<MovieDefImpl>, StatMD_Other_Mem> importsCopy;
        {
            Lock::Locker loc(&pBindData->ImportSourceLock);
            importsCopy.Reserve(pBindData->ImportSourceMovies.GetSize());
            for (UPInt i = 0; i< pBindData->ImportSourceMovies.GetSize(); i++)
            {
                MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
                if (pdef != ignoreDef)
                    importsCopy.PushBack(pdef);
            }
        }
        for (unsigned i = 0; i<importsCopy.GetSize(); i++)
        {
            MovieDefImpl* pdef = importsCopy[i].GetPtr();
            if (pdef && pdef->GetExportedResource(pdata, symbol))
                return 1;
        }
    }
    return 0;
}
}}
}   // namespace f4m_1421f98f0

// @f4 0x1421f9ea0
// Scaleform::GFx::MovieDefImpl::GetFontResource   gfx_moviedef.cpp:2674
namespace f4m_1421f9eb0 {
// src: PC_PDB_2019 0x1421f9eb0 (function name, parameter names, the locals rbd and rh, the static fontlibKey)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
struct _RTL_CRITICAL_SECTION
{
    uint8_t unknown000[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    // src: PDB 1.10.155 (class Lock and its scoped Locker)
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

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        _RTL_CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (class template AtomicValueBase and AtomicPtr: the volatile word behind a chained pointer)
    template <class ValueT>
    class AtomicValueBase
    {
    public:
        operator ValueT() const { return Value; }

        ValueT volatile Value;
    };

    template <class Obj>
    class AtomicPtr : public AtomicValueBase<Obj*>
    {
    public:
        Obj* operator->() const { return this->Value; }
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }
        Obj* GetPtr() const { return pObject; }

        Ptr<Obj>& operator=(Obj* obj)
        {
            if (obj)
                obj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = obj;
            return *this;
        }
        Ptr<Obj>& operator=(const Ptr<Obj>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        Obj* pObject;
    };

    // src: PDB 1.10.155 (class String: the shared data block behind a tagged pointer; the out-of-line members are declared only)
    class String
    {
    public:
        struct NoCaseHashFunctor
        {
        };

        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
            return u.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        void operator=(const String& src);
        int CompareNoCase(const char* str) const { return CompareNoCase(GetData()->Data, str); }
        static int CompareNoCase(const char* a, const char* b);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (class templates of the case-insensitive string set: Set is an out-of-line member template)
    template <class Elem, int Tag>
    struct AllocatorGH
    {
    };

    template <class Elem, int Tag>
    struct AllocatorLH
    {
    };

    template <class Elem, class HashFn>
    class HashsetCachedEntry
    {
    public:
        __int64 NextInChain;
        UPInt HashValue;
        Elem Value;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSetBase
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry> SelfType;

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator() : pHash(0), Index(0) {}
            ConstIterator(const SelfType* phash, __int64 index) : pHash(phash), Index(index) {}

            bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (__int64)pHash->pTable->SizeMask); }

            bool operator==(const ConstIterator& it) const
            {
                if (IsEnd() && it.IsEnd())
                    return true;
                return (pHash == it.pHash) && (Index == it.Index);
            }
            bool operator!=(const ConstIterator& it) const { return !(*this == it); }

            const Elem* operator->() const { return &pHash->E(Index).Value; }

            const SelfType* pHash;
            __int64 Index;
        };

        template <class QueryT>
        void Set(void* pmemAddr, const QueryT& key);


        struct Iterator : public ConstIterator
        {
            Iterator() : ConstIterator(0, 0) {}
            Iterator(const SelfType* phash, __int64 index) : ConstIterator(phash, index) {}
        };

        Iterator End() { return Iterator(0, 0); }
        ConstIterator End() const { return const_cast<SelfType*>(this)->End(); }

        template <class QueryT>
        Iterator FindAlt(const QueryT& key)
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
                return Iterator(this, index);
            return Iterator(0, 0);
        }

        template <class QueryT>
        ConstIterator FindAlt(const QueryT& key) const
        {
            return const_cast<SelfType*>(this)->FindAlt(key);
        }

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        TableType* pTable;

    private:
        template <class QueryT>
        __int64 findIndexAlt(const QueryT& key) const
        {
            if (pTable == 0)
                return -1;

            UPInt hashValue = AltHashFn()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class QueryT>
        __int64 findIndexCore(const QueryT& key, UPInt hashValue) const;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSet : public HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry>
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry> BaseType;

        template <class QueryT>
        void Set(const QueryT& key)
        {
            BaseType::Set(this, key);
        }
    };

    // src: PDB 1.10.155 (class templates of the resource table: a hash of nodes that hold the key and the value)
    template <class KeyT, class ValT, class HashFn>
    struct HashNode
    {
        struct NodeHashF
        {
            UPInt operator()(const HashNode& node) const { return HashFn()(node.First); }
        };

        struct NodeAltHashF
        {
            UPInt operator()(const KeyT& data) const { return HashFn()(data); }
        };

        KeyT First;
        ValT Second;
    };

    template <class Elem, class HashFn>
    class HashsetNodeEntry
    {
    public:
        __int64 NextInChain;
        Elem Value;
    };

    template <class KeyT, class ValT, class HashFn, class Alloc, class NodeT, class Entry, class SetType>
    class Hash
    {
    public:
        typedef typename SetType::ConstIterator ConstIterator;

        ConstIterator End() const { return mHash.End(); }
        ConstIterator Find(const KeyT& key) const { return mHash.FindAlt(key); }

        SetType mHash;
    };

    template <class KeyT, class ValT, class HashFn, int Tag, class NodeT, class Entry>
    class HashLH : public Hash<KeyT, ValT, HashFn, AllocatorLH<KeyT, Tag>, NodeT, Entry,
        HashSet<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, AllocatorLH<KeyT, Tag>, Entry> >
    {
    };

    template <class KeyT, class ValT, class HashFn, int Tag>
    class HashUncachedLH : public HashLH<KeyT, ValT, HashFn, Tag, HashNode<KeyT, ValT, HashFn>,
        HashsetNodeEntry<HashNode<KeyT, ValT, HashFn>, typename HashNode<KeyT, ValT, HashFn>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayLH over the array base: data pointer, size and policy)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class Elem, class Alloc, class Policy>
    struct ArrayDataBase
    {
        typedef Elem ValueType;

        Elem* Data;
        UPInt Size;
        Policy SizePolicy;
    };

    template <class Elem, class Alloc, class Policy>
    struct ArrayData : public ArrayDataBase<Elem, Alloc, Policy>
    {
    };

    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }

        Store Data;
    };

    template <class Elem, int Tag, class Policy>
    class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, Tag>, Policy> >
    {
    };

    namespace Render
    {
        template <class Num>
        struct Rect;
        class TextureGlyph;
        class ShapeDataInterface;
        class GlyphShape;
        class GlyphRaster;

        // src: PDB 1.10.155 (class RefCountBase of the font: the virtual destructor, then the count)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_BoldItalic = 3,
                FF_Style_Mask = 3,
                FF_DeviceFont = 0x10,
                FF_NotResolved = 0x40,
                FF_CodePage_Mask = 0x300
            };

            virtual ~Font();
            virtual const char* GetName() const = 0;
            virtual int GetGlyphIndex(unsigned short code) = 0;
            virtual float GetAdvance(unsigned int glyphIndex) const = 0;
            virtual float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const = 0;
            virtual float GetGlyphWidth(unsigned int glyphIndex) const = 0;
            virtual float GetGlyphHeight(unsigned int glyphIndex) const = 0;
            virtual Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Rect<float>* prect) const = 0;
            virtual bool IsHintedVectorGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
            virtual bool IsHintedRasterGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
            virtual const TextureGlyph* GetTextureGlyph(unsigned int glyphIndex) const;
            virtual void* GetTextureGlyphData() const;
            virtual void SetTextureGlyphData(void* data);
            virtual float GetTextureGlyphHeight() const;
            virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned int glyphIndex) const = 0;
            virtual bool GetTemporaryGlyphShape(unsigned int glyphIndex, unsigned int hintedSize, GlyphShape* shape);
            virtual bool GetGlyphRaster(unsigned int glyphIndex, unsigned int hintedSize, GlyphRaster* raster);
            virtual int GetCharValue(unsigned int glyphIndex) const;
            virtual unsigned int GetGlyphShapeCount() const;
            virtual bool HasVectorOrRasterGlyphs() const;
            virtual String GetCharRanges() const;
            virtual float GetNominalGlyphWidth() const;
            virtual float GetNominalGlyphHeight() const;

            unsigned int GetFontFlags() const { return Flags; }
            bool IsResolved() const { return (Flags & FF_NotResolved) == 0; }

            // The game's flag rule: the device flag and the code page are compared only when the query asks for them.
            static bool MatchFontFlags_Static(unsigned int fontFlags, unsigned int matchFlags)
            {
                unsigned int matchMask = (matchFlags & FF_DeviceFont) | ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0);
                unsigned int ourFlags = fontFlags & (FF_Style_Mask | matchMask);
                unsigned int flags = matchFlags & (FF_Style_Mask | FF_DeviceFont | FF_CodePage_Mask);
                return ourFlags == flags;
            }

            bool MatchFontFlags(unsigned int matchFlags) const { return MatchFontFlags_Static(GetFontFlags(), matchFlags); }

            bool MatchFont(const char* name, unsigned int matchFlags) const
            {
                return MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name);
            }

            volatile int RefCount;
            unsigned char unknown00c[0x4];
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            unsigned char unknown020[0x18];
        };
    }

    namespace GFx
    {
        class ResourceBinding;
        class ResourceId;
        class MovieDefImpl;
        class LoadStates;
        class MemoryContext;
        class MemoryParams;
        class ActionControl;
        class ExporterInfo;
        class ResourceReport;
        class Movie;
        class StateBagImpl;
        class LoaderImpl;
        class MovieDefBindStates;
        class FontResource;
        class FrameBindData;
        class ResourceDataNode;

        // src: PDB 1.10.155 (struct ResourceKey)
        struct ResourceKey
        {
            struct KeyInterface;

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (class Resource: AddRef and Release are out of line in the game)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Font = 2
            };

            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;
            virtual ResourceReport* GetResourceReport();

            void AddRef();
            void Release();

            ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xff00) >> 8); }

            volatile long RefCount;
            unsigned char unknown00c[0x4];
            void* pLib;
        };

        // src: PDB 1.10.155 (class FontResource: the font behind the resource)
        class FontResource : public Resource
        {
        public:
            Render::Font* GetFont() const { return pFont; }
            const char* GetName() const { return pFont->GetName(); }

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PDB 1.10.155 (class ResourceId: the copy constructor makes it travel by reference)
        class ResourceId
        {
        public:
            ResourceId() : Id(0) {}
            ResourceId(unsigned long id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            ResourceId operator=(const ResourceId& src)
            {
                Id = src.Id;
                return *this;
            }

            class HashOp
            {
            public:
                UPInt operator()(const ResourceId& rid)
                {
                    UPInt id = rid.Id;
                    return id ^ (id >> 8);
                }
            };

            unsigned long Id;
        };

        // src: PDB 1.10.155 (class ResourceHandle: either a pointer or a binding index)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ResourceHandle() : HType(RH_Pointer), pResource(0) {}
            ~ResourceHandle()
            {
                if ((HType == RH_Pointer) && pResource)
                    pResource->Release();
            }

            ResourceHandle& operator=(const ResourceHandle& src)
            {
                if ((src.HType == RH_Pointer) && src.pResource)
                    src.pResource->AddRef();
                if ((HType == RH_Pointer) && pResource)
                    pResource->Release();
                HType = src.HType;
                pResource = src.pResource;
                return *this;
            }

            Resource* GetResource(const ResourceBinding* pbinding) const;

            HandleType HType;
            union
            {
                unsigned int BindIndex;
                Resource* pResource;
            };
        };

        // src: PDB 1.10.155 (struct ResourceBindData)
        struct ResourceBindData
        {
            ResourceBindData() : pBinding(0) {}
            ResourceBindData(const ResourceBindData& src)
            {
                pResource = src.pResource;
                pBinding = src.pBinding;
            }

            ResourceBindData& operator=(const ResourceBindData& src)
            {
                pResource = src.pResource;
                pBinding = src.pBinding;
                return *this;
            }

            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (class ResourceBinding: the locked slow path is out of line; frozen tables are read in line)
        class ResourceBinding
        {
        public:
            void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;

            inline void GetResourceData(ResourceBindData* pdata, unsigned int index) const
            {
                if (Frozen && (index < ResourceCount))
                    *pdata = pResources[index];
                else
                    GetResourceData_Locked(pdata, index);
            }

            MemoryHeap* pHeap;
            volatile unsigned int ResourceCount;
            ResourceBindData* volatile pResources;
            Lock ResourceLock;
            volatile bool Frozen;
            Resource* pOwnerDefRes;
        };

        inline Resource* ResourceHandle::GetResource(const ResourceBinding* pbinding) const
        {
            if (HType == RH_Pointer)
                return pResource;

            ResourceBindData rbd;
            pbinding->GetResourceData(&rbd, BindIndex);
            return rbd.pResource;
        }

        // src: PDB 1.10.155 (struct FontDataUseNode)
        struct FontDataUseNode
        {
            ResourceId Id;
            Ptr<Render::Font> pFontData;
            unsigned int BindIndex;
            AtomicPtr<FontDataUseNode> pNext;
        };

        // src: PDB 1.10.155 (class ImportData and its Symbol)
        class ImportData
        {
        public:
            struct Symbol
            {
                String SymbolName;
                int CharacterId;
                unsigned int BindIndex;
            };

            ArrayLH<Symbol, 2, ArrayDefaultPolicy> Imports;
            StringLH SourceUrl;
            unsigned int Frame;
            unsigned int ImportIndex;
            AtomicPtr<ImportData> pNext;
        };

        // src: PDB 1.10.155 (struct DefBindingData of the loaded movie data)
        struct DefBindingData
        {
            AtomicPtr<FrameBindData> pFrameData;
            FrameBindData* pFrameDataLast;
            AtomicPtr<ImportData> pImports;
            ImportData* pImportsLast;
            AtomicPtr<FontDataUseNode> pFonts;
            FontDataUseNode* pFontsLast;
            AtomicPtr<ResourceDataNode> pResourceNodes;
            ResourceDataNode* pResourceNodesLast;
        };

        // src: PDB 1.10.155 (class MovieDataDef: the timeline and report bases, the resource key, then the loaded data;
        // its nested LoadTaskData holds the header, the playlists and the tables, shown here as gaps)
        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
            public:
                enum FileAttrType
                {
                    FileAttr_UseActionScript3 = 8
                };

                enum MovieLoadState
                {
                    LS_Uninitialized = 0,
                    LS_LoadingFrames = 1,
                    LS_LoadFinished = 2,
                    LS_LoadCanceled = 3,
                    LS_LoadError = 4
                };

                typedef HashUncachedLH<ResourceId, ResourceHandle, ResourceId::HashOp, 2> ResourceHash;

                struct ResourceLocker
                {
                    const LoadTaskData* pLoadData;

                    ResourceLocker(const LoadTaskData* ploadData)
                    {
                        pLoadData = 0;
                        if (ploadData->LoadState < LS_LoadFinished)
                        {
                            pLoadData = ploadData;
                            pLoadData->ResourceLock.DoLock();
                        }
                    }
                    ~ResourceLocker()
                    {
                        if (pLoadData)
                            pLoadData->ResourceLock.Unlock();
                    }
                };

                bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;

                FontDataUseNode* GetFirstFont() const { return BindData.pFonts; }
                ImportData* GetFirstImport() const { return BindData.pImports; }

                unsigned char unknown000[0xd0];
                unsigned int FileAttributes;
                unsigned char unknown0d4[0x10];
                MovieLoadState LoadState;
                unsigned char unknown0e8[0x18];
                DefBindingData BindData;
                unsigned char unknown140[0x8];
                mutable Lock ResourceLock;
                unsigned char unknown170[0x8];
                ResourceHash Resources;
                unsigned char unknown180[0x90];
            };

            FontDataUseNode* GetFirstFont() const { return pData->GetFirstFont(); }
            ImportData* GetFirstImport() const { return pData->GetFirstImport(); }
            int GetASVersion() const { return (pData->FileAttributes & LoadTaskData::FileAttr_UseActionScript3) ? 3 : 2; }
            bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const { return pData->GetResourceHandle(phandle, rid); }

            unsigned char unknown000[0x38];
            int MovieType;
            unsigned char unknown03c[0x4];
            Ptr<LoadTaskData> pData;
        };

        // src: PDB 1.10.155 (class StateBag: the second base of the movie definition)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
        };

        // src: PDB 1.10.155 (class MovieDef: the pure virtual slots 4 to 27, declared where the PDB declares them)
        class MovieDef : public Resource, public StateBag
        {
        public:
            class ImportVisitor;
            class ResourceVisitor;

            virtual unsigned int GetVersion() const = 0;
            virtual unsigned int GetLoadingFrame() const = 0;
            virtual float GetWidth() const = 0;
            virtual float GetHeight() const = 0;
            virtual unsigned int GetFrameCount() const = 0;
            virtual float GetFrameRate() const = 0;
            virtual Render::Rect<float> GetFrameRect() const = 0;
            virtual unsigned int GetSWFFlags() const = 0;
            virtual const char* GetFileURL() const = 0;
            virtual void WaitForLoadFinish(bool cancel) const = 0;
            virtual void WaitForFrame(unsigned int frame) const = 0;
            virtual unsigned int GetFileAttributesA() const = 0;
            virtual unsigned int GetMetadata(char* pbuff, unsigned int buffSize) const = 0;
            virtual MemoryHeap* GetLoadDataHeap() const = 0;
            virtual MemoryHeap* GetBindDataHeap() const = 0;
            virtual MemoryHeap* GetImageHeap() const = 0;
            virtual Resource* GetMovieDataResource() const = 0;
            virtual const ExporterInfo* GetExporterInfo() const = 0;
            virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap) = 0;
            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, void* queue) = 0;
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, void* queue) = 0;
            virtual void VisitImportedMovies(ImportVisitor* visitor) = 0;
            virtual void VisitResources(ResourceVisitor* visitor, unsigned int visitMask) = 0;
            virtual Resource* GetResource(const char* pexportName) const = 0;
        };

        // src: PDB 1.10.155 (class MovieDefImpl: the bind data holds the resource binding, the data definition and the import movies)
        class MovieDefImpl : public MovieDef
        {
        public:
            struct SearchInfo
            {
                enum SearchStatus
                {
                    NotFound = 0,
                    FoundInResources = 1,
                    FoundInResourcesNoGlyphs = 2,
                    FoundInResourcesNeedFaux = 3,
                    FoundInImports = 4,
                    FoundInImportsFontLib = 5,
                    FoundInExports = 6
                };

                SearchStatus Status;
                HashSet<String, String::NoCaseHashFunctor, String::NoCaseHashFunctor, AllocatorGH<String, 2>,
                    HashsetCachedEntry<String, String::NoCaseHashFunctor> > ImportSearchUrls;
                String ImportFoundUrl;
            };

            class BindTaskData
            {
            public:
                MovieDataDef* GetDataDef() const { return pDataDef; }

                unsigned char unknown000[0x10];
                unsigned char unknown010[0x8];
                Ptr<MovieDataDef> pDataDef;
                unsigned char unknown020[0x10];
                ResourceBinding ResourceBinding;
                ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
                Lock ImportSourceLock;
                unsigned char unknown0c0[0x40];
            };

            virtual FontResource* GetFontResource(const char* pfontName, unsigned int styleFlags, SearchInfo* psearchInfo);

            MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }

            Ptr<StateBagImpl> pStateBag;
            Ptr<LoaderImpl> pLoaderImpl;
            Ptr<MovieDefBindStates> pBindStates;
            Ptr<BindTaskData> pBindData;
        };

        // @f4-second-body 0x1421fb4e0
        // src: PC_PDB_2019 0x1421fb4e0
        bool MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
        {
            ResourceLocker lock(this);

            ResourceHash::ConstIterator ir = Resources.Find(rid);
            if (ir != Resources.End())
            {
                *phandle = ir->Second;
                return 1;
            }
            return 0;
        }

        FontResource* MovieDefImpl::GetFontResource(const char* pfontName, unsigned int styleFlags, SearchInfo* psearchInfo)
        {
            MovieDataDef* pdataDef = GetDataDef();

            for (FontDataUseNode* pfont = pdataDef->GetFirstFont(); pfont != 0; pfont = pfont->pNext)
            {
                if (pfont->pFontData->MatchFont(pfontName, styleFlags))
                {
                    ResourceBindData rbd;
                    pBindData->ResourceBinding.GetResourceData(&rbd, pfont->BindIndex);
                    if (rbd.pResource)
                    {
                        FontResource* pfontRes = (FontResource*)rbd.pResource.GetPtr();
                        if (psearchInfo)
                        {
                            if (!pfontRes->GetFont()->IsResolved())
                                psearchInfo->Status = SearchInfo::FoundInResourcesNoGlyphs;
                            else if ((styleFlags & Render::Font::FF_BoldItalic) && !pfontRes->GetFont()->HasVectorOrRasterGlyphs())
                                psearchInfo->Status = SearchInfo::FoundInResourcesNeedFaux;
                            else
                                psearchInfo->Status = SearchInfo::FoundInResources;
                        }
                        return pfontRes;
                    }
                }
            }

            // Imported names also count as font names, so an imported shared font is found by its import name or its real name.
            ImportData* pimport = pdataDef->GetFirstImport();

            for (; pimport != 0; pimport = pimport->pNext)
            {
                for (unsigned int j = 0; j < pimport->Imports.GetSize(); j++)
                {
                    if (psearchInfo)
                        psearchInfo->ImportSearchUrls.Set(pimport->SourceUrl);

                    ResourceHandle rh;
                    if (pdataDef->GetResourceHandle(&rh, ResourceId(pimport->Imports[j].CharacterId)))
                    {
                        Resource* pres = rh.GetResource(&pBindData->ResourceBinding);
                        if (pres && (pres->GetResourceType() == Resource::RT_Font))
                        {
                            FontResource* pfontRes = (FontResource*)pres;
                            if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                            {
                                if (!pimport->Imports[j].SymbolName.CompareNoCase(pfontName) ||
                                    !String::CompareNoCase(pfontRes->GetName(), pfontName))
                                {
                                    if (psearchInfo)
                                    {
                                        const UPInt fontlibKeySize = sizeof("gfxfontlib.swf") - 1;

                                        if ((pimport->SourceUrl.GetSize() >= fontlibKeySize) &&
                                            (String::CompareNoCase(pimport->SourceUrl.ToCStr() + (pimport->SourceUrl.GetSize() - fontlibKeySize), "gfxfontlib.swf") == 0))
                                            psearchInfo->Status = SearchInfo::FoundInImportsFontLib;
                                        else
                                            psearchInfo->Status = SearchInfo::FoundInImports;
                                        psearchInfo->ImportFoundUrl = pimport->SourceUrl;
                                    }
                                    return pfontRes;
                                }
                            }
                        }
                    }
                }
            }

            // Exported fonts are looked up by name as well.
            Resource* pres = GetResource(pfontName);
            if (pres && (pres->GetResourceType() == Resource::RT_Font))
            {
                FontResource* pfontRes = (FontResource*)pres;
                if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                {
                    if (psearchInfo)
                        psearchInfo->Status = SearchInfo::FoundInExports;
                    return pfontRes;
                }
            }

            if (!pres && pdataDef->GetASVersion() >= 3 && pdataDef->GetFirstImport())
            {
                // An AS3 movie also searches every imported source movie for the font by its name.
                Lock::Locker loc(&pBindData->ImportSourceLock);
                for (UPInt i = 0; i < pBindData->ImportSourceMovies.GetSize(); i++)
                {
                    MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
                    if (pdef)
                    {
                        FontResource* rv = pdef->GetFontResource(pfontName, styleFlags, psearchInfo);
                        if (rv)
                            return rv;
                    }
                }
            }

            if (psearchInfo)
                psearchInfo->Status = SearchInfo::NotFound;
            return 0;
        }
    }
}
}   // namespace f4m_1421f9eb0

// @f4 0x1421fa400
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFrameLabel   gfx_moviedef.cpp:930
namespace f4m_1421fa410 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class String {
public:
    struct NoCaseHashFunctor {};
    void* pData;
};

template<class C, class HashF>
struct StringLH_HashNode {
    struct NodeHashF {};
};

template<class N, class H>
class HashsetCachedNodeEntry {};

template<class C, int SID, class HashF, class NodeT, class EntryT>
class StringHashLH {
    void* pTable;
};

struct Lock {
    char cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
    struct Locker {
        Lock* pLock;
        Locker(Lock* l) : pLock(l) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> FrameNode;
typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, FrameNode,
                     HashsetCachedNodeEntry<FrameNode, FrameNode::NodeHashF> > NamedFramesHash;

struct MovieDataDef {
    static const String* TranslateNumberToFrameString(const NamedFramesHash& namedFrames,
                                                      unsigned int frameNumber,
                                                      unsigned int* exactFrameNumberForLabel);
    struct LoadTaskData {
        char pad0[0xe4];
        int LoadState;
        char pad1[0x190 - 0xe8];
        Lock PlaylistLock;
        char pad2[0x1f0 - 0x190 - sizeof(Lock)];
        NamedFramesHash NamedFrames;
        const String* GetFrameLabel(unsigned int frameNumber, unsigned int* exactFrameNumberForLabel) const;
    };
};

// src: PC_PDB_2019 0x1421fa410
const String* MovieDataDef::LoadTaskData::GetFrameLabel(unsigned int frameNumber, unsigned int* exactFrameNumberForLabel) const
{
    if (LoadState >= 2)
        return TranslateNumberToFrameString(NamedFrames, frameNumber, exactFrameNumberForLabel);
    Lock::Locker lock(const_cast<Lock*>(&PlaylistLock));
    return TranslateNumberToFrameString(NamedFrames, frameNumber, exactFrameNumberForLabel);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fa410

// @f4 0x1421fa4a0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetFrameLabels   gfx_moviedef.cpp:940
namespace f4m_1421fa4b0 {
// src: PC_PDB_2019 0x1421fa4b0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, copy constructor)
    class String
    {
    public:
        String(const String& source);

        // src: PDB 1.10.155 (NoCaseHashFunctor)
        struct NoCaseHashFunctor
        {
        };

        uint64_t unknown000[0x1];
    };

    // src: PDB 1.10.155 (base)
    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    struct ConstructorMov
    {
        static void Construct(void* place, const T& source) { ::new (place) T(source); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorGH : public ConstructorMov<T>
    {
    };

    template <class T, int Id>
    struct AllocatorLH;

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF)
    template <class T, class Hasher>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class T, class Hasher>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, ConstIterator, Begin, End)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        struct ConstIterator
        {
            ConstIterator(const HashSetBase* owner, __int64 index) : pHash(owner), Index(index) {}

            const T* operator->() const { return &pHash->E(Index).Value; }

            // step to the next filled entry
            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const HashSetBase* pHash;
            __int64 Index;
        };

        // src: PDB 1.10.155 (Iterator, base)
        struct Iterator : public ConstIterator
        {
            Iterator(const HashSetBase* owner, __int64 index) : ConstIterator(owner, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }
        ConstIterator End() const { return const_cast<HashSetBase*>(this)->End(); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (member mHash, Begin, End; the member's set type is written as its HashSetBase base)
    template <class T, int Id, class Hasher, class Node, class Element>
    class StringHashLH
    {
    public:
        typedef HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<T, Id>, Element>
            Container;
        typedef typename Container::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }
        ConstIterator End() const { return mHash.End(); }

        Container mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (nested data, members, GetFrameLabels)
        class MovieDataDef
        {
        public:
            enum MovieLoadState
            {
                LS_Uninitialized = 0,
                LS_LoadingFrames = 1,
                LS_LoadFinished = 2
            };

            class LoadTaskData
            {
            public:
                Array<String, 2, ArrayDefaultPolicy>* GetFrameLabels(unsigned int frameNumber,
                                                                     Array<String, 2, ArrayDefaultPolicy>* destArr) const;

                uint8_t unknown000[0xe4];
                MovieLoadState LoadState;
                uint8_t unknown0e8[0xa8];
                mutable Lock PlaylistLock;
                uint8_t unknown1b8[0x38];
                StringHashLH<unsigned int, 2, String::NoCaseHashFunctor,
                             StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                             HashsetCachedNodeEntry<StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                                    StringLH_HashNode<unsigned int,
                                                                      String::NoCaseHashFunctor>::NodeHashF> >
                    NamedFrames;
                uint8_t unknown1f8[0x18];
            };
        };

        Array<String, 2, ArrayDefaultPolicy>* MovieDataDef::LoadTaskData::GetFrameLabels(
            unsigned int frameNumber, Array<String, 2, ArrayDefaultPolicy>* destArr) const
        {
            // the frame names are only locked while loading is still going on
            bool heldLock = false;
            if (LoadState < LS_LoadFinished)
            {
                PlaylistLock.DoLock();
                heldLock = true;
            }

            typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor,
                                 StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                 HashsetCachedNodeEntry<StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                                        StringLH_HashNode<unsigned int,
                                                                          String::NoCaseHashFunctor>::NodeHashF> >
                FrameHash;
            FrameHash::ConstIterator it = NamedFrames.Begin();
            int count = 0;
            while (it != NamedFrames.End())
            {
                if (frameNumber == it->Second)
                {
                    destArr->PushBack(it->First);
                    ++count;
                }
                ++it;
            }

            if (heldLock)
            {
                PlaylistLock.Unlock();
            }
            return count ? destArr : 0;
        }
    }
}
}   // namespace f4m_1421fa4b0

// @f4 0x1421fadd0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetLabeledFrame   gfx_moviedef.cpp:920
namespace f4m_1421fade0 {
// Frame-name lookup table (src: PDB 1.10.155)
struct NamedFramesMap
{
    uint8_t opaque[0x40];
};

extern bool GFx_MovieDataDef_TranslateFrameString(const NamedFramesMap* frames, const char* label,
                          unsigned int* frameNumber, bool translateNumbers);

// Scoped lock over a Windows critical section (src: reasoned)
class ScopedLock
{
public:
    explicit ScopedLock(CRITICAL_SECTION* section) : section_(section) { EnterCriticalSection(section_); }
    ~ScopedLock() { LeaveCriticalSection(section_); }

private:
    CRITICAL_SECTION* section_;
};

namespace Scaleform {
namespace GFx {
namespace MovieDataDef {

// Layout from the 2019-10-20 symbols (src: PC_PDB_2019 0x1421fade0)
class LoadTaskData
{
public:
    bool GetLabeledFrame(char const* label, unsigned int* frameNumber, bool translateNumbers) const;

private:
    uint8_t pad0[0xe4];
    int32_t loadState; // 0xe4
    uint8_t pad1[0x190 - 0xe4 - 4];
    mutable CRITICAL_SECTION playlistLock; // 0x190
    uint8_t pad2[0x1f0 - 0x190 - sizeof(CRITICAL_SECTION)];
    NamedFramesMap namedFrames; // 0x1f0
};

// src: PC_PDB_2019 0x1421fade0
bool LoadTaskData::GetLabeledFrame(char const* label, unsigned int* frameNumber, bool translateNumbers) const
{
    if (loadState >= 2)
        return GFx_MovieDataDef_TranslateFrameString(&namedFrames, label, frameNumber, translateNumbers);

    ScopedLock lock(&playlistLock);
    return GFx_MovieDataDef_TranslateFrameString(&namedFrames, label, frameNumber, translateNumbers);
}

} // namespace MovieDataDef
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fade0

// @f4 0x1421fafd0
// Scaleform::GFx::MovieDefImpl::BindTaskData::GetMovieDefImplAddRef   gfx_moviedef.cpp:1917
namespace f4m_1421fafe0 {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform
{
// A critical section with the engine's lock interface.
class Lock
{
public:
    void Enter() { EnterCriticalSection(&m_cs); }
    void Leave() { LeaveCriticalSection(&m_cs); }

    CRITICAL_SECTION m_cs;                                  // +0x00
};

class LockGuard
{
public:
    explicit LockGuard(Lock& rLock) : m_pLock(&rLock) { m_pLock->Enter(); }
    ~LockGuard() { m_pLock->Leave(); }

private:
    Lock* m_pLock;
};

namespace GFx
{
class Resource
{
public:
    bool AddRef_NotZero();
};

class MovieDefImpl : public Resource
{
public:
    class BindTaskData
    {
    public:
        MovieDefImpl* GetMovieDefImplAddRef();

        unsigned char m_pad_0000[0x20];                     // +0x00
        MovieDefImpl* pDefImpl_Unsafe;                      // +0x20
        unsigned char m_pad_0028[0x98 - 0x28];              // +0x28
        Lock ImportSourceLock;                              // +0x98
    };
};
}
}

// src: PC_PDB_2019 0x1421fafe0
Scaleform::GFx::MovieDefImpl* Scaleform::GFx::MovieDefImpl::BindTaskData::GetMovieDefImplAddRef()
{
    Scaleform::LockGuard kGuard(ImportSourceLock);

    return (pDefImpl_Unsafe && pDefImpl_Unsafe->AddRef_NotZero()) ? pDefImpl_Unsafe : 0;
}
}   // namespace f4m_1421fafe0

// @f4 0x1421fb2d0
// Scaleform::GFx::MovieDefImpl::GetResource   gfx_moviedef.cpp:2645
namespace f4m_1421fb2e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::GetResource
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Hash.h, SF_StringHash.h, SF_String.h, Src/GFx/GFx_ResourceHandle.h
// src: PC_PDB_2019 0x1421fb2e0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SInt64;
typedef __int64 SPInt;

class MemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Lock {
public:
    char cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
};

class String {
public:
    struct DataDesc {
        UPInt Size;
        long  RefCount;
    };
    UPInt HeapTypeBits;

    String(const char* pdata);
    ~String()
    {
        DataDesc* d = GetData();
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(UPInt)3); }
    const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }
    UPInt GetSize() const { return GetData()->Size & 0x7FFFFFFFFFFFFFFFui64; }

    static UPInt BernsteinHashFunctionCIS(const void* pdata, UPInt size, UPInt seed);

    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
    struct NoCaseHashFunctor {
        UPInt operator()(const NoCaseKey& data) const
        {
            UPInt size = data.pStr->GetSize();
            return String::BernsteinHashFunctionCIS((const char*)data.pStr->ToCStr(), size, 5381);
        }
    };
};

namespace GFx {

class Resource {
public:
    virtual void* Slot0();
    virtual void* Slot1();
};

class ResourceBinding {
public:
    char pad[0x50];
};

class ResourceHandle {
public:
    enum HandleType { RH_Pointer, RH_Index };
    HandleType HType;
    union {
        unsigned  BindIndex;
        Resource* pResource;
    };
    Resource* GetResource(const ResourceBinding* pbindings) const;
};

}

template<class Value, class HashF>
struct StringLH_HashNode {
    typedef String KeyType;
    typedef Value ValueType;
    struct NodeHashF {
        UPInt operator()(const KeyType& key) const { return 0; }
    };
    struct NodeAltHashF {
        template<class K>
        UPInt operator()(const K& key) const { return HashF()(key); }
    };
    String First;
    Value  Second;
};

template<class T, int Alignment>
struct AllocatorLH {
    enum { Align = Alignment };
};

template<class HashNode, class HashF>
class HashsetCachedNodeEntry {
public:
    SPInt   NextInChain;
    UPInt   HashValue;
    HashNode Value;
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    Entry& E(UPInt index) const
    {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    struct ConstIterator {
        const HashSetBase* pHash;
        SPInt Index;
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetBase* h, SPInt index) : pHash(h), Index(index) {}
        const C* operator->() const { return &pHash->E(Index).Value; }
        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }
        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }
    };
    typedef ConstIterator Iterator;

    Iterator End() { return Iterator(0, 0); }

    template<class K>
    Iterator FindAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

private:
    template<class K>
    SInt64 findIndexCore(const K& key, UPInt hash) const;

    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hash = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hash);
    }
};

namespace GFx {

class MovieDefImpl;

typedef StringLH_HashNode<ResourceHandle, String::NoCaseHashFunctor> ExpNode;
typedef AllocatorLH<ResourceHandle, 2> ExpAlloc;
typedef HashsetCachedNodeEntry<ExpNode, ExpNode::NodeHashF> ExpEntry;
typedef HashSetBase<ExpNode, ExpNode::NodeHashF, ExpNode::NodeAltHashF, ExpAlloc, ExpEntry> ExpHashSet;

struct LoadTaskData {
    char          pad1[0xe4];
    int           LoadState;
    char          pad2[0x148 - 0xe8];
    Lock          ResourceLock;
    char          pad3[0x180 - 0x170];
    ExpHashSet    Exports;

    struct ResourceLocker {
        const LoadTaskData* pLoadData;
        ResourceLocker(const LoadTaskData* ploadData)
        {
            pLoadData = 0;
            if (ploadData->LoadState < 2)
            {
                pLoadData = ploadData;
                const_cast<LoadTaskData*>(pLoadData)->ResourceLock.DoLock();
            }
        }
        ~ResourceLocker()
        {
            if (pLoadData)
                const_cast<LoadTaskData*>(pLoadData)->ResourceLock.Unlock();
        }
    };
};

struct MovieDataDefS {
    char          pad0[0x40];
    LoadTaskData* pData;
};

struct BindTaskData {
    char                pad0[0x18];
    MovieDataDefS*      pDataDef;
    char                pad1[0x30 - 0x20];
    ResourceBinding     ResourceBinding_;
};

class MovieDefImpl : public Resource {
public:
    virtual void* Slot03();
    virtual void* Slot04(); virtual void* Slot05(); virtual void* Slot06(); virtual void* Slot07();
    virtual void* Slot08(); virtual void* Slot09(); virtual void* Slot10(); virtual void* Slot11();
    virtual void* Slot12(); virtual void* Slot13(); virtual void* Slot14(); virtual void* Slot15();
    virtual void* Slot16(); virtual void* Slot17(); virtual void* Slot18(); virtual void* Slot19();
    virtual void* Slot20(); virtual void* Slot21(); virtual void* Slot22(); virtual void* Slot23();
    virtual void* Slot24(); virtual void* Slot25();
    char          pad0[0x38 - 8];
    BindTaskData* pBindData;
    MovieDataDefS* GetDataDef() const { return pBindData->pDataDef; }

    virtual Resource* GetResource(const char* pexportName) const;
};

// src: PC_PDB_2019 0x1421fb2e0
Resource* MovieDefImpl::GetResource(const char* pexportName) const
{
    if (!pexportName)
        return 0;

    String str(pexportName);

    LoadTaskData::ResourceLocker lock(GetDataDef()->pData);

    String::NoCaseKey ikey(str);
    ExpHashSet& exports = GetDataDef()->pData->Exports;
    ExpHashSet::ConstIterator iexport = exports.FindAlt(ikey);
    if (iexport == exports.End())
        return 0;

    Resource* pres = iexport->Second.GetResource(&pBindData->ResourceBinding_);
    return pres;
}

}}
}   // namespace f4m_1421fb2e0

// @f4 0x1421fb410
// Scaleform::GFx::ResourceHandle::GetResourceAndBinding   gfx_resourcehandle.h:339
namespace f4m_1421fb420 {
namespace Scaleform { namespace GFx {
class Resource { public: void AddRef(); void Release(); };
template <class C>
class PtrR {
public:
    PtrR() : pObject(0) {}
    ~PtrR() { if (pObject) pObject->Release(); }
    PtrR& operator=(const PtrR& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
class ResourceBinding;
struct ResourceBindData {
    ResourceBindData() : pBinding(0) {}
    PtrR<Resource> pResource;
    ResourceBinding* pBinding;
};
class ResourceBinding {
public:
    void GetResourceData(ResourceBindData* pdata, unsigned index) const {
        if (Frozen && index < ResourceCount)
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned index) const;
    uint64_t unk00;
    volatile unsigned ResourceCount; // 08
    ResourceBindData* volatile pResources;   // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    volatile bool Frozen;            // 40
};
class ResourceHandle {
public:
    enum HandleType { RH_Pointer, RH_Index };
    Resource* GetResourceAndBinding(ResourceBinding* pbinding, ResourceBinding** presBinding) const;
    HandleType HType;
    union {
        unsigned BindIndex;
        Resource* pResource;
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421fb420
Resource* ResourceHandle::GetResourceAndBinding(ResourceBinding* pbinding, ResourceBinding** presBinding) const {
    if (HType == RH_Pointer) {
        *presBinding = pbinding;
        return pResource;
    }
    ResourceBindData rbd;
    pbinding->GetResourceData(&rbd, BindIndex);
    *presBinding = rbd.pBinding;
    return rbd.pResource.GetPtr();
}
}   // namespace f4m_1421fb420

// @f4 0x1421fb4d0
// Scaleform::GFx::MovieDataDef::LoadTaskData::GetResourceHandle   gfx_moviedef.cpp:829
namespace f4m_1421fb4e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fb4e0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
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
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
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
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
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
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End();   }
    template<class K>
    Iterator FindAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }
    template<class K>
    ConstIterator FindAlt(const K& key) const    { return const_cast<SelfType*>(this)->FindAlt(key); }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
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
public:
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   End() const          { return mHash.End();   }
    ConstIterator   Find(const C& key) const    { return mHash.FindAlt(key);  }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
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
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline ResourceId(const ResourceId &src)               ;
    class HashOp
    {
    public:
        UPInt operator () (const ResourceId& idref)
        {
            return (idref.Id ^ (idref.Id >> (16 - 8)));
        }
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
public:
    void        AddRef();
    void        Release();
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    ResourceHandle& operator = (const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType       = src.HType;
        pResource   = src.pResource;
        return *this;
    }
};
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
    public:
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;
            ResourceLocker(const LoadTaskData* ploadData)
            {
                pLoadData = 0;
                if (ploadData->LoadState < LS_LoadFinished)
                {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };
};
}}
namespace Scaleform { namespace GFx {
bool    MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
{
    ResourceLocker lock(this);
    ResourceHash::ConstIterator ir = Resources.Find(rid);
    if (ir != Resources.End())
    {
        *phandle = ir->Second;
        return 1;
    }
    return 0;
}
}}
}   // namespace f4m_1421fb4e0

// @f4 0x1421fb770
// Scaleform::GFx::MovieDefImpl::BindTaskData::GetShapeMeshProvider   gfx_moviedef.cpp:2214
namespace f4m_1421fb780 {
namespace Scaleform {
namespace Render {

struct ShapeMeshProviderVtbl {
    void (*unused)(void*);
    void (*addRef)(void*);
    void (*release)(void*);
};

struct MeshProvider_KeySupport {
    ShapeMeshProviderVtbl* vtbl;
};

class ShapeMeshProvider {
public:
    char header[0x10];
    MeshProvider_KeySupport refSupport;
    char trailing[0x70];
};

} // namespace Render

template<class T>
class Ptr {
    T* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(T* p) { if (p) p->refSupport.vtbl->addRef(&p->refSupport); pObject = p; }
    Ptr(const Ptr& other) { if (other.pObject) other.pObject->refSupport.vtbl->addRef(&other.pObject->refSupport); pObject = other.pObject; }
    ~Ptr() { if (pObject) pObject->refSupport.vtbl->release(&pObject->refSupport); }
};

struct CriticalSection { char opaque[40]; };

extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection*);

class ScopeLock {
    CriticalSection* section;
public:
    explicit ScopeLock(CriticalSection* p) : section(p) { EnterCriticalSection(p); }
    ~ScopeLock() { LeaveCriticalSection(section); }
};

namespace GFx {

class MovieDefImpl {
public:
    class BindTaskData {
        char beforeLock[0x98];
        CriticalSection importSourceLock;
        char betweenLockAndProviders[0xd8 - 0x98 - sizeof(CriticalSection)];
        unsigned char* nodes;
        char providerTail[0x20];

    public:
        Ptr<Render::ShapeMeshProvider> GetShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv);
    };
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::Render;

struct HashNode {
    char hashPrefix[8];
    ShapeMeshProvider* key;
    char nodeTail[16];
};

extern "C" long long Scaleform_HashSetBase_findIndexAlt(unsigned char** set, ShapeMeshProvider* const& key);

// src: PC_PDB_2019 0x1421fb780
Ptr<Render::ShapeMeshProvider> GFx::MovieDefImpl::BindTaskData::GetShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv)
{
    ScopeLock locker(&importSourceLock);
    long long index = Scaleform_HashSetBase_findIndexAlt(&nodes, defMeshProv);
    HashNode* node = index >= 0 ? &((HashNode*)nodes)[index + 1] : 0;
    Ptr<Render::ShapeMeshProvider>* entry = node ? (Ptr<Render::ShapeMeshProvider>*)&node->key : 0;
    Ptr<Render::ShapeMeshProvider> result = entry ? *entry : Ptr<Render::ShapeMeshProvider>();
    return result;
}
}   // namespace f4m_1421fb780

// @f4 0x1421fc2e0
// Scaleform::GFx::LoadUpdateSync::NotifyLoadFinished   gfx_moviedef.h:347
namespace f4m_1421fc2f0 {

namespace Scaleform
{
class Mutex
{
public:
    void DoLock();
    void Unlock();

    unsigned char m_pad_0000[40];
};

class WaitCondition
{
public:
    void NotifyAll();

    unsigned char m_pad_0000[8];
};

namespace GFx
{
class LoadUpdateSync
{
public:
    void NotifyLoadFinished();

    unsigned char m_pad_0000[16];           // +0x00
    Mutex mMutex;                           // +0x10
    WaitCondition WC;                       // +0x38
    bool LoadFinished;                      // +0x40
};

class MutexLocker
{
public:
    explicit MutexLocker(Mutex& rMutex) : m_rMutex(rMutex) { m_rMutex.DoLock(); }
    ~MutexLocker() { m_rMutex.Unlock(); }

private:
    Mutex& m_rMutex;
};
}
}

// src: PC_PDB_2019 0x1421fc2f0
void Scaleform::GFx::LoadUpdateSync::NotifyLoadFinished()
{
    Scaleform::GFx::MutexLocker kLock(mMutex);

    LoadFinished = true;
    WC.NotifyAll();
}
}   // namespace f4m_1421fc2f0

// @f4 0x1421fdb30
// Scaleform::GFx::MovieDefImpl::BindTaskData::ResolveImportThroughFontLib   gfx_moviedef.cpp:2149
namespace f4m_1421fdb40 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fdb40
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size)                                       { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc((sz)); return p; }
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
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
public:
     void    Release();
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
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc((sz)); return p; }
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    const char* ToCStr() const          { return GetData()->Data; }
};
}
namespace Scaleform {
template<class C>
class IdentityHash
{
};
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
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
        const C*    operator -> () const;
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
        bool    IsEnd() const;
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    U   Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
public:
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   End() const          ;
    ConstIterator   Find(const C& key) const    ;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityLH
    : public HashUncachedLH<C, U, HashF, SID>
{
};
}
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
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
    class HashOp
    {
    };
};
class FileTypeConstants
{
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        AddRef();
    void        Release();
    virtual ResourceKey  GetKey()                        ;
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    ResourceHandle()
    {
        HType       = RH_Pointer;
        pResource   = 0;
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    ResourceHandle& operator = (const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType       = src.HType;
        pResource   = src.pResource;
        return *this;
    }
    inline unsigned     GetBindIndex() const    { ((void)0); return BindIndex; }
};
struct ResourceBindData
{
    Ptr<Resource>       pResource;
    ResourceBinding*    pBinding;
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
public:
    void            SetBindData(unsigned index, const ResourceBindData &bd);
};
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
class FontCacheHandleRef
{
    friend class FontCacheHandleManager;
    friend class FontCacheHandle;
    AtomicPtr<FontCacheHandleManager> pManager;
    FontCacheHandle* pFontHandle;
};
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
    void        SetNotResolvedFlag()        { Flags |= FF_NotResolved; }
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
    SInt16   LowerCaseTop, UpperCaseTop;
    FontCacheHandleRef  hRef;
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase;
using Render::Font;
class TextureGlyphData : public RefCountBaseNTS<TextureGlyphData, StatMD_Fonts_Mem>
{
};
class FontData : public Font
{
public:
    FontData(const char* name, unsigned fontFlags);
private:
    char*                   Name;
    Ptr<TextureGlyphData>   pTGData;
    ArrayLH<Ptr<ShapeDataBase>, StatMD_Fonts_Mem> Glyphs;
    typedef HashIdentityLH<UInt16, UInt16, StatMD_Fonts_Mem> CodeTableType;
    CodeTableType CodeTable;
    struct AdvanceEntry
    {
    };
    ArrayLH<AdvanceEntry, StatMD_Fonts_Mem>          AdvanceTable;
    struct KerningPair
    {
    };
    HashLH<KerningPair, float, FixedSizeHash<KerningPair>, StatMD_Fonts_Mem>  KerningPairs;
};
class FontResource : public Resource
{
public:
    FontResource(Font *pfont, ResourceBinding* pbinding);
private:
    Ptr<Font>               pFont;
    ResourceBinding*        pBinding;
    ResourceKey             FontKey;
    SInt16 LowerCaseTop;
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
public:
    struct Symbol
    {
        String   SymbolName;
        int      CharacterId;
    };
    ArrayLH<Symbol> Imports;
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        ResourceHash        Resources;
    public:
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
        struct ResourceLocker
        {
            ResourceLocker(const LoadTaskData* ploadData);
        };
    };
    Ptr<LoadTaskData>  pData;
    bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
    {
        return pData->GetResourceHandle(phandle, rid);
    }
};
class MovieDefImpl : public MovieDef
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
        bool                ResolveImportThroughFontLib(ImportData* pimport);
        bool                SetResourceBindData(ResourceId rid, ResourceBindData& bindData,
                                                const char* pimportSymbolName);
    };
};
}}
namespace Scaleform { namespace GFx {
// @f4-second-body 0x1421fb4e0
bool    MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
{
    ResourceLocker lock(this);
    ResourceHash::ConstIterator ir = Resources.Find(rid);
    if (ir != Resources.End())
    {
        *phandle = ir->Second;
        return 1;
    }
    return 0;
}
bool    MovieDefImpl::BindTaskData::ResolveImportThroughFontLib(ImportData* pimport)
{
    for (unsigned i=0; i< pimport->Imports.GetSize(); i++)
    {
        ImportData::Symbol &symbol = pimport->Imports[i];
        ResourceBindData bindData;
        bindData.pBinding = &ResourceBinding;
        Ptr<Font> font = *new FontData(symbol.SymbolName.ToCStr(), 0);
        font->SetNotResolvedFlag();
        bindData.pResource= *new FontResource(font, &ResourceBinding);
        SetResourceBindData(ResourceId(symbol.CharacterId), bindData,
                                          symbol.SymbolName.ToCStr());
    }
    Lock::Locker loc(&ImportSourceLock);
    ImportSourceMovies.PushBack(0);
    return true;
}
// @f4-second-body 0x1421fe4a0
bool    MovieDefImpl::BindTaskData::SetResourceBindData(
                    ResourceId rid, ResourceBindData& bindData,
                    const char* pimportSymbolName)
{
    ResourceHandle rh;
    if (GetDataDef()->GetResourceHandle(&rh, rid))
    {
        ResourceBinding.SetBindData(rh.GetBindIndex(), bindData);
        return true;
    }
    (pimportSymbolName);
    return false;
}
}}
}   // namespace f4m_1421fdb40

// @f4 0x1421fe1a0
// Scaleform::GFx::MovieDataDef::LoadTaskData::SetLoadingInitActionFrame   gfx_moviedef.cpp:889
namespace f4m_1421fe1b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe1b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* GetPtr() const               { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
public:
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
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
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    class HashOp
    {
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
public:
    struct Frame
    {
        ExecuteTag**    pTagPtrList;
        unsigned        TagCount;
        Frame& operator = (const Frame &src)
        { pTagPtrList = src.pTagPtrList; TagCount = src.TagCount; return *this; }
    };
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
public:
    inline void LogError(const char* fmt, ...);
    static Log*     Scaleform_Log_GetGlobalLog();
};
}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
};
}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
protected:
    StateType       SType;
};
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
class LogState : public State, public LogBase<LogState>
{
    Ptr<Log> pLog;
public:
    Log*    GetLog() const          { return pLog ? pLog.GetPtr() : Log::Scaleform_Log_GetGlobalLog(); }
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
        HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> >    InvExports;
        mutable Lock        PlaylistLock;
        ArrayLH<Frame>      Playlist;
        ArrayLH<Frame>      InitActionList;
        int                 InitActionsCnt;
    public:
        virtual void        SetLoadingInitActionFrame(const Frame& frame, LogState *plog);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
void    MovieDataDef::LoadTaskData::SetLoadingInitActionFrame(const Frame& frame, LogState *plog)
{
    Lock::Locker lock(&PlaylistLock);
    if (InitActionList.GetSize() <= LoadingFrame)
    {
        if (plog && plog->GetLog())
            plog->GetLog()->LogError("Invalid SWF file: failed to load init action frame #%d since total frames counter is %d",
            int(LoadingFrame + 1), int(InitActionList.GetSize()));
        return;
    }
    InitActionList[LoadingFrame] = frame;
    ++InitActionsCnt;
}
}}
}   // namespace f4m_1421fe1b0

// @f4 0x1421fe270
// Scaleform::GFx::MovieDataDef::LoadTaskData::SetLoadingPlaylistFrame   gfx_moviedef.cpp:874
namespace f4m_1421fe280 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe280
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* GetPtr() const               { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
public:
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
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
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    class HashOp
    {
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
public:
    struct Frame
    {
        ExecuteTag**    pTagPtrList;
        unsigned        TagCount;
        Frame& operator = (const Frame &src)
        { pTagPtrList = src.pTagPtrList; TagCount = src.TagCount; return *this; }
    };
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
public:
    inline void LogError(const char* fmt, ...);
    static Log*     Scaleform_Log_GetGlobalLog();
};
}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
};
}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
protected:
    StateType       SType;
};
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
class LogState : public State, public LogBase<LogState>
{
    Ptr<Log> pLog;
public:
    Log*    GetLog() const          { return pLog ? pLog.GetPtr() : Log::Scaleform_Log_GetGlobalLog(); }
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
        HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> >    InvExports;
        mutable Lock        PlaylistLock;
        ArrayLH<Frame>      Playlist;
    public:
        virtual void        SetLoadingPlaylistFrame(const Frame& frame, LogState *plog);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
void    MovieDataDef::LoadTaskData::SetLoadingPlaylistFrame(const Frame& frame, LogState *plog)
{
    Lock::Locker lock(&PlaylistLock);
    if (Playlist.GetSize() <= LoadingFrame)
    {
        if (plog && plog->GetLog())
            plog->GetLog()->LogError("Invalid SWF file: failed to load frame #%d since total frames counter is %d",
                int(LoadingFrame + 1), int(Playlist.GetSize()));
        return;
    }
    Playlist[LoadingFrame] = frame;
}
}}
}   // namespace f4m_1421fe280

// @f4 0x1421fe490
// Scaleform::GFx::MovieDefImpl::BindTaskData::SetResourceBindData   gfx_moviedef.cpp:2178
namespace f4m_1421fe4a0 {
namespace Scaleform { namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceId {
public:
    ResourceId(const ResourceId& o) : Id(o.Id) {}
    uint32_t Id;
};
struct ResourceBindData;
class ResourceHandle {
public:
    enum HandleType { RH_Pointer = 0, RH_Index = 1 };
    ResourceHandle() : HType(RH_Pointer), pResource(0) {}
    ~ResourceHandle() {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
    unsigned GetBindIndex() const { return BindIndex; }
    HandleType HType;
    union {
        Resource* pResource;
        unsigned BindIndex;
    };
};
class ResourceBinding {
public:
    void SetBindData(unsigned index, const ResourceBindData& bindData);
};
class MovieDataDef {
public:
    class LoadTaskData;
    LoadTaskData* GetLoadTaskData() const { return pData; }
    class LoadTaskData {
    public:
        bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    LoadTaskData* pData;   // 40
};
class MovieDefImpl {
public:
    class BindTaskData {
    public:
        bool SetResourceBindData(ResourceId rid, ResourceBindData& bindData, const char* pimportSymbolName);
        MovieDataDef* GetDataDef() const { return pDataDef; }
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        MovieDataDef* pDataDef;          // 18
        uint64_t unk20;
        uint64_t unk28;
        ResourceBinding ResourceBinding;  // 30
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421fe4a0
bool MovieDefImpl::BindTaskData::SetResourceBindData(ResourceId rid, ResourceBindData& bindData, const char*) {
    ResourceHandle rh;
    if (GetDataDef()->GetLoadTaskData()->GetResourceHandle(&rh, rid)) {
        ResourceBinding.SetBindData(rh.GetBindIndex(), bindData);
        return true;
    }
    return false;
}
}   // namespace f4m_1421fe4a0

// @f4 0x1421fe550
// Scaleform::GFx::MovieDataDef::TranslateFrameString   gfx_moviedef.cpp:196
namespace f4m_1421fe560 {
// src: PC_PDB_2019 0x1421fe560 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments, virtual slots)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (members, HeapType, constructor, destructor, GetData, NoCaseHashFunctor)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Memory::Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor;

        String(const char* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    // src: PDB 1.10.155 (template arguments, NodeHashF)
    template <class Value, class Hasher>
    struct StringLH_HashNode
    {
        struct NodeHashF;
    };

    template <class Value, class Hasher>
    class HashsetCachedNodeEntry;

    // src: PDB 1.10.155 (template arguments, GetCaseInsensitive)
    template <class Value, int Id, class Hasher, class Node, class Entry>
    class StringHashLH
    {
    public:
        bool GetCaseInsensitive(const String& key, Value* value) const;
    };

    double SFstrtod(const char* str, char** tailPtr);

    namespace GFx
    {
        // src: PDB 1.10.155 (TranslateFrameString)
        class MovieDataDef
        {
        public:
            typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> LabelNode;
            typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, LabelNode,
                                 HashsetCachedNodeEntry<LabelNode, LabelNode::NodeHashF> >
                LabelHash;

            static bool TranslateFrameString(const LabelHash& namedFrames, const char* label,
                                             unsigned int* frameNumber, bool translateNumbers);
        };

        // a label made only of digits, signs before the first digit, spaces and tabs is a 1-based frame number
        // (when numbers are translated); anything else is looked up by name, ignoring case
        bool MovieDataDef::TranslateFrameString(const LabelHash& namedFrames, const char* label,
                                                unsigned int* frameNumber, bool translateNumbers)
        {
            if (!label || !label[0])
            {
                return false;
            }

            if (translateNumbers)
            {
                bool sawDigit = false;
                for (int pos = 0; label[pos] != 0; pos++)
                {
                    unsigned char c = label[pos];
                    if (c >= '0' && c <= '9')
                    {
                        sawDigit = true;
                        continue;
                    }
                    if ((c == '+' || c == '-') && !sawDigit)
                    {
                        continue;
                    }
                    if (c == ' ' || c == '\t')
                    {
                        continue;
                    }
                    goto by_name;
                }

                {
                    char* tail = 0;
                    unsigned int number = (unsigned int)SFstrtod(label, &tail);
                    if (tail == label || *tail != 0)
                    {
                        return false;
                    }
                    *frameNumber = number - 1;
                    return true;
                }
            }

        by_name:
            return namedFrames.GetCaseInsensitive(String(label), frameNumber);
        }
    }
}
}   // namespace f4m_1421fe560

// @f4 0x1421fe8d0
// Scaleform::GFx::MovieDefImpl::VisitImportedMovies   gfx_moviedef.cpp:2486
namespace f4m_1421fe8e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe8e0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    inline static O_T   Load_Acquire(const O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     Load_Acquire(const C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline operator T* () const        { return this->Load_Acquire(); }
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
struct AllocInfo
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift   = (sizeof(UPInt)*8 - 1)
    };
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        static UPInt GetLengthFlagBit()     { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt       GetSize() const         { return Size & ~GetLengthFlagBit() ; }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    const char* ToCStr() const          { return GetData()->Data; }
    UPInt       GetSize() const         { return GetData()->GetSize() ; }
    static int __stdcall   CompareNoCase(const char* a, const char* b);
    static UPInt __stdcall BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    struct NoCaseKey
    {
        const String* pStr;
        NoCaseKey(const String &str) : pStr(&str){}
    };
    bool    operator == (const NoCaseKey& strKey) const
    {
        return (CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0);
    }
    struct NoCaseHashFunctor
    {
        UPInt  operator()(const NoCaseKey& data) const
        {
            UPInt  size = data.pStr->GetSize();
            return String::BernsteinHashFunctionCIS((const char*)data.pStr->ToCStr(), size);
        }
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    HashSetBase() : pTable(0)                       {   }
    ~HashSetBase();
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    void CheckExpand(void* pmemAddr);
    struct ConstIterator
    {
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
        C&  operator*() const
        {
            return const_cast<SelfType*>(ConstIterator::pHash)->E(ConstIterator::Index).Value;
        }
        C*  operator->() const
        {
            return &(operator*());
        }
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator        End()           { return Iterator(0, 0); }
    template<class K>
    Iterator FindAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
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
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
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
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    HashsetCachedNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
    void    SetCachedHash(UPInt hashValue)        ;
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
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
    typedef typename Container::Iterator        Iterator;
    inline Iterator        End()                { return mHash.End(); }
    template<class K>
    Iterator        FindAlt(const K& key)       { return mHash.FindAlt(key);  }
};
}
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
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    virtual ~Resource();
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
struct ResourceBindData
{
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
};
}}
namespace Scaleform {
template<class U, class Allocator = AllocatorGH<U> >
class StringHash : public Hash<String, U, String::NoCaseHashFunctor, Allocator>
{
public:
    typedef Hash<String, U, String::NoCaseHashFunctor, Allocator>    BaseType;
public:
    typedef typename BaseType::Iterator base_iterator;
    base_iterator    FindCaseInsensitive(const String& key)
    {
        String::NoCaseKey ikey(key);
        return BaseType::FindAlt(ikey);
    }
    void    SetCaseInsensitive(const String& key, const U& value)
    {
        base_iterator it = FindCaseInsensitive(key);
        if (it != BaseType::End())
        {
            it->Second = value;
        }
        else
        {
            BaseType::Add(key, value);
        }
    }
};
}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class StateBag : public FileTypeConstants
{
public:
    virtual State*      GetStateAddRef(State::StateType state) const;
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
public:
    struct ImportVisitor
    {
        virtual ~ImportVisitor () ;
        virtual void    Visit(MovieDef* pparentDef, MovieDef* pimportDef,
                              const char* pimportedMovieFilename) = 0;
    };
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
public:
    struct Symbol
    {
    };
    ArrayLH<Symbol> Imports;
    StringLH        SourceUrl;
    unsigned        Frame;
    unsigned        ImportIndex;
    AtomicPtr<ImportData> pNext;
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
    public:
        ImportData*         GetFirstImport() const          { return BindData.pImports; }
    };
    Ptr<LoadTaskData>  pData;
    ImportData*         GetFirstImport() const   { return pData->GetFirstImport(); }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    virtual void            VisitImportedMovies(ImportVisitor* visitor);
};
}}
namespace Scaleform { namespace GFx {
void    MovieDefImpl::VisitImportedMovies(MovieDefImpl::ImportVisitor* visitor)
{
    ImportData* pimportData = GetDataDef()->GetFirstImport();
    if (pimportData)
    {
        StringHash<bool>        visited;
        while (pimportData)
        {
            MovieDefImpl* pindexedMovie = 0;
            {
                Lock::Locker loc(&pBindData->ImportSourceLock);
                if (pimportData->ImportIndex >= pBindData->ImportSourceMovies.GetSize())
                {
                    break;
                }
                pindexedMovie = pBindData->ImportSourceMovies[pimportData->ImportIndex];
            }
            if (visited.FindCaseInsensitive(pimportData->SourceUrl) == visited.End())
            {
                if (pindexedMovie)
                    visitor->Visit(this, pindexedMovie,
                                         pimportData->SourceUrl.ToCStr());
                visited.SetCaseInsensitive(pimportData->SourceUrl, true);
            }
            pimportData = pimportData->pNext;
        }
    }
}
}}
}   // namespace f4m_1421fe8e0

// @f4 0x1421feb80
// Scaleform::GFx::MovieDefImpl::VisitResources   gfx_moviedef.cpp:2533
namespace f4m_1421feb90 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421feb90
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    AllocInfo(unsigned statId, const char*, unsigned) ;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                ;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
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
public:
    enum { StatId = SID };
    static void*   Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
    static void*   Realloc(void *p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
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
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    const char* ToCStr() const          { return GetData()->Data; }
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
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
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    bool    IsEmpty() const             { return NextInChain == -2;  }
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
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
public:
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    typedef typename Container::Iterator        Iterator;
    inline Iterator        Begin()              { return mHash.Begin(); }
    inline Iterator        End()                { return mHash.End(); }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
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
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceReport;
class ResourceId
{
    UInt32    Id;
public:
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
    class HashOp
    {
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        AddRef();
    void        Release();
    virtual ~Resource();
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x0080,
        RT_None             = 0,
        RT_Image,
        RT_Font,
        RT_MovieDef,
        RT_SoundSample,
        RT_MovieDataDef     = RT_CharacterDef_Bit | 0,
        RT_ButtonDef,
        RT_TextDef,
        RT_EditTextDef,
        RT_SpriteDef,
        RT_ShapeDef,
        RT_VideoDef,
        RT_TypeCode_Mask    = 0xFF00,
        RT_TypeCode_Shift   = 8
    };
    enum ResourceUse
    {
        Use_None        = 0,
        Use_Bitmap      = 1,
        Use_Gradient    = 2,
        Use_FontTexture = 3,
        Use_SoundSample = 4,
        Use_TypeCode_Mask = 0xFF
    };
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    virtual ResourceReport* GetResourceReport()          ;
    inline ResourceType    GetResourceType() const
    {
        return (ResourceType)
            ((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
    inline ResourceUse    GetResourceUse() const
    {
        return (ResourceUse) (GetResourceTypeCode() & Use_TypeCode_Mask);
    }
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    inline bool         Equals(const ResourceHandle &other) const
    {
        return (HType == other.HType) && (pResource == other.pResource);
    }
    inline Resource*    GetResource(const ResourceBinding* pbindings) const;
};
struct ResourceBindData
{
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    unsigned               ResourceCount;
    ResourceBindData* pResources;
    mutable Lock                    ResourceLock;
    bool                   Frozen;
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH   First;
    U          Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
public:
    typedef typename Container::Iterator        Iterator;
    inline Iterator        Begin()              { return mHash.Begin(); }
    inline Iterator        End()                { return mHash.End(); }
};
}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  MemoryParams;
class   MemoryContext;
class   ImportVisitor;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class ActionControl : public State
{
};
class UserEventHandler : public State
{
public:
    virtual void HandleEvent(class Movie* pmovie, const class Event& event) = 0;
};
class StateBag : public FileTypeConstants
{
public:
    virtual State*      GetStateAddRef(State::StateType state) const;
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
public:
    virtual unsigned    GetVersion() const = 0;
    virtual unsigned    GetLoadingFrame() const = 0;
    virtual float       GetWidth() const = 0;
    virtual float       GetHeight() const = 0;
    virtual unsigned    GetFrameCount() const = 0;
    virtual float       GetFrameRate() const = 0;
    virtual RectF       GetFrameRect() const = 0;
    virtual unsigned    GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void        WaitForLoadFinish(bool cancel = false) const = 0;
    virtual void        WaitForFrame(unsigned frame) const = 0;
    virtual unsigned    GetFileAttributesA() const = 0;
    virtual unsigned    GetMetadata(char *pbuff, unsigned buffSize) const = 0;
    virtual MemoryHeap* GetLoadDataHeap() const = 0;
    virtual MemoryHeap* GetBindDataHeap() const = 0;
    virtual MemoryHeap* GetImageHeap() const = 0;
    virtual Resource* GetMovieDataResource() const = 0;
    virtual const ExporterInfo*  GetExporterInfo() const  = 0;
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
    virtual Movie*   CreateInstance(const MemoryParams& memParams, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0)  = 0;
    virtual Movie*   CreateInstance(MemoryContext* memContext, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0) = 0;
    struct ResourceVisitor : public FileTypeConstants
    {
        virtual ~ResourceVisitor () ;
        virtual void    Visit(MovieDef* pmovieDef, Resource* presource,
                              ResourceId rid, const char* pexportName) = 0;
    };
    enum VisitResourceMask
    {
        ResVisit_NestedMovies   = 0x8000,
        ResVisit_Fonts          = 0x01,
        ResVisit_Bitmaps        = 0x02,
        ResVisit_GradientImages = 0x04,
        ResVisit_EditTextFields = 0x08,
        ResVisit_Sounds         = 0x10,
        ResVisit_Sprite         = 0x20,
        ResVisit_AllLocalImages = (ResVisit_Bitmaps | ResVisit_GradientImages),
        ResVisit_AllImages      = (ResVisit_Bitmaps | ResVisit_GradientImages | ResVisit_NestedMovies)
    };
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDefImpl;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
    public:
        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;
            ResourceLocker(const LoadTaskData* ploadData)
            {
                pLoadData = 0;
                if (ploadData->LoadState < LS_LoadFinished)
                {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };
    Ptr<LoadTaskData>  pData;
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
        ArrayLH<Ptr<MovieDefImpl>, StatMD_Other_Mem>    ImportSourceMovies;
        Lock                                            ImportSourceLock;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    virtual void            VisitImportedMovies(ImportVisitor* visitor);
    virtual void            VisitResources(ResourceVisitor* pvisitor, unsigned visitMask = ResVisit_AllImages);
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
void MovieDefImpl::VisitResources(ResourceVisitor* pvisitor, unsigned visitMask)
{
    if (visitMask & (MovieDef::ResVisit_AllImages |
                     MovieDef::ResVisit_Fonts |
                     MovieDef::ResVisit_EditTextFields |
                     MovieDef::ResVisit_Sounds |
                     MovieDef::ResVisit_Sprite ) )
    {
        MovieDataDef::LoadTaskData::ResourceLocker lock( GetDataDef()->pData );
        MovieDataDef::ResourceHash& resources            = GetDataDef()->pData->Resources;
        MovieDataDef::ResourceHash::ConstIterator  ihash = resources.Begin();
        for(; ihash != resources.End(); ++ihash)
        {
            Resource *pres          = ihash->Second.GetResource(&pBindData->ResourceBinding);
            bool         resourceMatch = 0;
            if (pres)
            {
                Resource::ResourceUse use = pres->GetResourceUse();
                switch(pres->GetResourceType())
                {
                case Resource::RT_Image:
                    {
                        if (use == Resource::Use_Bitmap)
                        {
                            if (visitMask & MovieDef::ResVisit_Bitmaps)
                                resourceMatch = 1;
                        }
                        else if (use == Resource::Use_Gradient)
                        {
                            if (visitMask & MovieDef::ResVisit_GradientImages)
                                resourceMatch = 1;
                        }
                    }
                    break;
                case Resource::RT_Font:
                    if (visitMask & MovieDef::ResVisit_Fonts)
                        resourceMatch = 1;
                    break;
                case Resource::RT_EditTextDef:
                    if (visitMask & MovieDef::ResVisit_EditTextFields)
                        resourceMatch = 1;
                    break;
                case Resource::RT_SoundSample:
                    if (visitMask & MovieDef::ResVisit_Sounds)
                        resourceMatch = 1;
                    break;
                case Resource::RT_SpriteDef:
                    if (visitMask & MovieDef::ResVisit_Sprite)
                        resourceMatch = 1;
                    break;
                default: break;
                }
            }
            if (resourceMatch)
            {
                const char* pexportName = 0;
                StringHashLH<ResourceHandle> &exports = GetDataDef()->pData->Exports;
                StringHashLH<ResourceHandle>::Iterator iexport = exports.Begin();
                while (iexport != exports.End())
                {
                    if (iexport->Second.Equals(ihash->Second))
                    {
                        pexportName = iexport->First.ToCStr();
                        break;
                    }
                    ++iexport;
                }
                pvisitor->Visit(this, pres, ihash->First, pexportName);
            }
        }
    }
    if (visitMask & MovieDef::ResVisit_NestedMovies)
    {
        Array<Ptr<MovieDefImpl>, StatMD_Other_Mem> importsCopy;
        {
            Lock::Locker loc(&pBindData->ImportSourceLock);
            importsCopy.Reserve(pBindData->ImportSourceMovies.GetSize());
            for (UPInt i = 0; i< pBindData->ImportSourceMovies.GetSize(); i++)
                importsCopy.PushBack(pBindData->ImportSourceMovies[i]);
        }
        for(UPInt i = 0, n = importsCopy.GetSize(); i < n; ++i)
        {
            if (importsCopy[i])
                importsCopy[i]->VisitResources(pvisitor, visitMask);
        }
    }
}
}}
}   // namespace f4m_1421feb90

// @f4 0x1421fefd0
// Scaleform::GFx::MovieDefImpl::BindTaskData::WaitForBindStateFlags   gfx_moviedef.cpp:1946
namespace f4m_1421fefe0 {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();
    char data[0x28];

    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

class WaitCondition
{
public:
    bool Wait(Mutex* pmutex, unsigned delay);
    char data[8];
};

namespace GFx {

class LoadUpdateSync
{
public:
    char pad[0x10];
    Mutex mutex;
    WaitCondition cond;
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        bool WaitForBindStateFlags(unsigned int flags);

        char pad[0xE0];
        volatile unsigned int BindState;
        LoadUpdateSync* pBindUpdate;
    };
};

// src: PC_PDB_2019 0x1421fefe0
bool MovieDefImpl::BindTaskData::WaitForBindStateFlags(unsigned int flags)
{
    LoadUpdateSync* sync = pBindUpdate;
    if (sync)
    {
        Mutex::Locker lock(&sync->mutex);
        while ((int)(BindState & 0xF) < 3 && !(BindState & flags))
            pBindUpdate->cond.Wait(&pBindUpdate->mutex, 0xFFFFFFFF);
    }
    return (BindState & flags) != 0;
}

}
}
}   // namespace f4m_1421fefe0

// @f4 0x1421ff060
// Scaleform::GFx::MovieDataDef::LoadTaskData::WaitForFrame   gfx_moviedef.cpp:772
namespace f4m_1421ff070 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::WaitForFrame
// src: PC_PDB_2019 0x1421ff070
namespace Scaleform {

void Scaleform_Mutex_DoLock(void* pmutex);
void Scaleform_Mutex_Unlock(void* pmutex);
void Scaleform_WaitCondition_Wait(void* pcond, void* pmutex, unsigned timeout);

class Mutex
{
public:
    char Data[40];
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { Scaleform_Mutex_DoLock(pMutex); }
        ~Locker() { Scaleform_Mutex_Unlock(pMutex); }
    };
};

namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class LoadUpdateSync
{
public:
    Mutex& GetMutex() { return mMutex; }
    void WaitForNotify() { Scaleform_WaitCondition_Wait(&WC, &mMutex, (unsigned)-1); }

private:
    char   pad0[16];
    Mutex  mMutex;
    char   WC[8];
    bool   LoadFinished;
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskData
    {
    public:
        void WaitForFrame(unsigned frame);
    private:
        char                    pad0[228];
        MovieLoadState          LoadState;
        unsigned                LoadingFrame;
        char                    pad1[8];
        Ptr<LoadUpdateSync>     pFrameUpdate;
    };
};

void MovieDataDef::LoadTaskData::WaitForFrame(unsigned frame)
{
    if (LoadState <= LS_LoadingFrames && LoadingFrame <= frame)
    {
        Mutex::Locker lock(&pFrameUpdate->GetMutex());
        while (LoadState <= LS_LoadingFrames && LoadingFrame <= frame)
            pFrameUpdate->WaitForNotify();
    }
}

}
}
}   // namespace f4m_1421ff070

// @f4 0x1421ff120
// Scaleform::GFx::MovieDataDef::LoadTaskData::WaitForLoadFinish   gfx_moviedef.cpp:759
namespace f4m_1421ff130 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::WaitForLoadFinish
// src: PC_PDB_2019 0x1421ff130
namespace Scaleform {

void Scaleform_Mutex_DoLock(void* pmutex);
void Scaleform_Mutex_Unlock(void* pmutex);
void Scaleform_WaitCondition_Wait(void* pcond, void* pmutex, unsigned timeout);

class Mutex
{
public:
    char Data[40];
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { Scaleform_Mutex_DoLock(pMutex); }
        ~Locker() { Scaleform_Mutex_Unlock(pMutex); }
    };
};

namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class LoadUpdateSync
{
public:
    void WaitForLoadFinished()
    {
        Mutex::Locker lock(&mMutex);
        while (!IsLoadFinished())
            WaitForNotify();
    }
private:
    bool IsLoadFinished() const { return LoadFinished; }
    void WaitForNotify() { Scaleform_WaitCondition_Wait(&WC, &mMutex, (unsigned)-1); }

    char   pad0[16];
    Mutex  mMutex;
    char   WC[8];
    bool   LoadFinished;
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskData
    {
    public:
        void WaitForLoadFinish();
    private:
        char                    pad0[228];
        MovieLoadState          LoadState;
        char                    pad1[16];
        Ptr<LoadUpdateSync>     pFrameUpdate;
    };
};

void MovieDataDef::LoadTaskData::WaitForLoadFinish()
{
    if (LoadState <= LS_LoadingFrames)
    {
        pFrameUpdate->WaitForLoadFinished();
    }
}

}
}
}   // namespace f4m_1421ff130

// @f4 0x1421ff1c0
// Scaleform::GFx::MovieDefImpl::WaitForLoadFinish   gfx_moviedef.h:1468
namespace f4m_1421ff1d0 {
// src: PC_PDB_2019 0x1421ff1d0
namespace Scaleform {

class Mutex
{
public:
    char pad[0x28];
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

class WaitCondition
{
public:
    void* pad;
    bool Wait(Mutex* pmutex, unsigned int delay = 0xFFFFFFFF);
};

namespace GFx {

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        char pad[0xe4];
        int LoadState;
        int pad2;
        bool LoadingCanceled;
        void WaitForLoadFinish();
    };
    char pad[0x40];
    LoadTaskData* pData;
};

struct BindWait_1421ff1d0
{
    char pad[0x10];
    Mutex BindingFrameLock;
    WaitCondition BindingFrameCond;
    bool BindingFinished;
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        char pad[0x18];
        MovieDataDef* pDataDef;
        char pad2[0xc8];
        BindWait_1421ff1d0* pWait;
    };
    void* vtbl;
    char pad[0x30];
    BindTaskData* pBindData;

    void WaitForLoadFinish(bool cancel) const;
};

void MovieDefImpl::WaitForLoadFinish(bool cancel) const
{
    MovieDataDef* pdataDef = pBindData->pDataDef;
    if (cancel)
    {
        MovieDataDef::LoadTaskData* pld = pdataDef->pData;
        if (pld->LoadState <= 1)
            pld->LoadingCanceled = true;
    }
    pdataDef->pData->WaitForLoadFinish();
    BindWait_1421ff1d0* pw = pBindData->pWait;
    Mutex::Locker lock(&pw->BindingFrameLock);
    while (!pw->BindingFinished)
        pw->BindingFrameCond.Wait(&pw->BindingFrameLock);
}

}
}
}   // namespace f4m_1421ff1d0

// @f4 0x1421ff250
// Scaleform::GFx::LoadUpdateSync::WaitForLoadFinished   gfx_moviedef.h:356
namespace f4m_1421ff260 {
namespace Scaleform
{
class Mutex
{
public:
    void DoLock();
    void Unlock();

    unsigned char m_pad_0000[40];
};

class WaitCondition
{
public:
    bool Wait(Mutex* pMutex, unsigned int timeout);

    unsigned char m_pad_0000[8];
};

namespace GFx
{
class LoadUpdateSync
{
public:
    void WaitForLoadFinished();

    unsigned char m_pad_0000[16];           // +0x00
    Mutex mMutex;                           // +0x10
    WaitCondition WC;                       // +0x38
    bool LoadFinished;                      // +0x40
};

class MutexLocker
{
public:
    explicit MutexLocker(Mutex& rMutex) : m_rMutex(rMutex) { m_rMutex.DoLock(); }
    ~MutexLocker() { m_rMutex.Unlock(); }

private:
    Mutex& m_rMutex;
};
}
}

// src: PC_PDB_2019 0x1421ff260
void Scaleform::GFx::LoadUpdateSync::WaitForLoadFinished()
{
    Scaleform::GFx::MutexLocker kLock(mMutex);

    while (!LoadFinished)
        WC.Wait(&mMutex, 0xFFFFFFFFu);
}
}   // namespace f4m_1421ff260

// @f4 0x1421ffa40
// Scaleform::HashSetBase<Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::NoCaseHashFunctor>,Scaleform::StringLH_HashNode<Scaleform::GFx::ResourceHandle,Scaleform::String::   sf_hash.h:829
namespace f4m_1421ffa50 {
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

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ffa50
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
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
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
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421ffa50
