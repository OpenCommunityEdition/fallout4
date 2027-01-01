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
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSPSysSubTexModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    BSPSysSubTexModifier();
public:
    BSPSysSubTexModifier(const char * pcName, float afStartFrame, float afStartFrameFudge, float afEndFrame, float afLoopStartFrame, float afLoopStartFrameFudge, float afFrameCount, float afFrameCountFudge);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    static const NiRTTI ms_RTTI;
protected:
    float fStartFrame;  // 0x30
    float fStartFrameFudge;  // 0x34
    float fEndFrame;  // 0x38
    float fLoopStartFrame;  // 0x3c
    float fLoopStartFrameFudge;  // 0x40
    float fFrameCount;  // 0x44
    float fFrameCountFudge;  // 0x48
};
