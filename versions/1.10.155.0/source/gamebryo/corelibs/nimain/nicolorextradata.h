#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiColor;
class NiColorExtraData;
class NiObject;
class NiRTTI;
class NiStream;

class NiColorExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiColorExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiColorExtraData();
public:
    NiColorExtraData(const NiColor kColorA);
    NiColorExtraData(const NiColorA kColorA);
    virtual ~NiColorExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetValue(const NiColor kColorA);
    void SetValue(const NiColorA kColorA);
    const NiColorA GetValue() const;
    const NiColor GetValueColor3() const;
    void SetRed(const float);
    void SetGreen(const float);
    void SetBlue(const float);
    void SetAlpha(const float);
    float GetRed() const;
    float GetGreen() const;
    float GetBlue() const;
    float GetAlpha() const;
    static const NiRTTI ms_RTTI;
protected:
    NiColorA m_kColorA;
};

#include "gamebryo/corelibs/nimain/nicolorextradata.inl"
