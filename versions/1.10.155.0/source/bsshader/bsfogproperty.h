#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/niplane.h"

class BSFogProperty;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSFogProperty : public NiFogProperty {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSFogProperty * pDest, NiCloningProcess & arCloneData);
    BSFogProperty();
    virtual ~BSFogProperty();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetDepth(float afDepth);
    void SetDistance(float afStart, float afEnd) {
        fStartDistance = afStart;
        fEndDistance = afEnd;
    }
    void SetPower(float afPower) { fPower = afPower; }
    void SetMaxFogAmount(float afClamp) { fClamp = afClamp; }
    void GetDistance(float & afStart, float & afEnd, float & afPower) {
        afStart = fStartDistance;
        afEnd = fEndDistance;
        afPower = fPower;
    }
    float GetMaxFogAmount() const { return fClamp; }
    void SetWaterDistance(float afStart, float afEnd) {
        fStartWaterDistance = afStart;
        fEndWaterDistance = afEnd;
    }
    void GetWaterDistance(float &, float &);
    float GetFogHeight() const;
    void SetFogHeight(float afHeight) { fHeight = afHeight; }
    void SetWaterColor(const NiColor & aColor) {
        kWaterColor.r = aColor.r;
        kWaterColor.g = aColor.g;
        kWaterColor.b = aColor.b;
    }
    const NiColor & GetWaterColor() const;
    bool GetFog() const;
    static const NiRTTI ms_RTTI;
protected:
    float fStartDistance;  // 0x48
    float fEndDistance;  // 0x4c
    float fStartWaterDistance;  // 0x50
    float fEndWaterDistance;  // 0x54
    NiPlane kPlane;  // 0x58
    float fFalloff;  // 0x68
    float fHeight;  // 0x6c
    NiColor kWaterColor;  // 0x70
    float fPower;  // 0x7c
    float fClamp;  // 0x80
};
