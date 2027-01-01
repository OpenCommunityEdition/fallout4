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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiLight *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    NiLight();
    virtual ~NiLight();
    void SetDimmer(float fDimmer) { m_fDimmer = fDimmer; }
    float GetDimmer() const { return m_fDimmer; }
    void SetAmbientColor(const NiColor &color) {
        m_kAmb.r = color.r;
        m_kAmb.g = color.g;
        m_kAmb.b = color.b;
    }
    const NiColor &GetAmbientColor() const { return m_kAmb; }
    void SetDiffuseColor(const NiColor &color) {
        m_kDiff.r = color.r;
        m_kDiff.g = color.g;
        m_kDiff.b = color.b;
    }
    const NiColor &GetDiffuseColor() const { return m_kDiff; }
    void SetSpecularColor(const NiColor &color) {
        m_kSpec.r = color.r;
        m_kSpec.g = color.g;
        m_kSpec.b = color.b;
    }
    const NiColor &GetSpecularColor() const { return m_kSpec; }
    void SetModelBound(const NiBound &aBound);
    virtual void UpdateWorldBound();
    void *GetRendererData() const;
    void SetRendererData(void *);
    virtual NiLight *IsLight();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    NiBound ModelBound;
    void *m_pvRendererData;
};

#include "gamebryo/corelibs/nimain/nilight.inl"
