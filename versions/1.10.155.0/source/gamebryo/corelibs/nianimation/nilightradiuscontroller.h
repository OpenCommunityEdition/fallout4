#pragma once
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"

class NiCloningProcess;
class NiLightRadiusController;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiLightRadiusController : public NiFloatInterpController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiLightRadiusController *apDest, NiCloningProcess &arCloning);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
private:
    NiLightRadiusController(const NiLightRadiusController &);
public:
    NiLightRadiusController();
    virtual ~NiLightRadiusController();
    virtual void Update(NiUpdateData &arUpdateData);
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET *apTarget) const;
    virtual void GetTargetFloatValue(float &arfValue);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
private:
    NiLightRadiusController &operator=(const NiLightRadiusController &);
public:
    static const NiRTTI ms_RTTI;
};
