#pragma once
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSMultiBound;
class NiCloningProcess;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSMultiBound : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSMultiBound *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSMultiBound();
    virtual ~BSMultiBound();
    static unsigned int QFrameCount();
    static void IncFrameCount();
    unsigned int QBoundFrameCount() { return uiBoundFrameCount; }
    void IncBoundFrameCount();
    BSMultiBoundShape::BSMBCullResult QCullResult() {
        if (spShape)
            return spShape->QCullResult();
        return BSMultiBoundShape::BS_CULL_UNTESTED;
    }
    BSMultiBoundShape *QShape() const { return spShape; }
    void SetShape(BSMultiBoundShape *apShape) { spShape = apShape; }
    bool GetPointWithin(const NiPoint3 &aPoint) const;
    float QMultiBoundRadius() {
        if (spShape)
            return spShape->QMultiBoundRadius();
        return 0.0f;
    }
    static const NiRTTI ms_RTTI;
protected:
    static unsigned int uiFrameCount;
    unsigned int uiBoundFrameCount;
    NiPointer<BSMultiBoundShape> spShape;
};
