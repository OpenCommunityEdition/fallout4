#pragma once
#include "bshavokmigration/bhkconstraint.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkTransformf;
class hkVector4f;
class hkpConstraintData;
class hkpConstraintInstance;
template <class T> class NiTPrimitiveArray;

struct hkHingeConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    static void ApplyScale(float afScale, hkpConstraintData *apInfo);
    void SetInBodySpace(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &);
    void SetInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    hkVector4f &GetPivotInA();
    hkVector4f &GetPivotInB();
};

class bhkHingeConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkHingeConstraint(const hkHingeConstraintCinfo &arInfo);
    bhkHingeConstraint() { ++iCount; }
    virtual ~bhkHingeConstraint();
    hkHingeConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkHingeConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    static bhkHingeConstraint *Getbhk(const hkpConstraintInstance *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
