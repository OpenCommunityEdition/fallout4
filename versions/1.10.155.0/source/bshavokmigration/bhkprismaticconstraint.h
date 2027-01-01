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
class hkpConstraintMotor;
template <class T> class NiTPrimitiveArray;

struct hkPrismaticConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    void SetMaxFrictionForce(float);
    void SetMinLinearLimit(float);
    void SetMaxLinearLimit(float);
    hkVector4f &GetPivotInB() const;
    void SetInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void SetMotor(hkpConstraintMotor *);
    hkpConstraintMotor *GetMotor() const;
};

class bhkPrismaticConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkPrismaticConstraint(const hkPrismaticConstraintCinfo &);
    bhkPrismaticConstraint() { ++iCount; }
    virtual ~bhkPrismaticConstraint();
    hkPrismaticConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkPrismaticConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    virtual void Init(const hkSerializableCinfo &arInfo);
    static bhkPrismaticConstraint *Getbhk(const hkpConstraintInstance *);
    void SetMotor(hkpConstraintMotor *);
    hkpConstraintMotor *GetMotor() const;
    void SetMotorTargetPosition(float);
    float GetMotorTargetPosition();
    void SetMotorActive(bhkConstraint *, bool);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
