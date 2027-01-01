#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics2012/dynamics/common/hkpmaterial.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpkeyframedrigidmotion.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMotionState;
class hkSpuCollisionCallbackUtil;
class hkdBreakableBody;
class hkpAction;
class hkpBreakableBody;
class hkpConstraintInstance;
class hkpContactListener;
class hkpDynamicsContactMgr;
class hkpEntityActivationListener;
class hkpEntityListener;
class hkpMotion;
class hkpShape;
class hkpSimulationIsland;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpEntity : public hkpWorldObject {
public:
    enum SpuCollisionCallbackEventFilter {
        SPU_SEND_NONE,
        SPU_SEND_CONTACT_POINT_ADDED,
        SPU_SEND_CONTACT_POINT_PROCESS,
        SPU_SEND_CONTACT_POINT_REMOVED = 4,
        SPU_SEND_CONTACT_POINT_ADDED_OR_PROCESS = 3,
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
    struct SpuCollisionCallback {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SpuCollisionCallback);
        static const hkClass &staticClass();
        SpuCollisionCallback(hkFinishLoadedObjectFlag) {}
        SpuCollisionCallback();
        static const hkInternalClassMember Members[];
        hkSpuCollisionCallbackUtil *m_util;
        unsigned short m_capacity;
        unsigned char m_eventFilter;
        unsigned char m_userFilter;
    };
    struct ExtendedListeners {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ExtendedListeners);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        hkSmallArray<hkpEntityActivationListener *> m_activationListeners;
        hkSmallArray<hkpEntityListener *> m_entityListeners;
    };
    virtual void deallocateInternalArrays();
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpEntity);
    virtual ~hkpEntity();
    void addEntityListener(hkpEntityListener *);
    void removeEntityListener(hkpEntityListener *);
    void addEntityActivationListener(hkpEntityActivationListener *);
    void removeEntityActivationListener(hkpEntityActivationListener *);
    void addContactListener(hkpContactListener *);
    void removeContactListener(hkpContactListener *);
    const hkSmallArray<hkpEntityListener *> &getEntityListeners() const;
    const hkSmallArray<hkpEntityActivationListener *> &getEntityActivationListeners() const;
    const hkSmallArray<hkpContactListener *> &getContactListeners() const { return m_contactListeners; }
    bool areContactListenersAdded() const;
    unsigned short getContactPointCallbackDelay() const { return m_contactPointCallbackDelay; }
    void setContactPointCallbackDelay(unsigned short);
    const hkpMaterial &getMaterial() const { return m_material; }
    hkpMaterial &getMaterial() { return m_material; }
    hkBool isFixed() const { return hkBool(m_motion.m_type.val() == 5); }
    hkBool isFixedOrKeyframed() const { return hkBool(static_cast<unsigned char>(m_motion.m_type.val() - 4) <= 1); }
    unsigned int getUid() const { return m_uid; }
    hkpDynamicsContactMgr *findContactMgrTo(const hkpEntity *) const;
    hkdBreakableBody *getBreakableBody() const;
    void activate();
    void requestDeactivation();
    void deactivate();
    void activateAsCriticalOperation();
    void requestDeactivationAsCriticalOperation();
    void deactivateAsCriticalOperation();
    hkBool isActive() const;
    int getNumActions() const;
    hkpAction *getAction(int i) { return m_actions[i]; }
    int getNumConstraints() const;
    const hkpConstraintInstance *getConstraint(int) const;
    hkpConstraintInstance *getConstraint(int);
    void getAllConstraints(hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &);
    const hkSmallArray<hkConstraintInternal> &getConstraintMasters() const { return m_constraintsMaster; }
    hkSmallArray<hkConstraintInternal> &getConstraintMastersRw() { return m_constraintsMaster; }
    const hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &getConstraintSlaves() const { return m_constraintsSlave; }
    void sortConstraintsSlavesDeterministically();
    void setCachedShapeData(const hkpWorld *, const hkpShape *);
    void updateCachedAabb();
protected:
    const hkSmallArray<hkConstraintInternal> &getConstraintMastersImpl() const;
    hkSmallArray<hkConstraintInternal> &getConstraintMastersRwImpl();
    const hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &getConstraintSlavesImpl() const;
public:
    hkpEntity(hkFinishLoadedObjectFlag);
protected:
    hkpEntity(const hkpShape *);
public:
    hkpMotion *getMotion() { return &m_motion; }
    hkpSimulationIsland *getSimulationIsland() const { return m_simulationIsland; }
    virtual hkMotionState *getMotionState() { return 0; }
    static const hkInternalClassMember Members[];
protected:
    hkpMaterial m_material;
public:
    void *m_limitContactImpulseUtilAndFlag;
    float m_damageMultiplier;
    hkpBreakableBody *m_breakableBody;
    unsigned int m_solverData;
    unsigned short m_storageIndex;
protected:
    unsigned short m_contactPointCallbackDelay;
    hkSmallArray<hkConstraintInternal> m_constraintsMaster;
    hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> m_constraintsSlave;
    hkArray<unsigned char, hkContainerHeapAllocator> m_constraintRuntime;
    hkpSimulationIsland *m_simulationIsland;
public:
    signed char m_autoRemoveLevel;
    unsigned char m_numShapeKeysInContactPointProperties;
    unsigned char m_responseModifierFlags;
    unsigned int m_uid;
    SpuCollisionCallback m_spuCollisionCallback;
    hkpMaxSizeMotion m_motion;
protected:
    hkSmallArray<hkpContactListener *> m_contactListeners;
    hkSmallArray<hkpAction *> m_actions;
public:
    hkRefPtr<hkLocalFrame> m_localFrame;
protected:
    ExtendedListeners *m_extendedListeners;
public:
    unsigned int m_npData;
};
