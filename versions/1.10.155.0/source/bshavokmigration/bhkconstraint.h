#pragma once
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkEntity;
class bhkMigrationWorld;
class bhkSerializable;
class hkReferencedObject;
class hkSerializableCinfo;
class hkpConstraintData;
class hkpConstraintMotor;
class hkpEntity;
class hkpWorld;
template <class T> class NiTPrimitiveArray;

struct hkConstraintCinfo : public hkSerializableCinfo {
    virtual ~hkConstraintCinfo() { SetData(0); }
    virtual void CloneData(hkpConstraintData *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData() { return 0; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    hkConstraintCinfo() {
        pData = 0;
        ePriority = hkpConstraintInstance::PRIORITY_PSI;
        pEntityA = 0;
        pEntityB = 0;
    }
    void SetData(hkpConstraintData *apData);
    hkpConstraintData *GetData() const { return pData; }
    void SetEntities(bhkEntity *apEntityA, bhkEntity *apEntityB);
    void SetEntities(hkpEntity *apEntityA, hkpEntity *apEntityB) {
        pEntityA = apEntityA;
        pEntityB = apEntityB;
    }
    void SetEntityA(bhkEntity *apEntity);
    void SetEntityA(hkpEntity *apEntity) { pEntityA = apEntity; }
    void SetEntityB(bhkEntity *apEntity);
    void SetEntityB(hkpEntity *apEntity) { pEntityB = apEntity; }
    hkpEntity *GetEntityA() const { return pEntityA; }
    hkpEntity *GetEntityB() const { return pEntityB; }
    static hkConstraintCinfo *CopyCinfo(hkpConstraintData *);
    hkpConstraintMotor *LoadMotor(NiStream &arStream);
    void SaveMotor(hkpConstraintMotor *apMotor, NiStream &arStream);
    hkpConstraintData *pData;
    hkpConstraintInstance::ConstraintPriority ePriority;
protected:
    hkpEntity *pEntityA;
    hkpEntity *pEntityB;
};

class ahkpConstraintInstance : public hkpConstraintInstance {
public:
    void setEntityA(hkpEntity *apEntity);
    void setEntityB(hkpEntity *apEntity);
};

class bhkConstraint : public bhkRefObject {
public:
    virtual void SetEntityA(hkpEntity *apEntity);
    virtual void SetEntityB(hkpEntity *apEntity);
    virtual hkpEntity *GethkEntityA() const;
    virtual hkpEntity *GethkEntityB() const;
    virtual bool ProcessEntityB(bhkMigrationWorld *apWorld, bool abAdd);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    bhkConstraint(const hkConstraintCinfo &arInfo) {
        bhkConstraint::Init(arInfo);
        ++iCount;
    }
    bhkConstraint() { ++iCount; }
    hkpConstraintInstance *Gethk() const { return static_cast<hkpConstraintInstance *>(phkObject); }
    hkpConstraintInstance *operator*() const { return static_cast<hkpConstraintInstance *>(phkObject); }
    virtual ~bhkConstraint();
    void ReleasehkConstraint();
    hkConstraintCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkConstraintCinfo &>(CreateCinfo(bc));
    }
    virtual const hkpWorld *GethkWorld() const;
    virtual hkpWorld *GethkWorldRw() const;
    virtual void SethkObject(hkReferencedObject *aphkObject);
    bool IsValid();
    void SetEntityA(bhkEntity *apEntity);
    void SetEntityB(bhkEntity *apEntity);
    hkpEntity *GetOtherhkpEntity(hkpEntity *);
    hkpConstraintInstance::ConstraintPriority GetPriority();
    void SetPriority(hkpConstraintInstance::ConstraintPriority);
    hkpConstraintData *GetData() const;
    bhkEntity *GetEntityA();
    bhkEntity *GetEntityB();
    bool SetEnable(bool abEnabled);
    bool GetEnabled() const;
    static bhkConstraint *Getbhk(const hkpConstraintInstance *);
    void CopyMembers(bhkSerializable *pDest, NiCloningProcess &arCloneData);
    virtual bool Add(bhkMigrationWorld *apWorld);
    virtual bool Remove();
    virtual int LoadCInfo(NiStream &arStream);
    virtual void Init(const hkSerializableCinfo &arInfo);
protected:
    void CopyCinfo(hkConstraintCinfo &arInfo);
    virtual void Link(bool abAttach);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
