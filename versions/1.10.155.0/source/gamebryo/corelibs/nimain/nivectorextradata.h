#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiVectorExtraData;

class NiVectorExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiVectorExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiVectorExtraData();
public:
    NiVectorExtraData(const NiPoint3 pfVector4);
    NiVectorExtraData(const float *pfVector4);
    virtual ~NiVectorExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetValue(const NiPoint3 pfVector4);
    void SetValue(const float *pfVector4);
    const float *GetValue() const;
    const NiPoint3 GetValueVector3() const;
    void SetX(const float);
    void SetY(const float);
    void SetZ(const float);
    void SetW(const float);
    float GetX() const;
    float GetY() const;
    float GetZ() const;
    float GetW() const;
    static const NiRTTI ms_RTTI;
protected:
    float m_afVector[4];
};

#include "gamebryo/corelibs/nimain/nivectorextradata.inl"
