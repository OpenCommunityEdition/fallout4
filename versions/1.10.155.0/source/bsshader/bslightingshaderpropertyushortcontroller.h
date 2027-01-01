#pragma once
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"

class BSLightingShaderPropertyUShortController;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSLightingShaderPropertyUShortController : public NiFloatInterpController {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSLightingShaderPropertyUShortController * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    BSLightingShaderPropertyUShortController();
    virtual void Update(NiUpdateData &);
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
    unsigned short * QTarget() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    static unsigned int uiUShortOffsetTableA[2];
    unsigned int uiType;  // 0x50
};
