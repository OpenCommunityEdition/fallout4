#pragma once
#include "gamebryo/corelibs/nimain/nitrishape.h"

class BSLODTriShape;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTriShapeData;

class BSLODTriShape : public NiTriShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSLODTriShape *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    BSLODTriShape();
    BSLODTriShape(NiTriShapeData *apData, const unsigned int *const apuiNumPrimitives);
    unsigned int GetPrimitiveCount() const;
    unsigned int GetStartIndex(unsigned int aLodLevel) const;
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    unsigned int QNumPrimitivesAtLevel(unsigned int auiLevel) const { return uiNumPrimitivesA[auiLevel]; }
    void SetNumPrimitives(const unsigned int *, unsigned int);
    unsigned int GetWhichLevel(unsigned int) const;
    static const NiRTTI ms_RTTI;
    static const unsigned int MAX_LEVELS;
    static const unsigned int SINGLE_LEVEL_MODE_FLAG;
protected:
    unsigned int uiNumPrimitivesA[3];
};
