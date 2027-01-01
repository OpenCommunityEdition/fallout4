#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

class hkMemoryAllocator;
class hkMeshShape;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PrimitiveProvider);
        PrimitiveProvider(const void *indices, hkMeshSection::PrimitiveType primitiveType, hkMeshSection::MeshSectionIndexType indexType) : m_a(-1), m_b(-1), m_c(-1), m_primitiveType(primitiveType), m_indexType(indexType), m_bufferIdx(0), m_primitiveIdx(0), m_ptr(static_cast<unsigned char *>(const_cast<void *>(indices))) {

        }

        int readIndex() {
            if (!m_ptr) {
                return m_bufferIdx++;
            }
            if (m_indexType == hkMeshSection::INDEX_TYPE_UINT16) {
                return reinterpret_cast<const unsigned short *>(m_ptr)[m_bufferIdx++];
            }
            return reinterpret_cast<const unsigned int *>(m_ptr)[m_bufferIdx++];
        }

        void writeIndex(int index) {
            if (m_ptr) {
                if (m_indexType == hkMeshSection::INDEX_TYPE_UINT16) {
                    reinterpret_cast<unsigned short *>(m_ptr)[m_bufferIdx] = static_cast<unsigned short>(index);
                } else {
                    reinterpret_cast<unsigned int *>(m_ptr)[m_bufferIdx] = index;
                }
            }
            m_bufferIdx++;
        }

        void readPrimitive();
        void writePrimitive(int, int, int);
        int m_a;
        int m_b;
        int m_c;
        const hkMeshSection::PrimitiveType m_primitiveType;
        const hkMeshSection::MeshSectionIndexType m_indexType;
        int m_bufferIdx;
        int m_primitiveIdx;
        unsigned char *m_ptr;
    };
private:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMeshPrimitiveUtil);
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
    static PrimitiveStyle getPrimitiveStyle(hkMeshSection::PrimitiveType);
    static void copyPrimitives(const void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int, void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int);
    static void copyAndRemapPrimitives(const void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, int, void *, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType, const int *);
    static int getIndexEntrySize(hkMeshSection::MeshSectionIndexType);
};

class hkMergeMeshPrimitvesCalculator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMergeMeshPrimitvesCalculator);
    hkMergeMeshPrimitvesCalculator();
    void add(int, hkMeshSection::PrimitiveType, hkMeshSection::MeshSectionIndexType);
    hkMeshSection::PrimitiveType getPrimitiveType() const;
    int getNumPrimitives() const;
    int getNumIndices() const;
    hkMeshSection::MeshSectionIndexType getIndexType(int) const;
protected:
    hkMeshSection::PrimitiveType m_mergedPrimitiveType;
    hkMeshSection::MeshSectionIndexType m_mergedIndexType;
    int m_numTotalPrimitives;
};
