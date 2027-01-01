#pragma once
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

class hkMemoryAllocator;
class hkMeshShape;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkMeshPrimitiveUtil {
public:
    enum PrimitiveStyle {
        PRIMITIVE_STYLE_UNKNOWN,
        PRIMITIVE_STYLE_POINT,
        PRIMITIVE_STYLE_LINE,
        PRIMITIVE_STYLE_TRIANGLE,
    };
    struct PrimitiveProvider {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        PrimitiveProvider(const void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType);
        int readIndex();
        void writeIndex(int);
        void readPrimitive();
        void writePrimitive(int, int, int);
        int m_a;  // 0x0
        int m_b;  // 0x4
        int m_c;  // 0x8
        const hkMeshSection::PrimitiveType m_primitiveType;  // 0xc
        const hkMeshSection::MeshSectionIndexType m_indexType;  // 0x10
        int m_bufferIdx;  // 0x14
        int m_primitiveIdx;  // 0x18
        unsigned char * m_ptr;  // 0x20
    };
private:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
public:
    static int calculateNumIndices(hkMeshSection::PrimitiveType, int);
    static int calculateNumPrimitives(hkMeshSection::PrimitiveType, int);
    static void appendTriangleIndices(const hkMeshShape *, int, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static void appendTriangleIndices(const hkMeshSection &, hkArray<unsigned int, hkContainerHeapAllocator> &);
    static void appendTriangleIndices(const hkMeshSection &, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType, int, int, hkArray<unsigned int, hkContainerHeapAllocator> &);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType, int, int, hkArrayBase<unsigned short> &, hkMemoryAllocator &);
    static void appendTriangleIndices(hkMeshSection::PrimitiveType, int, int, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static void appendTriangleIndices16(hkMeshSection::PrimitiveType, const unsigned short *, int, int, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static void appendTriangleIndices32(hkMeshSection::PrimitiveType, const unsigned int *, int, int, hkArray<unsigned int, hkContainerHeapAllocator> &);
    static hkMeshPrimitiveUtil::PrimitiveStyle getPrimitiveStyle(hkMeshSection::PrimitiveType);
    static void copyPrimitives(const void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int, void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int);
    static void copyAndRemapPrimitives(const void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int, void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, const int *);
    static int getIndexEntrySize(hkMeshSection::MeshSectionIndexType);
};

class hkMergeMeshPrimitvesCalculator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMergeMeshPrimitvesCalculator();
    void add(int, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType);
    hkMeshSection::PrimitiveType getPrimitiveType() const;
    int getNumPrimitives() const;
    int getNumIndices() const;
    hkMeshSection::MeshSectionIndexType getIndexType(int) const;
protected:
    hkMeshSection::PrimitiveType m_mergedPrimitiveType;  // 0x0
    hkMeshSection::MeshSectionIndexType m_mergedIndexType;  // 0x4
    int m_numTotalPrimitives;  // 0x8
};
