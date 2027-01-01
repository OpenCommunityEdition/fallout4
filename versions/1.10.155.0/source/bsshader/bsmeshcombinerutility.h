#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/bsmergeinstancedtrishape.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPackedSharedGeometryBuilder;
class NiBound;
struct MeshOffsetsEntry;
namespace BSGraphics { class IndexBuffer; class StructuredBuffer; class VertexBuffer; }

struct MeshOffsetsEntry {
    MeshOffsetsEntry(const void *, unsigned short);
    MeshOffsetsEntry(const MeshOffsetsEntry & arRhs) : pKey(arRhs.pKey), usValue(arRhs.usValue) {}
    MeshOffsetsEntry() : pKey(0), usValue(0) {}
    ~MeshOffsetsEntry() {}
    void Set(const void * apKey, unsigned short ausValue) {
        pKey = apKey;
        usValue = ausValue;
    }
    void SetKey(const void *);
    void SetValue(unsigned short ausValue) { usValue = ausValue; }
    const void * QKey() const { return pKey; }
    unsigned short QValue() const { return usValue; }
private:
    const void * pKey;  // 0x0
    unsigned short usValue;  // 0x8
};

class BSMeshCombinerUtility {
public:
    struct AABox {
        NiPoint3A Min;  // 0x0
        NiPoint3A Max;  // 0x10
    };
    struct VBCopyConstantBuffer {
        unsigned int DstDescOffset;  // 0x0
        unsigned int SrcDescSize;  // 0x4
        unsigned int DstDescSize;  // 0x8
        unsigned int ShapeId;  // 0xc
        unsigned int VertexOffset;  // 0x10
        unsigned int VertCount;  // 0x14
        unsigned int pad[2];  // 0x18
    };
    struct IBOffsetConstantBuffer {
        unsigned int NumThreads;  // 0x0
        unsigned int SrcStartByte;  // 0x4
        unsigned int DstStartByte;  // 0x8
        unsigned int Offsets;  // 0xc
        unsigned int IndexCount;  // 0x10
        unsigned int pad[3];  // 0x14
    };
    struct OffsetConstantBuffer {
        unsigned int NormalOffset[2];  // 0x0
        unsigned int BinormalOffset[2];  // 0x8
        unsigned int VertexColorOffsets[2];  // 0x10
        unsigned int PositionOffset;  // 0x18
        unsigned int VertexDescSize;  // 0x1c
        NiPoint3 BoundingCenter;  // 0x20
        unsigned int MaxNumThreads;  // 0x2c
    };
    struct VertexBufferCSData {
        BSMergeInstancedTriShape::ShapeData * pShapeDatas;  // 0x0
        BSGraphics::StructuredBuffer * pShapeIds;  // 0x8
        BSGraphics::VertexBuffer * pVertexBuffer;  // 0x10
        NiBound * pBoundingElement;  // 0x18
        unsigned __int64 SrcVertexDesc;  // 0x20
        unsigned __int64 DstVertexDesc;  // 0x28
        unsigned int VertSizeIncrease;  // 0x30
        unsigned int VertexCount;  // 0x34
        unsigned int ShapeCount;  // 0x38
        bool DoColorRemap;  // 0x3c
        bool Is32BitsPosition;  // 0x3d
    };
    struct AutoBuffer {
        AutoBuffer(unsigned int aSize) { pBuffer = BSMeshCombinerUtility::TryScrapAlloc(aSize); }
        AutoBuffer(BSMeshCombinerUtility::AutoBuffer && aSize);
        AutoBuffer();
        ~AutoBuffer() {
            if (pBuffer)
                BSMeshCombinerUtility::TryScrapFree(pBuffer);
        }
        const void * QPtr() const;
        void * QPtr() { return pBuffer; }
    private:
        void * pBuffer;  // 0x0
    };
    static void * TryScrapAlloc(unsigned int auiSize);
    static void TryScrapFree(void * apMem);
    static void CopyVertexBuffer(BSGraphics::VertexBuffer * apSrc, BSGraphics::VertexBuffer * apDst, BSMeshCombinerUtility::VBCopyConstantBuffer & arConstantBuffer, BSGraphics::StructuredBuffer * apShapeIds);
    static void CopyIndexBuffer(BSGraphics::IndexBuffer * apSrc, BSGraphics::IndexBuffer * apDst, BSMeshCombinerUtility::IBOffsetConstantBuffer & arConstantBuffer);
    static void ProcessBuffers(BSMeshCombinerUtility::VertexBufferCSData & arVBufferData);
    static BSGraphics::ComputeMode QComputeMode();
    static bool QComputeShaderEnabledS();
    static void SetComputeShaderEnabledS(bool val) { ComputeShaderEnabledS = val; }
    static BSPackedSharedGeometryBuilder * SetSharedExtraBuilder(BSPackedSharedGeometryBuilder *);
    static BSPackedSharedGeometryBuilder * GetSharedExtraBuilder();
private:
    BSMeshCombinerUtility();
    static const BSGraphics::ComputeMode ComputeModeS;
    static bool ComputeShaderEnabledS;
    static BSPackedSharedGeometryBuilder * pBuilder;
#ifdef BETAVERSION
public:
    static bool NeedsDataCopiedBack();
#endif
};
