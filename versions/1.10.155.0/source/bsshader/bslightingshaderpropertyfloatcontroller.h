#pragma once
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"

class BSLightingShaderPropertyFloatController;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSLightingShaderPropertyFloatController : public NiFloatInterpController {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSLightingShaderPropertyFloatController * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSLightingShaderPropertyFloatController();
    virtual void Update(NiUpdateData & UpdateData);
    unsigned int QType() const { return uiType; }
    void SetType(unsigned int auiType) { uiType = auiType; }
    static void InitSDM();
    virtual const char * GetCtlrID();
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET * pkTarget) const;
    virtual void GetTargetFloatValue(float & fValue);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
    float * QTarget() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    static unsigned int uiFloatOffsetTableA[24];
    unsigned int uiType;  // 0x50
};
