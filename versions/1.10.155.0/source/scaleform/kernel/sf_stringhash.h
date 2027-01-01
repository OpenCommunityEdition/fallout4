#pragma once
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_hash.h"

namespace Scaleform {

// A map from strings in the global heap. Find and Get compare the case, but all strings that differ only in it have one hash.
template <class U, class Allocator = AllocatorGH<U> >
class StringHash : public Hash<String, U, String::NoCaseHashFunctor, Allocator> {
public:
    typedef U ValueType;
    typedef StringHash<U, Allocator> SelfType;
    typedef Hash<String, U, String::NoCaseHashFunctor, Allocator> BaseType;
    typedef typename BaseType::Iterator base_iterator;

    void operator=(const SelfType &src) { BaseType::operator=(src); }

    bool GetCaseInsensitive(const String &key, U *pvalue) const {
        String::NoCaseKey ikey(key);
        return BaseType::GetAlt(ikey, pvalue);
    }
    const U *GetCaseInsensitive(const String &key) const {
        String::NoCaseKey ikey(key);
        return BaseType::GetAlt(ikey);
    }
    U *GetCaseInsensitive(const String &key) {
        String::NoCaseKey ikey(key);
        return BaseType::GetAlt(ikey);
    }

    base_iterator FindCaseInsensitive(const String &key) {
        String::NoCaseKey ikey(key);
        return BaseType::FindAlt(ikey);
    }

    // Keeps the spelling of a key that exists.
    void SetCaseInsensitive(const String &key, const U &value) {
        base_iterator it = FindCaseInsensitive(key);
        if (it != BaseType::End())
            it->Second = value;
        else
            BaseType::Add(key, value);
    }
};

// A node whose key is in the heap of the table.
template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;

    struct NodeRef {
        const String *pFirst;
        const U *pSecond;

        NodeRef(const String &f, const U &s) : pFirst(&f), pSecond(&s) { }
        NodeRef(const NodeRef &src) : pFirst(src.pFirst), pSecond(src.pSecond) { }

        inline UPInt GetHash() const { return HashF()(*pFirst); }
        operator const String &() const { return *pFirst; }
    };

    StringLH_HashNode(const StringLH_HashNode &src) : First(src.First), Second(src.Second) { }
    StringLH_HashNode(const NodeRef &src) : First(*src.pFirst), Second(*src.pSecond) { }
    void operator=(const NodeRef &src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    template <class K>
    bool operator==(const K &src) const {
        return First == src;
    }

    template <class K>
    static UPInt CalcHash(const K &data) {
        return HashF()(data);
    }
    inline UPInt GetHash() const { return HashF()(First); }

    struct NodeHashF {
        template <class K>
        UPInt operator()(const K &data) const {
            return data.GetHash();
        }
    };
    struct NodeAltHashF {
        template <class K>
        UPInt operator()(const K &data) const {
            return StringLH_HashNode<U, HashF>::CalcHash(data);
        }
    };
};

// A map from strings in the heap that holds the map.
template <class U, int SID = 2, class HashF = String::NoCaseHashFunctor, class HashNode = StringLH_HashNode<U, HashF>,
          class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH {
public:
    SF_MEMORY_REDEFINE_NEW(StringHashLH, SID)

    typedef AllocatorLH<U, SID> Allocator;
    typedef U ValueType;
    typedef StringHashLH<U, SID, HashF, HashNode, Entry> SelfType;
    typedef typename HashNode::NodeHashF HashNodeF;
    typedef HashSet<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, Allocator, Entry> Container;

    Container mHash;

    StringHashLH() { }
    StringHashLH(int sizeHint) : mHash(sizeHint) { }
    StringHashLH(const SelfType &src) : mHash(src.mHash) { }
    ~StringHashLH() { }

    void operator=(const SelfType &src) { mHash = src.mHash; }

    inline void Clear() { mHash.Clear(); }
    inline bool IsEmpty() const { return mHash.IsEmpty(); }

    inline void Set(const String &key, const U &value) {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
    inline void Add(const String &key, const U &value) {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }

    inline void Remove(const String &key) { mHash.RemoveAlt(key); }
    template <class K>
    inline void RemoveAlt(const K &key) {
        mHash.RemoveAlt(key);
    }

    bool Get(const String &key, U *pvalue) const { return GetAlt(key, pvalue); }

    template <class K>
    bool GetAlt(const K &key, U *pvalue) const {
        const HashNode *p = mHash.GetAlt(key);
        if (p) {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }

    inline U *Get(const String &key) {
        HashNode *p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    inline const U *Get(const String &key) const {
        const HashNode *p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }

    template <class K>
    inline U *GetAlt(const K &key) {
        HashNode *p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    template <class K>
    inline const U *GetAlt(const K &key) const {
        const HashNode *p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }

    inline UPInt GetSize() const { return mHash.GetSize(); }
    inline void Resize(UPInt n) { mHash.Resize(n); }
    inline void SetSapacity(UPInt newSize) { mHash.SetCapacity(newSize); }

    typedef typename Container::Iterator Iterator;
    typedef typename Container::ConstIterator ConstIterator;

    inline Iterator Begin() { return mHash.Begin(); }
    inline Iterator End() { return mHash.End(); }
    inline ConstIterator Begin() const { return mHash.Begin(); }
    inline ConstIterator End() const { return mHash.End(); }

    Iterator Find(const String &key) { return mHash.FindAlt(key); }
    ConstIterator Find(const String &key) const { return mHash.FindAlt(key); }

    template <class K>
    Iterator FindAlt(const K &key) {
        return mHash.FindAlt(key);
    }

    bool GetCaseInsensitive(const String &key, U *pvalue) const {
        String::NoCaseKey ikey(key);
        return GetAlt(ikey, pvalue);
    }
    const U *GetCaseInsensitive(const String &key) const {
        String::NoCaseKey ikey(key);
        return GetAlt(ikey);
    }
    U *GetCaseInsensitive(const String &key) {
        String::NoCaseKey ikey(key);
        return GetAlt(ikey);
    }

    Iterator FindCaseInsensitive(const String &key) {
        String::NoCaseKey ikey(key);
        return FindAlt(ikey);
    }

    // Keeps the spelling of a key that exists.
    void SetCaseInsensitive(const String &key, const U &value) {
        Iterator it = FindCaseInsensitive(key);
        if (it != End())
            it->Second = value;
        else
            Add(key, value);
    }
};

}  // namespace Scaleform
