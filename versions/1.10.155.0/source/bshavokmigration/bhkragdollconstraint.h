#pragma once
#include "bshavokmigration/bhkconstraint.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkMatrix3f;
class hkRotationf;
class hkSerializableCinfo;
class hkVector4f;
class hkpConstraintData;
class hkpConstraintInstance;
class hkpConstraintMotor;
class hkpRigidBody;
template <class T> class NiTPrimitiveArray;

struct hkRagdollConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    static void ApplyScale(float afScale, hkpConstraintData *apInfo);
    void SetInWorldSpace(hkpRigidBody *apBodyA, hkpRigidBody *apBodyB, const hkVector4f &arPivot, const hkVector4f &arTwistAxisW, const hkVector4f &arPlaneAxisW);
    void SetInBodySpace(hkVector4f &arPivotInA, hkVector4f &arPivotInB, hkVector4f &arPlaneInA, hkVector4f &arPlaneInB, hkVector4f &arTwistInA, hkVector4f &arTwistInB);
    void SetConeMinAngle(float afVal);
    void SetPlaneMinAngle(float afVal);
    void SetPlaneMaxAngle(float afVal);
    void SetTwistMinAngle(float afVal);
    void SetTwistMaxAngle(float afVal);
    void SetMaxFrictionTorque(float afVal);
    void SetPivotInB(hkVector4f &arPivot);
    const hkVector4f &GetPivotInB();
};

class bhkRagdollConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkRagdollConstraint(const hkRagdollConstraintCinfo &arInfo);
    bhkRagdollConstraint() { ++iCount; }
    virtual ~bhkRagdollConstraint();
    hkRagdollConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkRagdollConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    static bhkRagdollConstraint *Getbhk(const hkpConstraintInstance *);
    void SetTargetFromRelativeFrame(const hkRotationf &);
    void GetTarget(hkMatrix3f &);
    hkpConstraintMotor *GetTwistMotor() const;
    void SetTwistMotor(hkpConstraintMotor *);
    hkpConstraintMotor *GetConeMotor() const;
    void SetConeMotor(hkpConstraintMotor *);
    hkpConstraintMotor *GetPlaneMotor() const;
    void SetPlaneMotor(hkpConstraintMotor *);
    bool GetMotorsActive() const;
    void SetMotorsActive(bool);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
