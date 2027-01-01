#pragma once
#include "bshavokmigration/bhkconstraint.h"
#include "havok/physics2012/dynamics/constraint/malleable/hkpmalleableconstraintdata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkpConstraintData;
class hkpConstraintInstance;
template <class T> class NiTPrimitiveArray;

class ahkpMalleableConstraintData : public hkpMalleableConstraintData {
public:
    ahkpMalleableConstraintData() {}
    void SetChild(hkpConstraintData *apData);
    hkpConstraintData *GetChild() { return m_constraintData; }
};

struct hkMalleableConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    static void ApplyScale(float afScale, hkpConstraintData *apInfo);
    void SetWrappedConstraintData(hkpConstraintData *apData);
    hkpConstraintData *GetWrappedConstraintData();
    void SetWrappedConstraint(hkConstraintCinfo *apCon);
    void SetStrength(float afStrength);
    float GetStrength();
};

class bhkMalleableConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkMalleableConstraint(const hkMalleableConstraintCinfo &arInfo);
    bhkMalleableConstraint() { ++iCount; }
    virtual ~bhkMalleableConstraint();
    hkMalleableConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkMalleableConstraintCinfo &>(CreateCinfo(bc));
    }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    static NiObject *CreateObject();
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    hkpConstraintData *GetChildData();
    static bhkMalleableConstraint *Getbhk(const hkpConstraintInstance *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
