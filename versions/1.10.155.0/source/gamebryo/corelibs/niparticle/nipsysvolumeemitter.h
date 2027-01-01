#pragma once
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysVolumeEmitter;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;

class NiPSysVolumeEmitter : public NiPSysEmitter {
public:
    virtual void SetEmitterObj(NiAVObject *pkEmitterObj) { m_pkEmitterObj = pkEmitterObj; }
protected:
    virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform &, NiPoint3 &, NiPoint3 &) = 0;
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiPSysVolumeEmitter *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    NiAVObject *GetEmitterObj() const { return m_pkEmitterObj; }
    virtual void ProcessClone(NiCloningProcess &kCloning);
protected:
    NiPSysVolumeEmitter();
    NiPSysVolumeEmitter(const char *pcName, NiAVObject *pkEmitterObj, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
public:
    virtual void ComputeInitialPositionAndVelocity(NiPoint3 &kPosition, NiPoint3 &kVelocity);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *m_pkEmitterObj;
};
