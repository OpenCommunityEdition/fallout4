#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSPSysLODModifier;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSPSysLODModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSPSysLODModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    BSPSysLODModifier();
public:
    BSPSysLODModifier(const char * pcName, float afBeginLODDist, float afEndLODDist, float afEndEmitScale, float afEndSizeScale);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    float QLODBeginDist() const { return fBeginLODDist; }
    float QLODEndDist() const { return fEndLODDist; }
    static const NiRTTI ms_RTTI;
protected:
    float fBeginLODDist;  // 0x30
    float fEndLODDist;  // 0x34
    float fEndEmitScale;  // 0x38
    float fEndSizeScale;  // 0x3c
};
