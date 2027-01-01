#pragma once
#include "bshavokmigration/bhkconstraint.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkVector4f;
class hkpConstraintData;
class hkpConstraintInstance;
class hkpRigidBody;
template <class T> class NiTPrimitiveArray;

struct hkRagdollLimitsConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    void SetInWorldSpace(hkpRigidBody *apBodyA, hkpRigidBody *apBodyB, const hkVector4f &arTwistAxisW, const hkVector4f &arPlaneAxisW);
    void SetInBodySpace(hkVector4f &arPlaneInA, hkVector4f &arPlaneInB, hkVector4f &arTwistInA, hkVector4f &arTwistInB);
    void SetConeMinAngle(float afVal);
    void SetPlaneMinAngle(float afVal);
    void SetPlaneMaxAngle(float afVal);
    void SetTwistMinAngle(float afVal);
    void SetTwistMaxAngle(float afVal);
    void SetMaxFrictionTorque(float);
};

class bhkRagdollLimitsConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkRagdollLimitsConstraint(const hkRagdollLimitsConstraintCinfo &);
    bhkRagdollLimitsConstraint() { ++iCount; }
    virtual ~bhkRagdollLimitsConstraint();
    hkRagdollLimitsConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkRagdollLimitsConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    static bhkRagdollLimitsConstraint *Getbhk(const hkpConstraintInstance *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
