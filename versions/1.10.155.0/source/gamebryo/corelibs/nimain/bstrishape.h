#pragma once
#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"

#undef BS_FILE
#ifdef BS_ALT_BSTRISHAPE   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Gamebryo\\CoreLibs\\NiMain/BSTriShape.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\BSTriShape.h"
#endif

class BSTriShape;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSTriShape : public BSGeometry {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSTriShape *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    BSTriShape();
    BSTriShape(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSTriShape();
    unsigned int QTriangleCount() const { return TriangleCount; }
    unsigned int QVertexCount() const { return VertexCount; }
    void SetVertexCount(unsigned int auiCount) {
        BSASSERT(43, auiCount < 0xFFFF, "Too many verts.");
        VertexCount = auiCount;
    }
    void SetTriangleCount(unsigned int auiCount) { TriangleCount = auiCount; }
    virtual BSTriShape *IsTriShape() { return this; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned int GetRenderableTris(unsigned int) { return TriangleCount; }
#endif
    static const NiRTTI ms_RTTI;
protected:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};
