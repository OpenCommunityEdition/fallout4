#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkbinaryaction.h"
#include "bshavokmigration/bhkmigrationconvert.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkVector4f;
class hkpAction;
class hkpDashpotAction;
class hkpRigidBody;
template <class T> class NiTPrimitiveArray;

struct hkDashpotActionCinfo : public hkBinaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkDashpotActionCinfo();
    void setInWorldSpace(hkpRigidBody *, hkpRigidBody *, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(hkpRigidBody *, hkpRigidBody *, const hkVector4f &, const hkVector4f &);
    void WriteCInfo(NiStream &arStream) const;
    __declspec(align(16)) bhkVector4 m_pivotA;
    bhkVector4 m_pivotB;
    float m_strength;
    float m_damping;
};

class bhkDashpotAction : public bhkBinaryAction {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkDashpotAction(const hkDashpotActionCinfo &);
    bhkDashpotAction();
    virtual ~bhkDashpotAction();
    hkpDashpotAction *Gethk() const;
    hkpDashpotAction *operator*() const;
    hkDashpotActionCinfo &GetCinfo();
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    const hkVector4f &GetPointA();
    const hkVector4f &GetPointB();
    void GetPoints(hkVector4f &arA, hkVector4f &arB);
    float GetStrength();
    float GetDamping();
    const hkVector4f &GetImpulse();
    void SetStrength(float);
    void SetDamping(float);
    static bhkDashpotAction *Getbhk(const hkpAction *);
protected:
    void CopyCinfo(hkDashpotActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
