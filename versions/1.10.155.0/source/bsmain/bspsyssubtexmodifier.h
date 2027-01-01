#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSPSysSubTexModifier;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSPSysSubTexModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSPSysSubTexModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static NiObject *CreateObject();
protected:
    BSPSysSubTexModifier();
public:
    BSPSysSubTexModifier(const char *pcName, float afStartFrame, float afStartFrameFudge, float afEndFrame, float afLoopStartFrame, float afLoopStartFrameFudge, float afFrameCount, float afFrameCountFudge);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    static const NiRTTI ms_RTTI;
protected:
    float fStartFrame;
    float fStartFrameFudge;
    float fEndFrame;
    float fLoopStartFrame;
    float fLoopStartFrameFudge;
    float fFrameCount;
    float fFrameCountFudge;
};
