#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkxMesh;
class hkxMeshSection;
class hkxVertexBuffer;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

struct hkxBoneIndicesInt8Data {
    struct BoneIndicesDataPtr {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BoneIndicesDataPtr);
        unsigned char *m_boneIndicesPtr;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkxBoneIndicesInt8Data);
    void setBoneIndicesDataPtr(const hkxVertexBuffer &);
    unsigned short getVertexBoneIndex(unsigned int, unsigned int);
    void setVertexBoneIndex(unsigned int, unsigned int, unsigned short);
    static const int m_maxNumBones;
    BoneIndicesDataPtr m_data;
    unsigned char m_boneIndexStride;
};

struct hkxBoneIndicesInt16Data {
    struct BoneIndicesDataPtr {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BoneIndicesDataPtr);
        unsigned short *m_boneIndicesPtr;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkxBoneIndicesInt16Data);
    void setBoneIndicesDataPtr(const hkxVertexBuffer &);
    unsigned short getVertexBoneIndex(unsigned int, unsigned int);
    void setVertexBoneIndex(unsigned int, unsigned int, unsigned short);
    static const int m_maxNumBones;
    BoneIndicesDataPtr m_data;
    unsigned char m_boneIndexStride;
};

class hkxMeshSectionUtil {
public:
    typedef hkArray<short, hkContainerHeapAllocator> hkBoneRemapping;
    static void computeLimitedBoneSection(const hkxMeshSection &, unsigned int, hkxMeshSection &, hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator> &);
    static void computeTangents(hkxMesh *, bool, const char *);
protected:
    hkxMeshSectionUtil();
};
