#pragma once
#include "gamebryo/corelibs/nimain/bsgeometry.h"

class BSTriShape;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSTriShape : public BSGeometry {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSTriShape * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSTriShape();
    BSTriShape(void * apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSTriShape();
    unsigned int QTriangleCount() const;
    unsigned int QVertexCount() const;
    void SetVertexCount(unsigned int auiCount);
    void SetTriangleCount(unsigned int auiCount);
    virtual BSTriShape * IsTriShape();
    static const NiRTTI ms_RTTI;
protected:
    unsigned int TriangleCount;  // 0x160
    unsigned short VertexCount;  // 0x164
};
