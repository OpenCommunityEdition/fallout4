#pragma once
#include "bshavokmigration/bhkunaryaction.h"
#include "bshavokmigration/hkpstickycontactaction.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkpAction;
template <class T> class NiTPrimitiveArray;

class StickyRandomProperties {
public:
    StickyRandomProperties(float afStickTimeMin, float afStickTimeMax, float afStretchLenMin, float afStretchLenMax);
    StickyRandomProperties();
    bool operator==(const StickyRandomProperties &arRHS) const;
    bool operator!=(const StickyRandomProperties &arRHS) const;
    float fStickTimeMin;
    float fStickTimeMax;
    float fStretchLenMin;
    float fStretchLenMax;
};

class StickyInitializationParam : public NiRefObject {
public:
    StickyInitializationParam(float afStickTimeMin, float afStickTimeMax, float afStretchLenMin, float afStretchLenMax);
    StickyInitializationParam();
    StickyRandomProperties Properties;
};

struct hkStickyContactActionCinfo : public hkUnaryActionCinfo {
    hkStickyContactActionCinfo();
    void WriteCInfo(NiStream &arStream) const;
    StickyRandomProperties RandomInitializationParam;
    float fStretchSpdMin;
    float fStretchSpdMax;
    float fGravityFactor;
    bool bStayInPlace;
    bool bStretch;
    bool bUseAnchorBody;
};

class bhkStickyContactAction : public bhkUnaryAction {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkStickyContactAction(const hkStickyContactActionCinfo &arInfo);
    bhkStickyContactAction();
    virtual ~bhkStickyContactAction();
    hkpStickyContactAction *Gethk() const { return static_cast<hkpStickyContactAction *>(phkObject); }
    hkpStickyContactAction *operator*() const { return Gethk(); }
    hkStickyContactActionCinfo &GetCinfo() {
        bool bResult;
        return static_cast<hkStickyContactActionCinfo &>(CreateCinfo(bResult));
    }
    static bhkStickyContactAction *Getbhk(const hkpAction *);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual unsigned int QCinfoSize() const;
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool IsEqual(NiObject *apObject);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    void SetRandomInitProperties(const StickyRandomProperties &arProps);
protected:
    void CopyCinfo(hkStickyContactActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
protected:
    NiPointer<StickyInitializationParam> spInitializationParams;
};
