#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nianimation/niblendboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

class NiBlendInterpolator;
class NiBoolInterpolator;
class NiCloningProcess;
class NiFloatInterpolator;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPSysEmitterCtlr;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
protected:
    virtual void SetTargetData();
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysEmitterCtlr *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysEmitterCtlr();
public:
    NiPSysEmitterCtlr(const char *pcModifierName);
    virtual void Stop();
    virtual void Update(NiUpdateData &UpdateData);
    NiFloatInterpolator *GetBirthRateInterpolator() const;
    NiBoolInterpolator *GetEmitterActiveInterpolator() const;
    void SetBirthRateInterpolator(NiFloatInterpolator *);
    void SetEmitterActiveInterpolator(NiBoolInterpolator *);
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual void ResetTimeExtrema();
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char *GetInterpolatorID(unsigned short usIndex);
    virtual unsigned short GetInterpolatorIndex(const char *pcID) const;
    virtual NiInterpolator *GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator *pkInterpolator, unsigned short usIndex);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
    virtual void ProcessClone(NiCloningProcess &kCloning);
    static unsigned short QLimitParticles() { return sLimitParticlesS; }
    static void SetParticlesLimit(unsigned short asLimit) { sLimitParticlesS = asLimit; }
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterp, unsigned short usIndex) const;
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
    virtual bool TargetIsRequiredType() const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
    void EmitParticles(float fTime, float fCurTime, float fLastTime, float fEmitStart, float fEmitStop, float fBirthRate);
public:
    static const NiRTTI ms_RTTI;
protected:
    static const char *ms_pcBirthRate;
    static const char *ms_pcEmitterActive;
    static unsigned short sLimitParticlesS;
    NiPointer<NiInterpolator> m_spEmitterActiveInterpolator;
    NiInterpolator *m_pkLastBirthRateInterpolator;
    float m_fLastScaledTime;
    float fFracParticle;
    bool m_bLastActive;
};

#include "gamebryo/corelibs/niparticle/nipsysemitterctlr.inl"
