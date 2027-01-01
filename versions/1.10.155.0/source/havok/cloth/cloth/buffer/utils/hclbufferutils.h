#pragma once

class hclBuffer;
class hkBool;
class hkVector4f;
struct hclBufferUsage;
struct hclTriangleBuffer;
struct hclVectorBuffer;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hclBufferUtils {
public:
    static void getTriangleIndices(const hclTriangleBuffer &, const void *, unsigned short &, unsigned short &, unsigned short &);
    static void * getVectorStart(const hclVectorBuffer &, unsigned short);
    static void * getVectorStart(const hclVectorBuffer &, unsigned int);
    static const void * getTriangleStart(const hclTriangleBuffer &, unsigned short);
    static const void * getTriangleStart(const hclTriangleBuffer &, unsigned int);
    static const hkVector4f & getVectorSIMD(const hclVectorBuffer &, unsigned short);
    static const hkVector4f & getVectorSIMD(const hclVectorBuffer &, unsigned int);
    static hkVector4f & accessVectorSIMD(const hclVectorBuffer &, unsigned short);
    static hkVector4f & accessVectorSIMD(const hclVectorBuffer &, unsigned int);
    static void getVector(const hclVectorBuffer &, const void *, hkVector4f &);
    static void getVector(const hclVectorBuffer &, unsigned short, hkVector4f &);
    static void getVector(const hclVectorBuffer &, unsigned int, hkVector4f &);
    static void setVector(const hclVectorBuffer &, void *, const hkVector4f &);
    static void setVector(const hclVectorBuffer &, unsigned short, const hkVector4f &);
    static void setVector(const hclVectorBuffer &, unsigned int, const hkVector4f &);
    static void getTrianglePositions(const hclBuffer &, const void *, hkVector4f &, hkVector4f &, hkVector4f &);
    static hkBool isInterleaved(const hclBuffer &);
    static void convertArray(const hkArray<int, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static void convertArray(const hkArray<int, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &);
    static void convertArray(const hkArray<unsigned int, hkContainerHeapAllocator> &, hkArray<unsigned short, hkContainerHeapAllocator> &);
    static void convertArray(const hkArray<unsigned short, hkContainerHeapAllocator> &, hkArray<unsigned int, hkContainerHeapAllocator> &);
    static hkBool isSpuFriendly(const hclBuffer &, const hclBufferUsage &);
    static hkBool isSpuFriendly(const hclBuffer &);
    static hkBool isSpuFriendly(const hclVectorBuffer &);
    static void clampBuffer(const hclBuffer &, unsigned int, unsigned int, hclBuffer &);
};

struct hclSimdVectorAccessor {
    static void _getVector(const hclVectorBuffer &, unsigned short, hkVector4f &);
    static void _getVector(const hclVectorBuffer &, unsigned int, hkVector4f &);
};

struct hclFloatVectorAccessor {
    static void _getVector(const hclVectorBuffer &, unsigned short, hkVector4f &);
    static void _getVector(const hclVectorBuffer &, unsigned int, hkVector4f &);
};

#include "havok/cloth/cloth/buffer/utils/hclbufferutils.inl"
