#pragma once
#include "bshavokmigration/bhkconstraint.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkTransformf;
class hkVector4f;
class hkpConstraintData;
class hkpConstraintInstance;
class hkpConstraintMotor;
class hkpEntity;
template <class T> class NiTPrimitiveArray;

struct hkLimitedHingeConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    static void ApplyScale(float afScale, hkpConstraintData *apInfo);
    void SetInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    void SetInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void SetMaxFrictionTorque(float);
    void SetMaxAngularLimit(float);
    void SetMinAngularLimit(float);
    hkVector4f &GetPivotInA();
    hkVector4f &GetPivotInB();
};

class bhkLimitedHingeConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkLimitedHingeConstraint(const hkLimitedHingeConstraintCinfo &arInfo);
    bhkLimitedHingeConstraint() { ++iCount; }
    virtual ~bhkLimitedHingeConstraint();
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint() { return this; }
    hkLimitedHingeConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkLimitedHingeConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    void SetMaxFrictionTorque(float);
    void SetMaxAngularLimit(float);
    void SetMinAngularLimit(float);
    float GetMaxFrictionTorque();
    float GetMaxAngularLimit();
    void SetMotor(hkpConstraintMotor *);
    hkpConstraintMotor *GetMotor();
    bool IsMotorActive();
    void SetMotorActive(bool);
    float GetMotorTargetAngle();
    void SetMotorTargetAngle(float);
    float GetMinAngularLimit();
    static bhkLimitedHingeConstraint *Getbhk(const hkpConstraintInstance *);
    virtual void SetEntityB(hkpEntity *apEntity);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
