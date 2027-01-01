#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class BSFixedString;
class BSInvMarker;
class InvMarkerData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class InvMarkerData {
public:
    InvMarkerData(const InvMarkerData &aMark) : fScale(aMark.fScale), usXRot(aMark.usXRot), usYRot(aMark.usYRot), usZRot(aMark.usZRot) {}
    InvMarkerData() : fScale(1.0f), usXRot(0), usYRot(0), usZRot(0) {}
    ~InvMarkerData() {}
    const InvMarkerData & operator=(const InvMarkerData & aMark) {
        usXRot = aMark.usXRot;
        usYRot = aMark.usYRot;
        usZRot = aMark.usZRot;
        fScale = aMark.fScale;
        return *this;
    }
    float QXRot() const { return static_cast<float>(usXRot) * 0.001f; }
    float QYRot() const { return static_cast<float>(usYRot) * 0.001f; }
    float QZRot() const { return static_cast<float>(usZRot) * 0.001f; }
    float QScale() const { return fScale; }
    unsigned short ClampRotation(float afRot);
    void SetXRot(float afRot);
    void SetYRot(float afRot);
    void SetZRot(float afRot);
    void SetScale(float afScale);
    void LoadBinary(NiStream &arStream);
    void SaveBinary(NiStream &arStream);
protected:
    float fScale;
    unsigned short usXRot;
    unsigned short usYRot;
    unsigned short usZRot;
};

class BSInvMarker : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSInvMarker *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSInvMarker();
    virtual ~BSInvMarker();
    static const BSFixedString &Tag() { return TagS; }
    const InvMarkerData &QMark() const;
    void SetMark(const InvMarkerData &arMark) { Mark = arMark; }
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    InvMarkerData Mark;
};
