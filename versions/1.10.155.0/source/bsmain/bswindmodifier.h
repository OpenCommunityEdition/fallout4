#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSWindModifier;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSWindModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSWindModifier * apDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSWindModifier();
    void SetStrength(float afStrength) { fStrength = afStrength; }
    float QStrength() { return fStrength; }
    static void SetDir(const NiPoint3 &);
    static const NiPoint3 & QDir();
    static void SetWind(float afSpeed, float afAngle);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    static const NiRTTI ms_RTTI;
    static const char * pName;
protected:
    static NiPoint3 WindDir;
    float fStrength;  // 0x30
};
