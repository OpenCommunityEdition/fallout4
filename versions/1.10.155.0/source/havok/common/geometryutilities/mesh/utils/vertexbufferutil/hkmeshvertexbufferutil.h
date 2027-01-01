#pragma once
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"

class hkBitField;
class hkBool;
class hkMatrix4f;
class hkMeshSystem;
class hkSimdFloat32;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;

class hkMeshVertexBufferUtil {
public:
    enum TransformFlag {
        TRANSFORM_NORMALIZE = 1,
        TRANSFORM_PRE_NEGATE,
        TRANSFORM_POST_NEGATE = 4,
    };
    struct Thresholds {
        Thresholds();
        float m_positionThreshold;  // 0x0
        float m_normalThreshold;  // 0x4
        float m_colorThreshold;  // 0x8
        float m_otherThreshold;  // 0xc
        float m_texCoordThreshold;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkResult getElementVectorArray(hkMeshVertexBuffer *, hkVertexFormat::ComponentUsage, int, hkArray<hkVector4f, hkContainerHeapAllocator> &);
    static hkResult getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, const hkBitField &, float *);
    static hkResult getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, float *);
    static hkResult getElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer &, float *, int);
    static hkResult getIndexedElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer &, const int *, float *, int);
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, int, const float *, int);
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, const float *);
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer &, const float *, int);
    static hkResult getElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, const hkBitField &, int *, int);
    static hkResult getElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, int *);
    static hkResult setElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, int, const int *, int);
    static hkResult setElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, const int *);
    static void stridedCopy(const void *, int, void *, int, int, int);
    static void stridedZero(void *, int, int, int);
    static void copy(const hkMeshVertexBuffer::LockedVertices::Buffer &, const hkMeshVertexBuffer::LockedVertices::Buffer &, int);
    static void copy(const hkMeshVertexBuffer::LockedVertices &, const hkMeshVertexBuffer::LockedVertices &);
    static void convert(const hkMeshVertexBuffer::LockedVertices::Buffer &, const hkMeshVertexBuffer::LockedVertices::Buffer &, int);
    static void convert(hkMeshVertexBuffer *, hkMeshVertexBuffer *);
    static void convert(const hkMeshVertexBuffer::LockedVertices &, const hkMeshVertexBuffer::LockedVertices &);
    static hkBool isContiguous(const hkMeshVertexBuffer::LockedVertices &, void **, int &);
    static void partitionVertexFormat(const hkVertexFormat &, hkVertexFormat &, hkVertexFormat &);
    static hkResult transform(hkMeshVertexBuffer *, const hkMatrix4f &, int);
    static void transform(const hkMeshVertexBuffer::LockedVertices::Buffer &, const hkMatrix4f &, int, int);
    static hkMeshVertexBuffer * concatVertexBuffers(hkMeshSystem *, hkMeshVertexBuffer **, int);
    static unsigned int isBufferDataEqual(const hkMeshVertexBuffer::LockedVertices::Buffer *, const hkMeshVertexBuffer::LockedVertices::Buffer *, int, const hkMeshVertexBufferUtil::Thresholds &);
    static unsigned int isBufferDataEqual(const hkMeshVertexBuffer::LockedVertices::Buffer &, const hkMeshVertexBuffer::LockedVertices::Buffer &, const hkSimdFloat32 &);
    static unsigned int isBufferNormalDataEqual(const hkMeshVertexBuffer::LockedVertices::Buffer &, const hkMeshVertexBuffer::LockedVertices::Buffer &, const hkSimdFloat32 &);
    static void interpolate(const hkVertexFormat::Element &, const void *, const void *, const hkSimdFloat32 &, void *);
    static bool bufferIsSkinnable(hkMeshVertexBuffer *);
    static bool bufferHasWeights(hkMeshVertexBuffer *);
    static void mergeVertexFormat(hkVertexFormat &, const hkVertexFormat &);
    static void computeMostFittingVertexFormat(hkVertexFormat &, const hkVertexFormat *, int);
    static hkMeshVertexBuffer * cloneBuffer(hkMeshSystem *, hkMeshVertexBuffer *);
};
