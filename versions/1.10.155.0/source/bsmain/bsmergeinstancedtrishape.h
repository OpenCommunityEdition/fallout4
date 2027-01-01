#pragma once
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSMergeInstancedTriShape;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;
class NiStream;
namespace BSGraphics { class ByteBuffer; class StructuredBuffer; }

class BSMergeInstancedTriShape : public BSTriShape {
public:
    struct ShapeData {
        NiTransform Transform;
        float LookUpScale;
        float Padding[3];
    };
    enum VertexShaderConstants : unsigned int {
        NormalOffset,
        BiNormalOffset,
        TexCoordOffset,
        ColorOffset,
        VertexSize,
        IndexAlignment,
        VertexIDOffset,
        PaddingByte,
        COUNT,
    };
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSMergeInstancedTriShape *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    BSMergeInstancedTriShape(BSTriShape *apTriShapeToCopy);
    BSMergeInstancedTriShape();
    virtual ~BSMergeInstancedTriShape();
    virtual BSMergeInstancedTriShape * IsBSMergeInstancedTriShape() { return this; }
    BSGraphics::StructuredBuffer * QShapeDataBuffer() const { return pShapeDataBuffer; }
    BSGraphics::ByteBuffer * QLookupTableBuffer() const { return pLookupTableBuffer; }
    const unsigned int * QVertexShaderConstants() const { return pVertexShaderConstants; }
    void SetGeometryType(unsigned char aType) { ucType = aType; }
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode) { return GetNumPrimitivesAtLodMode(auiLODMode); }
    const unsigned int QNumPrimitivesAtLevel(unsigned int) const;
    void SetNumPrimitivesAtLevel(unsigned int auiNumPrimitives, unsigned int auiLevel) {
        NumberOfPrimitivesInLodLevelA[auiLevel] = auiNumPrimitives;
    }
    unsigned int GetStartIndex(unsigned int aLodLevel) const;
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    void SetupVertexShaderConstants(unsigned __int64 aVertexDesc, unsigned int aIndexAlignment);
    void SetupShapeDataBuffer(BSMergeInstancedTriShape::ShapeData *apShapeData, unsigned int aShapeCount);
    void SetupShapeIdLookupTable(void *apLookupTableData, unsigned int aDataSize);
    virtual void OnVisible(NiCullingProcess &kCuller);
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade);
    static const NiRTTI ms_RTTI;
protected:
    BSGraphics::StructuredBuffer *pShapeDataBuffer;
    BSGraphics::ByteBuffer *pLookupTableBuffer;
    unsigned int pVertexShaderConstants[8];
    unsigned int NumberOfPrimitivesInLodLevelA[3];
};
