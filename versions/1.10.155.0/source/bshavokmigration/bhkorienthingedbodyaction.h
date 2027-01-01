#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "bshavokmigration/hkorienthingedbodyaction.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkVector4f;
class hkpAction;
template <class T> class NiTPrimitiveArray;

struct hkOrientHingedBodyActionCinfo : public hkUnaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkOrientHingedBodyActionCinfo() : fStrength(0.5f), fDamping(0.1f) {
        HingeAxisLS = hkVector4f::getZero();
        ForwardLS = hkVector4f::getZero();
    }
    void WriteCInfo(NiStream &arStream) const;
    hkVector4f HingeAxisLS;
    hkVector4f ForwardLS;
    float fStrength;
    float fDamping;
};

class bhkOrientHingedBodyAction : public bhkUnaryAction {
public:
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkOrientHingedBodyAction(const hkOrientHingedBodyActionCinfo &arInfo);
    bhkOrientHingedBodyAction();
    virtual ~bhkOrientHingedBodyAction();
    hkOrientHingedBodyAction *Gethk() const { return static_cast<hkOrientHingedBodyAction *>(phkObject); }
    hkOrientHingedBodyAction *operator*() const { return Gethk(); }
    hkOrientHingedBodyActionCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkOrientHingedBodyActionCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void SetTargetDir(const hkVector4f &);
    void SetEnabled(bool);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkOrientHingedBodyActionCinfo); }
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    static bhkOrientHingedBodyAction *Getbhk(const hkpAction *);
protected:
    void CopyCinfo(hkOrientHingedBodyActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
