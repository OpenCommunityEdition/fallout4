#pragma once
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpConstraintData;
class hkpConstraintListener;
class hkpConstraintOwner;
class hkpEntity;
class hkpRigidBody;
class hkpSimulationIsland;
class hkpWorld;
struct hkConstraintInternal;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintInfo;
struct hkpConstraintRuntime;
struct hkpModifierConstraintAtom;

class hkpConstraintInstance : public hkReferencedObject {
public:
    enum AddReferences {
        DO_NOT_ADD_REFERENCES,
        DO_ADD_REFERENCES,
    };
    enum ConstraintPriority {
        PRIORITY_INVALID,
        PRIORITY_PSI,
        PRIORITY_SIMPLIFIED_TOI_UNUSED,
        PRIORITY_TOI,
        PRIORITY_TOI_HIGHER,
        PRIORITY_TOI_FORCED,
        NUM_PRIORITIES,
    };
    enum InstanceType {
        TYPE_NORMAL,
        TYPE_CHAIN,
        TYPE_DISABLE_SPU,
    };
    enum CloningMode {
        CLONE_SHALLOW_IF_NOT_CONSTRAINED_TO_WORLD,
        CLONE_DATAS_WITH_MOTORS,
        CLONE_FORCE_SHALLOW,
    };
    enum OnDestructionRemapInfo {
        ON_DESTRUCTION_REMAP,
        ON_DESTRUCTION_REMOVE,
        ON_DESTRUCTION_RESET_REMOVE,
    };
    class SmallArraySerializeOverrideType {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SmallArraySerializeOverrideType);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        void *m_data;
        unsigned short m_size;
        unsigned short m_capacityAndFlags;
    };
    virtual void entityAddedCallback(hkpEntity *);
    virtual void entityRemovedCallback(hkpEntity *);
    virtual void entityDeletedCallback(hkpEntity *);
    virtual InstanceType getType() const { return TYPE_NORMAL; }
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintInstance);
private:
    hkpConstraintInstance();
protected:
    hkpConstraintInstance(ConstraintPriority);
public:
    hkpConstraintInstance(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_listeners(flag), m_name(flag) {}
    hkpConstraintInstance(hkpEntity *, hkpEntity *, hkpConstraintData *, ConstraintPriority);
    virtual ~hkpConstraintInstance();
    hkpConstraintInstance *clone(hkpEntity *, hkpEntity *, CloningMode) const;
    hkpEntity *getEntityA() const { return m_entities[0]; }
    hkpEntity *getEntity(int) const;
    void replaceEntity(hkpEntity *, hkpEntity *);
    hkpEntity *getEntityB() const { return m_entities[1]; }
    hkpRigidBody *getRigidBodyA() const;
    hkpRigidBody *getRigidBodyB() const;
    hkBool isConstrainedToWorld() const;
    hkpEntity *getOtherEntity(const hkpEntity *) const;
    hkpSimulationIsland *getSimulationIsland();
    const hkpConstraintData *getData() const { return m_data; }
    hkpConstraintData *getDataRw() const { return m_data; }
    void getPivotsInWorld(hkVector4f &, hkVector4f &) const;
    void addConstraintListener(hkpConstraintListener *);
    void removeConstraintListener(hkpConstraintListener *);
    void transform(const hkTransformf &);
    hkpModifierConstraintAtom *getConstraintModifiers() const { return m_constraintModifiers; }
    hkpConstraintRuntime *getRuntime() const;
    void setWantRuntime(hkBool b) { m_wantRuntime = b; }
    hkBool getWantRuntime() const;
    unsigned __int64 getUserData() const;
    void setUserData(unsigned __int64 data) { m_userData = data; }
    ConstraintPriority getPriority() const;
    void setPriority(ConstraintPriority);
    const char *getName() const;
    void setName(const char *);
    void setVirtualMassInverse(const hkVector4f &, const hkVector4f &);
    void disable();
    void enable();
    void setEnabled(hkBool);
    hkBool isEnabled();
    hkpConstraintOwner *getOwner() const { return m_owner; }
    hkpEntity *getMasterEntity() const;
    hkpEntity *getSlaveEntity() const;
    void setOwner(hkpConstraintOwner *);
    hkConstraintInternal *getInternal() { return m_internal; }
    void pointNullsToFixedRigidBody();
    void setFixedRigidBodyPointersToZero(hkpWorld *);
    static const hkInternalClassMember Members[];
protected:
    hkpConstraintOwner *m_owner;
    hkpConstraintData *m_data;
    hkpModifierConstraintAtom *m_constraintModifiers;
    hkpEntity *m_entities[2];
public:
    hkEnum<ConstraintPriority, unsigned char> m_priority;
protected:
    hkBool m_wantRuntime;
public:
    hkEnum<OnDestructionRemapInfo, unsigned char> m_destructionRemapInfo;
    hkSmallArray<hkpConstraintListener *> m_listeners;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkConstraintInternal *m_internal;
    unsigned int m_uid;
};

struct hkConstraintInternal {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkConstraintInternal);
    hkpEntity *getOtherEntity(const hkpEntity *) const;
    hkpEntity *getMasterEntity() const { return m_entities[m_whoIsMaster]; }
    hkpEntity *getSlaveEntity() const;
    hkpConstraintAtom *getAtoms() const { return m_atoms; }
    unsigned short getAtomsSize() const { return m_atomsSize; }
    void clearConstraintInfo() {
        m_numSolverResults = 0;
        m_numSolverElemTemps = 0;
        m_sizeOfSchemas = 0;
    }
    void getConstraintInfo(hkpConstraintInfo &) const;
    void addConstraintInfo(const hkpConstraintInfo &);
    void subConstraintInfo(const hkpConstraintInfo &);
    hkpConstraintInstance *m_constraint;
    hkpEntity *m_entities[2];
protected:
    hkpConstraintAtom *m_atoms;
    unsigned short m_atomsSize;
public:
    unsigned char m_callbackRequest;
    hkEnum<hkpConstraintInstance::ConstraintPriority, unsigned char> m_priority;
    unsigned short m_sizeOfSchemas;
    unsigned short m_numSolverResults;
    unsigned short m_numSolverElemTemps;
    unsigned char m_whoIsMaster;
    hkEnum<hkpConstraintInstance::InstanceType, unsigned char> m_constraintType;
    hkpConstraintRuntime *m_runtime;
    unsigned short m_runtimeSize;
    unsigned short m_slaveIndex;
};
