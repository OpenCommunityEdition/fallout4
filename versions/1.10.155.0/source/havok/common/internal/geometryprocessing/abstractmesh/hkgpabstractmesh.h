#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"

struct hkContainerHeapAllocator;
template <class T, class U, class V, class W> class hkgpAbstractMesh;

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
            T *&next();
            T *next() const;
            T *&prev();
            T *prev() const;
        protected:
            Item(const Item &);
        public:
            Item();
            Item &operator=(const Item &);
        private:
            T *m_next;
            T *m_prev;
        };
    private:
        List(const List<T, U, V> &);
    public:
        List();
        ~List();
        void reset();
        T *allocate(const T &);
        T *allocate();
        void release(T *);
        void moveUp(T *);
        void moveDown(T *);
        T *getFirst() const;
        T *getLast() const;
        int getSize() const;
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
        static bool isOrdered(const T *, const T *);
    };
    template <class T, class U, class V>
    struct Triangle : public List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item {
        typedef typename List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item tBase;
        typedef const V &vParm;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        void setVertices(const V &, const V &, const V &);
        bool hasReferences() const;
        V &vertex(int);
        V vertex(int) const;
        unsigned __int64 &link(int);
        unsigned __int64 link(int) const;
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
        VertexIterator(U *);
        VertexIterator();
    public:
        VertexIterator operator++(int);
        VertexIterator &operator++();
        U *operator()() const;
        operator const VertexIterator *() const;
    private:
        U *m_vertex;
    };
    struct TriangleIterator {
    private:
        TriangleIterator(V *);
        TriangleIterator();
    public:
        TriangleIterator operator++(int);
        TriangleIterator &operator++();
        V *operator()() const;
        operator const TriangleIterator *() const;
    private:
        V *m_triangle;
    };
    struct AllEdgeIterator;
    struct EdgeIterator {
    private:
        EdgeIterator(T);
        EdgeIterator();
    public:
        EdgeIterator operator++(int);
        EdgeIterator &operator++();
        T operator()() const;
        operator const EdgeIterator *() const;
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
    VertexIterator getVertexIterator() const;
    TriangleIterator getTriangleIterator() const;
    EdgeIterator getEdgeIterator() const;
    AllEdgeIterator getAllEdgeIterator() const;
    hkgpAbstractMeshDefinitions::List<U, typename U::tBase, hkGeometryProcessing::PoolAllocator<U, 32, hkContainerHeapAllocator> > m_vertices;
    hkgpAbstractMeshDefinitions::List<V, typename U::tBase, hkGeometryProcessing::PoolAllocator<V, 32, hkContainerHeapAllocator> > m_triangles;
};
