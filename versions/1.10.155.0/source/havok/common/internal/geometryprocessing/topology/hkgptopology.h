#pragma once
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// Triangles that know their neighbours. An edge is a triangle and one of its three sides; packed into an integer, the side is in
// the two lowest bits of the address.
class hkgpTopology {
public:
    typedef unsigned __int64 Uid;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkgpTopology);
    static unsigned __int64 uid2ulong(void *p, unsigned int i) { return reinterpret_cast<unsigned __int64>(p) + i; }

    template <class T>
    static void ulong2uid(unsigned __int64 uid, T *&p, unsigned int &i) {
        i = static_cast<unsigned int>(uid & 3);
        p = reinterpret_cast<T *>(uid & ~static_cast<unsigned __int64>(3));
    }

    static unsigned __int64 nullUid() { return 0; }
    static unsigned __int64 invalidUid() { return static_cast<unsigned __int64>(-1); }
    static unsigned __int64 uidFromUlong(unsigned __int64 value) { return value; }
    static unsigned __int64 packUid(void *p, unsigned int i) { return uid2ulong(p, i); }

    template <class T>
    static void unpackUid(unsigned __int64 uid, T *&p, unsigned int &i) {
        ulong2uid(uid, p, i);
    }

    template <class EDGE, class VERTEX, class TRIANGLE, class MVERTEX>
    struct Edge {
        typedef VERTEX tVertex;
        typedef MVERTEX tMVertex;
        typedef TRIANGLE tTriangle;
    protected:
        static unsigned int ip1mod3(unsigned int i);
        static unsigned int ip2mod3(unsigned int i);
    public:
        __forceinline static const EDGE &null() { static const EDGE e(0, 0); return e; }
        __forceinline Edge() {}
        __forceinline Edge(TRIANGLE *triangle, unsigned int index) : m_triangle(triangle), m_index(index) {}
        __forceinline Edge(const unsigned __int64 &uid) { unpackUid(uid, m_triangle, m_index); }
        // set...(e) makes this edge the next, previous or opposite one of e
        __forceinline EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }

        __forceinline void setNext(const EDGE &e) {
            m_triangle = e.m_triangle;
            m_index = ip1mod3(e.m_index);
        }

        __forceinline void nextInPlace() { m_index = ip1mod3(m_index); }
        __forceinline EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }

        __forceinline void setPrev(const EDGE &e) {
            m_triangle = e.m_triangle;
            m_index = ip2mod3(e.m_index);
        }

        __forceinline void prevInPlace() { m_index = ip2mod3(m_index); }
        __forceinline EDGE link() const { return EDGE(m_triangle->link(m_index)); }
        __forceinline void setLink(const EDGE &e) { unpackUid(e.m_triangle->link(e.m_index), m_triangle, m_index); }
        __forceinline void linkInPlace() { unpackUid(m_triangle->link(m_index), m_triangle, m_index); }
        __forceinline EDGE turnCcw() const { return link().next(); }
        __forceinline EDGE turnCw() const { return prev().link(); }
        __forceinline EDGE nextCw() const { return link().prev(); }

        __forceinline void setNextCw(const EDGE &e) {
            setLink(e);
            prevInPlace();
        }

        __forceinline EDGE nextCcw() const { return link().next(); }

        __forceinline void setNextCcw(const EDGE &e) {
            setLink(e);
            nextInPlace();
        }

        __forceinline EDGE prevCw() const { return prev().link(); }
        __forceinline EDGE prevCcw() const { return next().link(); }
        __forceinline EDGE master() const { return isMaster() ? self() : link(); }
        __forceinline TRIANGLE *triangle() const { return m_triangle; }
        __forceinline int index() const { return static_cast<int>(m_index); }
        __forceinline unsigned __int64 uid() const { return packUid(m_triangle, m_index); }
        __forceinline MVERTEX &start() const { return m_triangle->vertex(m_index); }
        __forceinline MVERTEX &end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        __forceinline MVERTEX &apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
        __forceinline EDGE self() const { return EDGE(m_triangle, m_index); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        bool isMaster() const;
        __forceinline bool isNaked() const { return link().triangle() == 0; }
        __forceinline bool isBound() const { return link().triangle() != 0; }
        __forceinline bool canBind(const Edge<EDGE, VERTEX, TRIANGLE, MVERTEX> &e) const { return !e.isValid() || (start() == e.end() && end() == e.start()); }

        __forceinline bool tryBind(const Edge<EDGE, VERTEX, TRIANGLE, MVERTEX> &e) const {
            if (canBind(e)) {
                bind(e);
                return true;
            }
            return false;
        }

        void bind(const Edge<EDGE, VERTEX, TRIANGLE, MVERTEX> &e) const;
        void bindSides() const;
        void unbind() const;
        EDGE flip() const;
        template <class VISITOR> bool applyFan(VISITOR &visitor) const;
        __forceinline static bool shareTriangle(const Edge<EDGE, VERTEX, TRIANGLE, MVERTEX> &a, const Edge<EDGE, VERTEX, TRIANGLE, MVERTEX> &b) { return a.m_triangle == b.m_triangle; }
        __forceinline bool operator==(const EDGE &e) const { return uid() == e.uid(); }
        __forceinline bool operator!=(const EDGE &e) const { return uid() != e.uid(); }
    protected:
        TRIANGLE *m_triangle;
        unsigned int m_index;
    };
};

#include "havok/common/internal/geometryprocessing/topology/hkgptopology.inl"
