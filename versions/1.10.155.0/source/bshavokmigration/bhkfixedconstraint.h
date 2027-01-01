#pragma once
#include "bshavokmigration/bhkgenericconstraint.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkConstraint;
class hkSerializableCinfo;
class hkTransformf;
class hkpConstraintData;
class hkpConstraintInstance;
template <class T> class NiTPrimitiveArray;

struct hkFixedConstraintCinfo : public hkGenericConstraintCinfo {
    hkFixedConstraintCinfo(bool abConstrainAngularDOF) :
        RefPivotIndex(0),
        RefAngularBasisIndex(0),
        bConstrainAngularDOF(abConstrainAngularDOF) {
    }
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    void SetTransformInRef(const hkTransformf &arTrans);
    void Fix(const hkTransformf &arPoint);
    int RefPivotIndex;
    int RefAngularBasisIndex;
    bool bConstrainAngularDOF;
};

class bhkFixedConstraint : public bhkGenericConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkFixedConstraint(const hkFixedConstraintCinfo &arInfo);
    bhkFixedConstraint() { ++iCount; }
    virtual ~bhkFixedConstraint();
    hkFixedConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkFixedConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    static bhkConstraint *FixConstraint(bhkConstraint *apConstraint, float afStrength, bool abConstrainAngularDOF);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 56; }
    static bhkFixedConstraint *Getbhk(const hkpConstraintInstance *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
