#pragma once
#include "bsshader/bsmultiindextrishape.h"

class BSLODMultiIndexTriShape;
class BSMeshLODTriShape;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSLODMultiIndexTriShape * pkDest, NiCloningProcess & kCloning);
    BSLODMultiIndexTriShape();
    BSLODMultiIndexTriShape(BSMeshLODTriShape * apTriShape, unsigned int * apNumIndices);
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, unsigned int auiMaterial, bool abMeshLODFade);
    virtual void OnVisible(NiCullingProcess & kCuller);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int GetPrimitiveCount(unsigned int) const;
    unsigned int GetStartIndex(unsigned int aLodLevel, unsigned int auiMaterial) const;
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode, unsigned int auiMaterial) const;
    unsigned int QNumIndicesAtLevel(unsigned int auiLevel, unsigned int auiMaterial) const {
        return uiNumPrimitivesA[auiLevel][auiMaterial];
    }
    void SetNumLODIndicesAtLevel(unsigned int auiLevel, unsigned int auiMaterial, unsigned int auiNumIndeices) {
        uiNumPrimitivesA[auiLevel][auiMaterial] = auiNumIndeices;
    }
    unsigned int GetWhichLevel(unsigned int, unsigned int) const;
    static const NiRTTI ms_RTTI;
    static const unsigned int MAX_MATERIALS;
    static const unsigned int MAX_LEVELS;
    static const unsigned int SINGLE_LEVEL_MODE_FLAG;
private:
    unsigned int uiNumPrimitivesA[3][2];  // 0x1f0
};
