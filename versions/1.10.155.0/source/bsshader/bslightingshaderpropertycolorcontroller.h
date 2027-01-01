#pragma once
#include "gamebryo/corelibs/nianimation/nipoint3interpcontroller.h"

class BSLightingShaderPropertyColorController;
class NiCloningProcess;
class NiColor;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSLightingShaderPropertyColorController : public NiPoint3InterpController {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSLightingShaderPropertyColorController * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSLightingShaderPropertyColorController();
    virtual void Update(NiUpdateData & UpdateData);
    unsigned int QType() const { return uiType; }
    void SetType(unsigned int auiType) { uiType = auiType; }
    static void InitSDM();
    virtual const char * GetCtlrID();
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET * pkTarget) const;
    virtual void GetTargetPoint3Value(NiPoint3 & kValue);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
    NiColor * QTarget() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    static unsigned int uiOffsetTableA[2];
    unsigned int uiType;  // 0x50
};
