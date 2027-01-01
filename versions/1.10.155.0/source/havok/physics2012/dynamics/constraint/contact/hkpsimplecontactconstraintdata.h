#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics2012/dynamics/constraint/contact/hkpdynamicscpidmgr.h"

class hkBool;
class hkContactPoint;
class hkFinishLoadedObjectFlag;
class hkpConstraintInstance;
class hkpConstraintOwner;
class hkpContactPointProperties;
class hkpRigidBody;
class hkpSimpleConstraintContactMgr;
class hkpSolverResults;
struct hkpBodyVelocity;
struct hkpConstraintRuntime;
struct hkpSimpleConstraintInfoInitInput;
struct hkpSimpleContactConstraintAtom;

class hkpSimpleContactConstraintData : public hkpConstraintData {
public:
    virtual void collisionResponseBeginCallback(const hkContactPoint &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    virtual void collisionResponseEndCallback(const hkContactPoint &, float, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    HK_DECLARE_CLASS_ALLOCATOR(hkpSimpleContactConstraintData);
    virtual ~hkpSimpleContactConstraintData();
    int getNumContactPoints() const;
    unsigned short getContactPointIdAt(int id) const;
    hkContactPoint &getContactPoint(int id);
    const hkContactPoint &getContactPoint(int id) const;
    hkpContactPointProperties *getContactPointProperties(int);
    unsigned short allocateContactPoint(hkpConstraintOwner &, hkContactPoint **, hkpContactPointProperties **);
    int freeContactPoint(hkpConstraintOwner &, unsigned short);
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    virtual hkpSolverResults *getSolverResults(hkpConstraintRuntime *) const;
    virtual int getType() const;
    hkpSimpleConstraintContactMgr *getSimpleConstraintContactMgr() const;
private:
    hkpSimpleContactConstraintData(hkpConstraintInstance *, hkpRigidBody *, hkpRigidBody *);
public:
    hkpSimpleContactConstraintData(hkFinishLoadedObjectFlag);
    hkpDynamicsCpIdMgr m_idMgrA;
    void *m_clientData;
    hkpConstraintInstance *m_constraint;
    hkpSimpleContactConstraintAtom *m_atom;
    int m_atomSize;
};
