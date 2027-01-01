#pragma once
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSetUsageTracker;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkResult;

class hclCopyVerticesOperator : public hclOperator {
public:
    struct CommonParams {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkPadSpu<int> m_inputPosStride;  // 0x0
        hkPadSpu<const unsigned char *> m_inputPosBuf;  // 0x8
        hkPadSpu<int> m_inputNormalStride;  // 0x10
        hkPadSpu<const unsigned char *> m_inputNormalBuf;  // 0x18
        hkPadSpu<int> m_outputPosStride;  // 0x20
        hkPadSpu<unsigned char *> m_outputPosBuf;  // 0x28
        hkPadSpu<int> m_outputNormalStride;  // 0x30
        hkPadSpu<unsigned char *> m_outputNormalBuf;  // 0x38
        hkPadSpu<int> m_numberOfVertices;  // 0x40
        hkMatrix4f m_outputFromInput;  // 0x50
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclCopyVerticesOperator(hkFinishLoadedObjectFlag);
    hclCopyVerticesOperator();
    virtual ~hclCopyVerticesOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    hkResult executeCpu(const hclBuffer &, const hclBuffer &) const;
protected:
    hkResult _execute_simd_P(const hclBuffer &, const hclBuffer &) const;
    hkResult _execute_simd_PN(const hclBuffer &, const hclBuffer &) const;
    hkResult _execute_float_P(const hclBuffer &, const hclBuffer &) const;
    hkResult _execute_float_PN(const hclBuffer &, const hclBuffer &) const;
    static void _copyVertices_simd_P(const hclCopyVerticesOperator::CommonParams &);
    static void _copyVertices_simd_PN(const hclCopyVerticesOperator::CommonParams &);
public:
    static const hkInternalClassMember Members[0];
    unsigned int m_inputBufferIdx;  // 0x20
    unsigned int m_outputBufferIdx;  // 0x24
    unsigned int m_numberOfVertices;  // 0x28
    unsigned int m_startVertexIn;  // 0x2c
    unsigned int m_startVertexOut;  // 0x30
    hkBool m_copyNormals;  // 0x34
};
