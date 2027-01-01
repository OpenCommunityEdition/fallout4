#pragma once
#include "gamebryo/corelibs/nimain/bsgeometry.h"

class BSLines;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSLines : public BSGeometry {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSLines *pkDest, NiCloningProcess &kCloning);
    BSLines();
    BSLines(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount);
    virtual ~BSLines();
    unsigned int QLineCount() const { return usLineCount; }
    unsigned int QVertexCount() const;
    virtual BSLines *IsLinesGeom() { return this; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    unsigned short usLineCount;
    unsigned short usVertexCount;
};
