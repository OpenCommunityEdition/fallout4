#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSPSysInheritVelocityModifier;
class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiRTTI;
class NiStream;

class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSPSysInheritVelocityModifier * apDest, NiCloningProcess & arCloning);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSPSysInheritVelocityModifier();
    virtual ~BSPSysInheritVelocityModifier();
    void SetEmitter(NiAVObject * apEmitter);
    void SetChanceToInherit(float);
    void SetVelocityMultiplier(float);
    void SetVelocityVariation(float);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    virtual void HandleReset();
    virtual void ProcessClone(NiCloningProcess & arCloning);
    static const NiRTTI ms_RTTI;
private:
    NiAVObject * pEmitter;  // 0x30
    NiPoint3 PreviousPosition;  // 0x38
    NiPoint3 CurrentVelocity;  // 0x44
    float fPreviousUpdateTime;  // 0x50
    float fChanceToInherit;  // 0x54
    float fVelocityMultiplier;  // 0x58
    float fVelocityVariation;  // 0x5c
};
