#pragma once
#include "gamebryo/corelibs/nimain/nilight.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiPointLight;
class NiRTTI;
class NiStream;

class NiPointLight : public NiLight {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPointLight *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static NiObject *CreateObject();
    NiPointLight();
    const NiPoint3 &GetWorldLocation() const { return m_kWorld.m_Translate; }
    void SetConstantAttenuation(float fC);
    float GetConstantAttenuation() const;
    void SetLinearAttenuation(float fL);
    float GetLinearAttenuation() const;
    void SetQuadraticAttenuation(float fQ);
    float GetQuadraticAttenuation() const;
    void SetAnimOffsets(float afOffset0, float afOffset1, float afOffset2) {
        fAnimOffset[0] = afOffset0;
        fAnimOffset[1] = afOffset1;
        fAnimOffset[2] = afOffset2;
    }

    void GetAnimOffsets(float &afOffset0, float &afOffset1, float &afOffset2) {
        afOffset0 = fAnimOffset[0];
        afOffset1 = fAnimOffset[1];
        afOffset2 = fAnimOffset[2];
    }

    static const NiRTTI ms_RTTI;
protected:
    float m_fAtten0;
    float m_fAtten1;
    float m_fAtten2;
    float fAnimOffset[3];
};

#include "gamebryo/corelibs/nimain/nipointlight.inl"
