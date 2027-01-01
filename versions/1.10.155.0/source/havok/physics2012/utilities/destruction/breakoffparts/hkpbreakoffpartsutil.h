#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkufloat8.h"
#include "havok/physics2012/dynamics/collide/deprecated/hkpcollisionlistener.h"
#include "havok/physics2012/dynamics/constraint/contact/hkpcontactimpulselimitbreachedlistener.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintlistener.h"
#include "havok/physics2012/dynamics/entity/hkpentitylistener.h"
#include "havok/physics2012/dynamics/world/extensions/hkpworldextension.h"

class hkBitField;
class hkContactPoint;
class hkCriticalSection;
class hkpConstraintInstance;
class hkpContactImpulseLimitBreachedListenerInfo;
class hkpContactPointEvent;
class hkpContactPointProperties;
class hkpEntity;
class hkpPhysicsSystem;
class hkpRigidBody;
class hkpSimpleConstraintContactMgr;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkpContactPointAddedEvent;
template <class T, class U> class hkArray;

class hkpBreakOffPartsListener {
public:
    struct ContactImpulseLimitBreachedEvent {
        struct PointInfo {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PointInfo);
            hkpRigidBody *m_collidingBody;
            unsigned int m_brokenShapeKey;
            hkBool m_isContact;
            float m_breakingImpulse;
            float m_contactPointDirection;
            const hkContactPoint *m_contactPoint;
            const hkpContactPointProperties *m_properties;
            const hkpSimpleConstraintContactMgr *m_internalContactMgr;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ContactImpulseLimitBreachedEvent);
        hkpRigidBody *m_breakingBody;
        hkInplaceArray<ContactImpulseLimitBreachedEvent::PointInfo, 4, hkContainerHeapAllocator> m_points;
    };
    virtual ~hkpBreakOffPartsListener();
    virtual hkResult breakOffSubPart(const ContactImpulseLimitBreachedEvent &, hkArray<unsigned int, hkContainerHeapAllocator> &, hkpPhysicsSystem &) = 0;
    virtual hkResult breakOffSubPart(const ContactImpulseLimitBreachedEvent &, hkpPhysicsSystem &);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBreakOffPartsListener);
};

class hkpBreakOffPartsUtil : public hkpWorldExtension, public hkpContactImpulseLimitBreachedListener, protected hkpEntityListener, protected hkpConstraintListener {
public:
    enum BreakOffGameControlResult {
        PROCESSING_ERROR,
        BREAK_OFF,
        DO_NOT_BREAK_OFF,
        USE_LIMIT,
    };
    class LimitContactImpulseUtil : public hkReferencedObject, public hkpCollisionListener {
    protected:
        virtual void limitContactImpulse(const hkUFloat8 &, bool, hkpContactPointProperties *);
    public:
        HK_DECLARE_CLASS_ALLOCATOR(LimitContactImpulseUtil);
        void setMaxImpulseForShapeKey(const unsigned int, unsigned char);
        unsigned char getMaxImpulseForKey(const unsigned int) const;
        void removeKey(const unsigned int);
        unsigned int hasShapeKeySpecificMaxImpulses();
        void findWeakestPoint(unsigned int &, float &);
        virtual ~LimitContactImpulseUtil();
    protected:
        LimitContactImpulseUtil(hkpBreakOffPartsUtil *, hkpEntity *);
        hkUFloat8 getMaxImpulseForContactPoint(unsigned int, hkpRigidBody *) const;
    public:
        hkpEntity *m_entity;
        hkUFloat8 m_maxImpulse;
        float m_maxConstraintImpulse;
    protected:
        hkPointerMap<unsigned int, unsigned char, hkContainerHeapAllocator> m_shapeKeyToMaxImpulse;
        hkpBreakOffPartsUtil *m_breakOffUtil;
    };
    class GameControlFunctor : public hkReferencedObject {
    public:
        virtual BreakOffGameControlResult test(const hkpRigidBody *, const hkpRigidBody *, const unsigned int, const hkUFloat8 &);
        HK_DECLARE_CLASS_ALLOCATOR(GameControlFunctor);
        GameControlFunctor();
        virtual ~GameControlFunctor();
    };
    class LimitContactImpulseUtilDefault : public LimitContactImpulseUtil {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(LimitContactImpulseUtilDefault);
        LimitContactImpulseUtilDefault(hkpBreakOffPartsUtil *, hkpEntity *);
    protected:
        virtual void contactPointAddedCallback(hkpContactPointAddedEvent &);
    };
    class LimitContactImpulseUtilCpuOnly : public LimitContactImpulseUtil {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(LimitContactImpulseUtilCpuOnly);
        LimitContactImpulseUtilCpuOnly(hkpBreakOffPartsUtil *, hkpEntity *);
        virtual void contactPointCallback(const hkpContactPointEvent &);
    };
protected:
    virtual void worldDeletedCallback(hkpWorld *);
    virtual LimitContactImpulseUtil *createLimitContactImpulseUtil(hkpEntity *);
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpBreakOffPartsUtil);
    hkpBreakOffPartsUtil(hkpBreakOffPartsListener *);
    void markPieceBreakable(hkpEntity *, unsigned int, float);
    void markEntityBreakable(hkpEntity *, float);
    void setMaxConstraintImpulse(hkpEntity *, float);
    void unmarkEntityBreakable(hkpEntity *);
    void unmarkPieceBreakable(hkpEntity *, unsigned int);
    static void removeKeysFromListShape(hkpEntity *, unsigned int *, int);
    static void removeKeysFromListShapeByEnabledList(hkpEntity *, const hkBitField &);
    virtual void performAttachments(hkpWorld *);
    virtual void performDetachments(hkpWorld *);
protected:
    virtual ~hkpBreakOffPartsUtil();
    virtual void contactImpulseLimitBreachedCallback(const hkpContactImpulseLimitBreachedListenerInfo *, int);
    void contactImpulseLimitBreachedCallback_forToi(const hkpContactImpulseLimitBreachedListenerInfo *);
    virtual void entityRemovedCallback(hkpEntity *);
    virtual void constraintAddedCallback(hkpConstraintInstance *);
    virtual void constraintRemovedCallback(hkpConstraintInstance *);
public:
    static LimitContactImpulseUtil *getLimitContactImpulseUtilPtr(const hkpEntity *);
private:
    LimitContactImpulseUtil *getOrCreateUtil(hkpEntity *);
public:
    hkCriticalSection *m_criticalSection;
    hkpBreakOffPartsListener *m_breakOffPartsListener;
    hkRefPtr<GameControlFunctor> m_breakOffGameControlFunctor;
};
