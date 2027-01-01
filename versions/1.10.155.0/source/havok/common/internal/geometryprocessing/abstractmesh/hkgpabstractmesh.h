#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h"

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
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
            T *& next();
            T * next() const;
            T *& prev();
            T * prev() const;
        protected:
            Item(const typename hkgpAbstractMeshDefinitions::List<T, U, V>::Item &);
        public:
            Item();
            typename hkgpAbstractMeshDefinitions::List<T, U, V>::Item & operator=(const typename hkgpAbstractMeshDefinitions::List<T, U, V>::Item &);
        private:
            T * m_next;
            T * m_prev;
        };
    private:
        List(const hkgpAbstractMeshDefinitions::List<T, U, V> &);
    public:
        List();
        ~List();
        void reset();
        T * allocate(const T &);
        T * allocate();
        void release(T *);
        void moveUp(T *);
        void moveDown(T *);
        T * getFirst() const;
        T * getLast() const;
        int getSize() const;
    private:
        void operator=(const hkgpAbstractMeshDefinitions::List<T, U, V> &);
        V m_allocator;
        T * m_used;
        int m_numUsed;
        unsigned int m_uid;
    };
    template <class T, class U>
    struct Vertex : public hkgpAbstractMeshDefinitions::List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item {
        typedef typename hkgpAbstractMeshDefinitions::List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item tBase;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static bool isOrdered(const T *, const T *);
    };
    template <class T, class U, class V>
    struct Triangle : public hkgpAbstractMeshDefinitions::List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item {
        typedef typename hkgpAbstractMeshDefinitions::List<T, U, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item tBase;
        typedef const V & vParm;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void setVertices(const V &, const V &, const V &);
        bool hasReferences() const;
        V & vertex(int);
        V vertex(int) const;
        unsigned __int64 & link(int);
        unsigned __int64 link(int) const;
    private:
        V m_vertices[3];
        unsigned __int64 m_links[3];
    };
    typedef unsigned __int64 Uid;
    typedef hkgpAbstractMeshDefinitions::Vertex<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, hkgpTriangulatorBase::VertexBase> ?$Vertex@U0?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@UVertexBase@hkgpTriangulatorBase@@;
    typedef hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, hkgpTriangulatorBase::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, 32, hkContainerHeapAllocator> > ?$List@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@UVertexBase@hkgpTriangulatorBase@@U?$PoolAllocator@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@$0CA@UhkContainerHeapAllocator@@@hkGeometryProcessing@@;
    typedef hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, hkgpTriangulatorBase::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, 32, hkContainerHeapAllocator> >::Item, hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, 32, hkContainerHeapAllocator> > ?$List@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@UItem@?$List@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@UVertexBase@hkgpTriangulatorBase@@U?$PoolAllocator@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@$0CA@UhkContainerHeapAllocator@@@hkGeometryProcessing@@@hkgpAbstractMeshDefinitions@@U?$PoolAllocator@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@$0CA@UhkContainerHeapAllocator@@@hkGeometryProcessing@@;
    typedef hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Triangle, hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, hkgpTriangulatorBase::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, 32, hkContainerHeapAllocator> >::Item, hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Triangle, 32, hkContainerHeapAllocator> > ?$List@UTriangle@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@UItem@?$List@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@UVertexBase@hkgpTriangulatorBase@@U?$PoolAllocator@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@$0CA@UhkContainerHeapAllocator@@@hkGeometryProcessing@@@hkgpAbstractMeshDefinitions@@U?$PoolAllocator@UTriangle@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@$0CA@UhkContainerHeapAllocator@@@hkGeometryProcessing@@;
    typedef hkgpAbstractMeshDefinitions::Triangle<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Triangle, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex *> ?$Triangle@U0?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@UTriangleBase@hkgpTriangulatorBase@@PEAUVertex@1@;
    typedef hkgpAbstractMeshDefinitions::List<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Triangle, hkgpTriangulatorBase::TriangleBase, hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Triangle, 32, hkContainerHeapAllocator> > ?$List@UTriangle@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@UTriangleBase@hkgpTriangulatorBase@@U?$PoolAllocator@UTriangle@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@$0CA@UhkContainerHeapAllocator@@@hkGeometryProcessing@@;
};

template <class T, class U, class V, class W>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    struct VertexIterator {
    private:
        VertexIterator(U *);
        VertexIterator();
    public:
        typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::VertexIterator operator++(int);
        typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::VertexIterator & operator++();
        U * operator()() const;
        operator const typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::VertexIterator *() const;
    private:
        U * m_vertex;
    };
    struct TriangleIterator {
    private:
        TriangleIterator(V *);
        TriangleIterator();
    public:
        typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::TriangleIterator operator++(int);
        typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::TriangleIterator & operator++();
        V * operator()() const;
        operator const typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::TriangleIterator *() const;
    private:
        V * m_triangle;
    };
    struct EdgeIterator {
    private:
        EdgeIterator(T);
        EdgeIterator();
    public:
        typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::EdgeIterator operator++(int);
        typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::EdgeIterator & operator++();
        T operator()() const;
        operator const typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::EdgeIterator *() const;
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hkgpAbstractMesh();
    bool isValid() const;
    hkgpAbstractMeshDefinitions::Error checkTopology(bool) const;
    bool hasReferenceTo(const U *) const;
    bool isClosedManifold() const;
    bool bindEdge(T) const;
    T findEdgeOrdered(const U *, const U *) const;
    T findEdgeUnordered(const U *, const U *) const;
    V * findTriangleUnordered(const U *, const U *, const U *) const;
    typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::VertexIterator getVertexIterator() const;
    typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::TriangleIterator getTriangleIterator() const;
    typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::EdgeIterator getEdgeIterator() const;
    typename hkgpAbstractMesh<T, U, V, hkContainerHeapAllocator>::AllEdgeIterator getAllEdgeIterator() const;
    hkgpAbstractMeshDefinitions::List<U, typename U::tBase, hkGeometryProcessing::PoolAllocator<U, 32, hkContainerHeapAllocator> > m_vertices;
    hkgpAbstractMeshDefinitions::List<V, typename U::tBase, hkGeometryProcessing::PoolAllocator<V, 32, hkContainerHeapAllocator> > m_triangles;
};
