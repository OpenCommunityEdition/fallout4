#pragma once
#include "gamebryo/corelibs/nimain/bstrishape.h"

class BSMeshLODTriShape;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSMeshLODTriShape : public BSTriShape {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSMeshLODTriShape * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSMeshLODTriShape(BSTriShape * apTrishape);
    BSMeshLODTriShape(void * apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    BSMeshLODTriShape();
    unsigned int GetStartIndex(unsigned int aLodLevel) const;
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    unsigned int QNumPrimitivesAtLevel(unsigned int auiLevel) const { return uiNumPrimitivesA[auiLevel]; }
    void SetNumPrimitivesAtLevel(unsigned int auiNumPrimitives, unsigned int auiLevel) { uiNumPrimitivesA[auiLevel] = auiNumPrimitives; }
    void SetNumPrimitives(const unsigned int *, unsigned int);
    unsigned int GetWhichLevel(unsigned int) const;
    virtual void OnVisible(NiCullingProcess & kCuller);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
    static const unsigned int MAX_LEVELS;
    static const unsigned int SINGLE_LEVEL_MODE_FLAG;
protected:
    unsigned int uiNumPrimitivesA[3];  // 0x170
#ifdef BETAVERSION
public:
    static void SetMeshLODDebug(bool abVal);
    static bool QMeshLODDebugEnabled();
    void DebugTintGeometry(unsigned int aLODLevel);
#endif
};
