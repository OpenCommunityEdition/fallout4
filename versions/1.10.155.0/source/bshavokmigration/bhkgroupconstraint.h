#pragma once
#include "bshavokmigration/bhkconstraint.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class hkSerializableCinfo;
class hkpConstraintInstance;
struct hkConstraintCinfo;
template <class T> class NiTPrimitiveArray;

class bhkGroupConstraint : public bhkConstraint {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkGroupConstraint(const hkConstraintCinfo &arInfo);
    bhkGroupConstraint();
    virtual ~bhkGroupConstraint();
    hkConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkConstraintCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 40; }
    static bhkGroupConstraint *Getbhk(const hkpConstraintInstance *);
    void SetEntityBOriginalGroup(unsigned int);
    unsigned int QEntityBOriginalGroup() const;
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
private:
    unsigned int uiOriginalGroupEntityB;
};
