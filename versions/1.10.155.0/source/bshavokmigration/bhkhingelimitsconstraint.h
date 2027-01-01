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
class hkpEntity;
template <class T> class NiTPrimitiveArray;

struct hkHingeLimitsConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    void SetInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &);
    void SetInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void SetMaxAngularLimit(float);
    void SetMinAngularLimit(float);
};

class bhkHingeLimitsConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkHingeLimitsConstraint(const hkHingeLimitsConstraintCinfo &);
    bhkHingeLimitsConstraint() { ++iCount; }
    virtual ~bhkHingeLimitsConstraint();
    hkHingeLimitsConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkHingeLimitsConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    void SetMaxAngularLimit(float);
    void SetMinAngularLimit(float);
    float GetMaxAngularLimit();
    float GetMinAngularLimit();
    static bhkHingeLimitsConstraint *Getbhk(const hkpConstraintInstance *);
    virtual void SetEntityB(hkpEntity *apEntity);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
