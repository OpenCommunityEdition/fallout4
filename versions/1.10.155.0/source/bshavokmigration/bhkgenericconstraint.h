#pragma once
#include "bshavokmigration/bhkconstraint.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkpConstraintData;
class hkpConstraintInstance;
template <class T> class NiTPrimitiveArray;

struct hkGenericConstraintCinfo : public hkConstraintCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
};

class bhkGenericConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkGenericConstraint(const hkGenericConstraintCinfo &);
    bhkGenericConstraint() { ++iCount; }
    virtual ~bhkGenericConstraint();
    hkGenericConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkGenericConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    static bhkGenericConstraint *Getbhk(const hkpConstraintInstance *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
