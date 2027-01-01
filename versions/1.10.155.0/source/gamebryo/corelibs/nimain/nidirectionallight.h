#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiCloningProcess;
class NiDirectionalLight;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiDirectionalLight : public NiLight {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiDirectionalLight *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    NiDirectionalLight();
    const NiPoint3 &GetWorldDirection() const;
    const NiColor &GetEffectColor() const { return kEffectColor; }
    void SetEffectColor(const NiColor &aColor) { kEffectColor = aColor; }
protected:
    virtual void UpdateWorldData(NiUpdateData *apData);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 m_kWorldDir;
    NiColor kEffectColor;
};

#include "gamebryo/corelibs/nimain/nidirectionallight.inl"
