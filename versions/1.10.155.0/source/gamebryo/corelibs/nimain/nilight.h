#pragma once
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

class NiCloningProcess;
class NiLight;
class NiObject;
class NiRTTI;
class NiStream;

class NiLight : public NiAVObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiLight * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & stream);
    virtual void LinkObject(NiStream & stream);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & stream);
    virtual bool IsEqual(NiObject * pObject);
    NiLight();
    virtual ~NiLight();
    void SetDimmer(float fDimmer);
    float GetDimmer() const;
    void SetAmbientColor(const NiColor & color);
    const NiColor & GetAmbientColor() const;
    void SetDiffuseColor(const NiColor & color);
    const NiColor & GetDiffuseColor() const;
    void SetSpecularColor(const NiColor & color);
    const NiColor & GetSpecularColor() const;
    void SetModelBound(const NiBound & aBound);
    virtual void UpdateWorldBound();
    void * GetRendererData() const;
    void SetRendererData(void *);
    virtual NiLight * IsLight();
    static const NiRTTI ms_RTTI;
protected:
    NiColor m_kAmb;  // 0x120
    NiColor m_kDiff;  // 0x12c
    NiColor m_kSpec;  // 0x138
    float m_fDimmer;  // 0x144
    NiBound ModelBound;  // 0x150
    void * m_pvRendererData;  // 0x160
};
