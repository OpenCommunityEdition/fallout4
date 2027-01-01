#pragma once
#include "bsmain/bssubindextrishape.h"

class BSSubIndexLandTriShape;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;

class BSSubIndexLandTriShape : public BSSubIndexTriShape {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *);
#endif
    void CopyMembers(BSSubIndexLandTriShape *, NiCloningProcess &);
    BSSubIndexLandTriShape();
    virtual ~BSSubIndexLandTriShape();
    void SetSegment(unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int QMaskForSegment(unsigned int) const;
    virtual void OnVisible(NiCullingProcess &);
    static void SetSystemSingleDraw(bool);
    static bool QSystemSingleDraw();
    static const NiRTTI ms_RTTI;
protected:
    static bool bForceSingleDraw;
    unsigned int *puiTextureMask;
};
