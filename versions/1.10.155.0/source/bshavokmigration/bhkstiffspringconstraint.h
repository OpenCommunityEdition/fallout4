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
template <class T> class NiTPrimitiveArray;

struct hkStiffSpringConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    void SetPivotInA(const hkVector4f &);
    void SetPivotInB(const hkVector4f &);
    const hkVector4f &GetPivotInA();
    const hkVector4f &GetPivotInB();
    void SetInBodySpace(const hkVector4f &, const hkVector4f &, float);
    void SetSpringLength(float);
};

class bhkStiffSpringConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkStiffSpringConstraint(const hkStiffSpringConstraintCinfo &);
    bhkStiffSpringConstraint() { ++iCount; }
    virtual ~bhkStiffSpringConstraint();
    hkStiffSpringConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkStiffSpringConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    static bhkStiffSpringConstraint *Getbhk(const hkpConstraintInstance *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
