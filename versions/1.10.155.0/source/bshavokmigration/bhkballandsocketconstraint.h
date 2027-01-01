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

struct hkBallAndSocketConstraintCinfo : public hkConstraintCinfo {
    void setInWorldSpace(hkpRigidBody *, hkpRigidBody *, const hkVector4f &);
    void setInBodySpace(hkpRigidBody *, hkpRigidBody *, const hkVector4f &, const hkVector4f &);
    void GetPivotInA(hkVector4f &);
    void GetPivotInB(hkVector4f &);
    void SetPivotInB(hkVector4f &);
    static void ApplyScale(float afScale, hkpConstraintData *apInfo);
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
};

class bhkBallAndSocketConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkBallAndSocketConstraint(const hkBallAndSocketConstraintCinfo &arInfo);
    bhkBallAndSocketConstraint() { ++iCount; }
    virtual ~bhkBallAndSocketConstraint();
    hkBallAndSocketConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkBallAndSocketConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    virtual void LoadBinary(NiStream &arStream);
    static bhkBallAndSocketConstraint *Getbhk(const hkpConstraintInstance *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
