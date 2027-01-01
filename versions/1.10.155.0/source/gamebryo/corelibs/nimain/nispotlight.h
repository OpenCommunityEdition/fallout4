#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiSpotLight;
class NiStream;
class NiUpdateData;

class NiSpotLight : public NiPointLight {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiSpotLight *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    NiSpotLight();
    const NiPoint3 &GetWorldDirection() const;
    void SetSpotAngle(float);
    float GetSpotAngle() const;
    void SetInnerSpotAngle(float);
    float GetInnerSpotAngle() const;
    void SetSpotExponent(float);
    float GetSpotExponent() const;
protected:
    virtual void UpdateWorldData(NiUpdateData *apData);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 m_kWorldDir;
    float m_fOuterSpotAngle;
    float m_fInnerSpotAngle;
    float m_fSpotExponent;
};
