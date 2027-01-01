#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class MemoryHeap; struct MemAddressStub; template <class T, class U, class V, class W, class X> class HashSet; template <class T, class U> class HashsetCachedNodeEntry; template <class T, class U> class StringHash; template <class T, class U> struct StringLH_HashNode; template <class T, int U, class V, class W, class X> class StringHashLH; template <class T, int U> struct AllocatorLH; }

namespace Scaleform {

template <class T, class U>
class StringHash : public Scaleform::Hash<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor, U, Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, U, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > > {
public:
    typedef T ValueType;
    typedef Scaleform::StringHash<T, U> SelfType;
    typedef Scaleform::Hash<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor, U, Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF>, Scaleform::HashSet<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, U, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > > BaseType;
    typedef typename Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, U, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF> >::Iterator base_iterator;
    void operator=(const Scaleform::StringHash<T, U> &);
    T * GetCaseInsensitive(const Scaleform::String &);
    const T * GetCaseInsensitive(const Scaleform::String &) const;
    bool GetCaseInsensitive(const Scaleform::String &, T *) const;
    typename Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeAltHashF, U, Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>, typename Scaleform::HashNode<Scaleform::String, T, Scaleform::String::NoCaseHashFunctor>::NodeHashF> >::Iterator FindCaseInsensitive(const Scaleform::String &);
    void SetCaseInsensitive(const Scaleform::String &, const T &);
};

template <class T, class U>
struct StringLH_HashNode {
    struct NodeRef {
        NodeRef(const typename Scaleform::StringLH_HashNode<T, Scaleform::String::NoCaseHashFunctor>::NodeRef &);
        NodeRef(const Scaleform::String &, const T &);
        unsigned __int64 GetHash() const;
        operator const Scaleform::String &() const;
        const Scaleform::String * pFirst;
        const T * pSecond;
    };
    struct NodeHashF {
    };
    struct NodeAltHashF {
    };
    StringLH_HashNode(const typename Scaleform::StringLH_HashNode<T, Scaleform::String::NoCaseHashFunctor>::NodeRef &);
    StringLH_HashNode(const Scaleform::StringLH_HashNode<T, Scaleform::String::NoCaseHashFunctor> &);
    void operator=(const typename Scaleform::StringLH_HashNode<T, Scaleform::String::NoCaseHashFunctor>::NodeRef &);
    unsigned __int64 GetHash() const;
    Scaleform::StringLH First;
    T Second;
};

template <class T, int U, class V, class W, class X>
class StringHashLH {
public:
    typedef Scaleform::AllocatorLH<T, 2> Allocator;
    typedef T ValueType;
    typedef Scaleform::StringHashLH<T, 2, Scaleform::String::NoCaseHashFunctor, W, X> SelfType;
    typedef typename W::NodeHashF HashNodeF;
    typedef Scaleform::HashSet<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X> Container;
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
    StringHashLH(const Scaleform::StringHashLH<T, 2, Scaleform::String::NoCaseHashFunctor, W, X> &);
    StringHashLH(int);
    StringHashLH();
    ~StringHashLH();
    void operator=(const Scaleform::StringHashLH<T, 2, Scaleform::String::NoCaseHashFunctor, W, X> &);
    void Clear();
    bool IsEmpty() const;
    void Set(const Scaleform::String &, const T &);
    void Add(const Scaleform::String &, const T &);
    void Remove(const Scaleform::String &);
    const T * Get(const Scaleform::String &) const;
    T * Get(const Scaleform::String &);
    bool Get(const Scaleform::String &, T *) const;
    unsigned __int64 GetSize() const;
    void Resize(unsigned __int64);
    void SetSapacity(unsigned __int64);
    typename Scaleform::HashSetBase<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X>::ConstIterator Begin() const;
    typename Scaleform::HashSetBase<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X>::Iterator Begin();
    typename Scaleform::HashSetBase<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X>::ConstIterator End() const;
    typename Scaleform::HashSetBase<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X>::Iterator End();
    typename Scaleform::HashSetBase<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X>::ConstIterator Find(const Scaleform::String &) const;
    typename Scaleform::HashSetBase<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X>::Iterator Find(const Scaleform::String &);
    T * GetCaseInsensitive(const Scaleform::String &);
    const T * GetCaseInsensitive(const Scaleform::String &) const;
    bool GetCaseInsensitive(const Scaleform::String &, T *) const;
    typename Scaleform::HashSetBase<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X>::Iterator FindCaseInsensitive(const Scaleform::String &);
    void SetCaseInsensitive(const Scaleform::String &, const T &);
    Scaleform::HashSet<W, typename W::NodeHashF, typename W::NodeAltHashF, Scaleform::AllocatorLH<T, 2>, X> mHash;
};

}  // namespace Scaleform
