#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"

struct hkgpAbstractMeshDefinitions {
    enum Error {
        VALID,
        ORPHAN_VERTEX,
        ZOMBIE_VERTEX,
        ZOMBIE_TRIANGLE,
        VOID_TRIANGLE,
        INVALID_BIND,
        SELF_EDGE,
        NULL_EDGE,
    };
    template <class T, class U, class V>
    struct List {
        struct Item : public U {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Item);
            __forceinline T *next() const { return m_next; }
            __forceinline T *&next() { return m_next; }
            __forceinline T *prev() const { return m_prev; }
            __forceinline T *&prev() { return m_prev; }
        protected:
            __forceinline Item(const Item &) {}
        public:
            __forceinline Item() {}
            __forceinline Item &operator=(const Item &) { return *this; }
        private:
            T *m_next;
            T *m_prev;
        };
    private:
        List(const List<T, U, V> &);
    public:
        __forceinline List() : m_used(0), m_numUsed(0) {}
        ~List();
        void reset();
        T *allocate(const T &t);
        T *allocate();
        void release(T *t);
        void moveUp(T *t);
        void moveDown(T *t);
        __forceinline T *getFirst() const { return m_used; }

        __forceinline T *getLast() const {
            T *t = m_used;
            if (t) {
                while (t->next()) {
                    t = t->next();
                }
            }
            return t;
        }

        __forceinline int getSize() const { return m_numUsed; }
    private:
        void operator=(const List<T, U, V> &);
        V m_allocator;
        T *m_used;
        int m_numUsed;
        unsigned int m_uid;
    };
    template <class T, class U>
    struct Vertex : public List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item {
        typedef typename List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item tBase;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Vertex);

        __forceinline static bool isOrdered(const T *a, const T *b) {
            const int order = a->compare(*b);
            if (order <= 0) {
                return true;
            }
            return false;
        }
    };
    template <class T, class U, class V>
    struct Triangle : public List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item {
        typedef typename List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item tBase;
        typedef const V &vParm;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);

        __forceinline void setVertices(const V &a, const V &b, const V &c) {
            m_vertices[0] = a;
            m_vertices[1] = b;
            m_vertices[2] = c;
        }

        __forceinline bool hasReferences() const { return m_links[0] || m_links[1] || m_links[2]; }
        __forceinline V vertex(int i) const { return m_vertices[i]; }
        __forceinline V &vertex(int i) { return m_vertices[i]; }
        __forceinline unsigned __int64 link(int i) const { return m_links[i]; }
        __forceinline unsigned __int64 &link(int i) { return m_links[i]; }
    private:
        V m_vertices[3];
        unsigned __int64 m_links[3];
    };
    typedef unsigned __int64 Uid;
};

template <class T, class U, class V, class W>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    struct VertexIterator {
    private:
        friend class hkgpAbstractMesh;
        __forceinline VertexIterator() {}
        __forceinline VertexIterator(U *p) : m_vertex(p) {}
    public:
        __forceinline VertexIterator &operator++() {
            if (m_vertex) {
                m_vertex = m_vertex->next();
            }
            return *this;
        }

        __forceinline VertexIterator operator++(int) {
            VertexIterator i = *this;
            ++*this;
            return i;
        }

        __forceinline U *operator()() const { return m_vertex; }
        __forceinline operator const VertexIterator *() const { return m_vertex ? this : 0; }
    private:
        U *m_vertex;
    };
    struct TriangleIterator {
    private:
        friend class hkgpAbstractMesh;
        __forceinline TriangleIterator() {}
        __forceinline TriangleIterator(V *p) : m_triangle(p) {}
    public:
        __forceinline TriangleIterator &operator++() {
            if (m_triangle) {
                m_triangle = m_triangle->next();
            }
            return *this;
        }

        __forceinline TriangleIterator operator++(int) {
            TriangleIterator i = *this;
            ++*this;
            return i;
        }

        __forceinline V *operator()() const { return m_triangle; }
        __forceinline operator const TriangleIterator *() const { return m_triangle ? this : 0; }
    private:
        V *m_triangle;
    };
    struct AllEdgeIterator;
    struct EdgeIterator {
    private:
        friend class hkgpAbstractMesh;
        __forceinline EdgeIterator() {}
        __forceinline EdgeIterator(T e) : m_edge(e) {
            if (m_edge.isValid() && !m_edge.isMaster()) {
                next();
            }
        }
    public:
        __forceinline EdgeIterator &operator++() {
            if (m_edge.isValid()) {
                next();
            }
            return *this;
        }

        __forceinline EdgeIterator operator++(int) {
            EdgeIterator i = *this;
            next();
            return i;
        }

        __forceinline T operator()() const { return m_edge; }
        __forceinline operator const EdgeIterator *() const { return m_edge.isValid() ? this : 0; }
    private:
        void next();
        T m_edge;
    };
    typedef hkContainerHeapAllocator Allocator;
    typedef V Triangle;
    typedef U Vertex;
    typedef T Edge;
    typedef hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator> AbstractMesh;
    typedef hkGeometryProcessing::PoolAllocator<U, 32, hkContainerHeapAllocator> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<V, 32, hkContainerHeapAllocator> TrianglePoolAllocator;
    typedef hkgpAbstractMeshDefinitions::List<U, typename U::tBase, hkGeometryProcessing::PoolAllocator<U, 32, hkContainerHeapAllocator> > VertexList;
    typedef hkgpAbstractMeshDefinitions::List<V, typename U::tBase, hkGeometryProcessing::PoolAllocator<V, 32, hkContainerHeapAllocator> > TriangleList;
    virtual void reset();
    HK_DECLARE_CLASS_ALLOCATOR(hkgpAbstractMesh);
    virtual ~hkgpAbstractMesh();
    bool isValid() const;
    hkgpAbstractMeshDefinitions::Error checkTopology(bool) const;
    bool hasReferenceTo(const U *) const;
    bool isClosedManifold() const;
    bool bindEdge(T) const;
    T findEdgeOrdered(const U *, const U *) const;
    T findEdgeUnordered(const U *, const U *) const;
    V *findTriangleUnordered(const U *, const U *, const U *) const;
    __forceinline VertexIterator getVertexIterator() const { return VertexIterator(m_vertices.getFirst()); }
    __forceinline TriangleIterator getTriangleIterator() const { return TriangleIterator(m_triangles.getFirst()); }
    __forceinline EdgeIterator getEdgeIterator() const { return EdgeIterator(T(m_triangles.getFirst(), 0)); }
    AllEdgeIterator getAllEdgeIterator() const;
    hkgpAbstractMeshDefinitions::List<U, typename U::tBase, hkGeometryProcessing::PoolAllocator<U, 32, hkContainerHeapAllocator> > m_vertices;
    hkgpAbstractMeshDefinitions::List<V, typename U::tBase, hkGeometryProcessing::PoolAllocator<V, 32, hkContainerHeapAllocator> > m_triangles;
};

#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl"
