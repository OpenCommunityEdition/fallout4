#pragma once
#include "bshavokmigration/bhkconstraint.h"
#include "havok/physics2012/dynamics/constraint/breakable/hkpbreakableconstraintdata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkpConstraintData;
class hkpConstraintInstance;
template <class T> class NiTPrimitiveArray;

class ahkpBreakableConstraintData : public hkpBreakableConstraintData {
public:
    ahkpBreakableConstraintData() {}
    void SetChild(hkpConstraintData *apData);
    hkpConstraintData *GetChild() { return m_constraintData; }
};

struct hkBreakableConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    void SetWrappedConstraintData(hkpConstraintData *apData);
    hkpConstraintData *GetWrappedConstraintData();
    void SetWrappedConstraint(hkConstraintCinfo *);
    void SetThreshold(float afValue);
    void SetRemoveWhenBroken(bool abTF);
    float GetThreshold();
    bool GetRemoveWhenBroken();
};

class bhkBreakableConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkBreakableConstraint(const hkBreakableConstraintCinfo &);
    bhkBreakableConstraint() { ++iCount; }
    virtual ~bhkBreakableConstraint();
    hkBreakableConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkBreakableConstraintCinfo &>(CreateCinfo(bc));
    }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    static NiObject *CreateObject();
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    hkpConstraintData *GetChildData();
    static bhkBreakableConstraint *Getbhk(const hkpConstraintInstance *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
