#pragma once
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGeometrySegmentData;
class BSSubIndexTriShape;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
template <class T> class BSScrapArray;
namespace BSGraphics { class IndexBuffer; }

class BSSubIndexTriShape : public BSTriShape {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSSubIndexTriShape *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static NiObject *CreateObject();
protected:
    BSSubIndexTriShape();
public:
    BSSubIndexTriShape(unsigned int auiTriangleCount, unsigned int auiSegmentCount, unsigned int auiVertexCount);
    BSSubIndexTriShape(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiSegmentCount);
    virtual ~BSSubIndexTriShape();
    void KillCustomIndexBuffer();
    virtual BSGraphics::IndexBuffer * GetCustomIndexBuffer() const { return pCustomIndexBuffer; }
    unsigned int QNumCustomIndices() const { return uiNumCustomIndices; }
    virtual BSGeometrySegmentData *GetSegmentData() const { return spSegmentData; }
    virtual BSSubIndexTriShape * IsSubIndexTriShape() { return this; }
    virtual void SetSegmentData(BSGeometrySegmentData *apData);
    static void SetSystemDisabled(bool abDisable) { bDisableSegmentedTriShapes = abDisable; }
    static bool QSystemDisabled() { return bDisableSegmentedTriShapes; }
    void AdjustSegmentData(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, const unsigned int auiNumPrimitives, const bool abDisableAllOtherSegments);
    void CreateCustomIndexBuffer(BSScrapArray<unsigned short> &arBuffer);
    void SetCustomIndexBuffer(const unsigned int aNewNumCustomIndices, BSGraphics::IndexBuffer &arNewCustomIndexBuffer);
    static const NiRTTI ms_RTTI;
protected:
    static bool bDisableSegmentedTriShapes;
    NiPointer<BSGeometrySegmentData> spSegmentData;
    BSGraphics::IndexBuffer *pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
};
