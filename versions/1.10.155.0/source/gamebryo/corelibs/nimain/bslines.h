#pragma once
#include "gamebryo/corelibs/nimain/bsgeometry.h"

class BSLines;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSLines : public BSGeometry {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSLines * pkDest, NiCloningProcess & kCloning);
    BSLines();
    BSLines(void * apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount);
    virtual ~BSLines();
    unsigned int QLineCount() const;
    unsigned int QVertexCount() const;
    virtual BSLines * IsLinesGeom();
    static const NiRTTI ms_RTTI;
protected:
    unsigned short usLineCount;  // 0x160
    unsigned short usVertexCount;  // 0x162
};
