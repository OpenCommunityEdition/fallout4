#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerHeapAllocator;

class hkgpTopology {
public:
    template <class T, class U, class V, class W>
    struct Edge {
        typedef U tVertex;
        typedef W tMVertex;
        typedef V tTriangle;
    protected:
        static unsigned int ip1mod3(unsigned int);
        static unsigned int ip2mod3(unsigned int);
    public:
        static const T &null();
        Edge(const unsigned __int64 &);
        Edge(V *, unsigned int);
        Edge();
        T next() const;
        void setNext(const T &);
        void nextInPlace();
        T prev() const;
        void setPrev(const T &);
        void prevInPlace();
        T link() const;
        void setLink(const T &);
        void linkInPlace();
        T turnCcw() const;
        T turnCw() const;
        T nextCw() const;
        void setNextCw(const T &);
        T nextCcw() const;
        void setNextCcw(const T &);
        T prevCw() const;
        T prevCcw() const;
        T master() const;
        V *triangle() const;
        int index() const;
        unsigned __int64 uid() const;
        W &start() const;
        W &end() const;
        W &apex() const;
        T self() const;
        bool isValid() const;
        bool isMaster() const;
        bool isNaked() const;
        bool isBound() const;
        bool canBind(const Edge<T, U, V, W> &) const;
        bool tryBind(const Edge<T, U, V, W> &) const;
        void bind(const Edge<T, U, V, W> &) const;
        void bindSides() const;
        void unbind() const;
        T flip() const;
        static bool shareTriangle(const Edge<T, U, V, W> &, const Edge<T, U, V, W> &);
        bool operator==(const T &) const;
        bool operator!=(const T &) const;
    protected:
        V *m_triangle;
        unsigned int m_index;
    };
    typedef unsigned __int64 Uid;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpTopology);
    static unsigned __int64 uid2ulong(void *, unsigned int);
    static unsigned __int64 nullUid();
    static unsigned __int64 invalidUid();
    static unsigned __int64 uidFromUlong(unsigned __int64);
    static unsigned __int64 packUid(void *, unsigned int);
};
