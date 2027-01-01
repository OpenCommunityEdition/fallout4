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
    InvMarkerData(const InvMarkerData & aMark);
    InvMarkerData();
    ~InvMarkerData();
    const InvMarkerData & operator=(const InvMarkerData & aMark);
    float QXRot() const;
    float QYRot() const;
    float QZRot() const;
    float QScale() const;
    unsigned short ClampRotation(float afRot);
    void SetXRot(float afRot);
    void SetYRot(float afRot);
    void SetZRot(float afRot);
    void SetScale(float afScale);
    void LoadBinary(NiStream & arStream);
    void SaveBinary(NiStream & arStream);
protected:
    float fScale;  // 0x0
    unsigned short usXRot;  // 0x4
    unsigned short usYRot;  // 0x6
    unsigned short usZRot;  // 0x8
};

class BSInvMarker : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSInvMarker * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSInvMarker();
    virtual ~BSInvMarker();
    static const BSFixedString & Tag();
    const InvMarkerData & QMark() const;
    void SetMark(const InvMarkerData & arMark);
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const BSFixedString TagS;
    InvMarkerData Mark;  // 0x18
};
