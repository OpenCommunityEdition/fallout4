#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkContactPoint;
class hkpCdBody;
class hkpCollidable;
class hkpConstraintOwner;
class hkpContactPointProperties;
class hkpDynamicsContactMgr;
class hkpEntity;
class hkpGskCache;
class hkpSimpleContactConstraintData;
struct hkpManifoldPointAddedEvent;
struct hkpProcessCollisionData;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
struct hkpSimpleContactConstraintAtom;
struct hkpToiPointAddedEvent;

enum hkpContactPointAccept {
    HK_CONTACT_POINT_ACCEPT,
    HK_CONTACT_POINT_REJECT,
};

struct hkpContactPointAddedEvent {
    enum Type {
        TYPE_TOI,
        TYPE_MANIFOLD,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpContactPointAddedEvent);
    int getEntityIndex(const hkpEntity *) const;
    const hkpSimpleContactConstraintAtom *getAtom() const;
    int getNumExtendedUserDatas(const hkpEntity *) const;
    void getExtendedUserDatas(const hkpEntity *, unsigned int *, int) const;
    void setExtendedUserDatas(const hkpEntity *, unsigned int *, int) const;
    hkBool isToi() const;
    hkpToiPointAddedEvent &asToiEvent();
    hkpManifoldPointAddedEvent &asManifoldEvent();
    hkpContactPointAddedEvent(hkpDynamicsContactMgr *, const hkpProcessCollisionInput *, hkpProcessCollisionOutput *, const hkpCdBody *, const hkpCdBody *, hkContactPoint *, const hkpGskCache *, hkpContactPointProperties *, float, Type);
    const hkpCdBody *m_bodyA;
    const hkpCdBody *m_bodyB;
    const hkEnum<Type, int> m_type;
    hkpEntity *m_callbackFiredFrom;
    const hkContactPoint *m_contactPoint;
    const hkpGskCache *m_gskCache;
    hkpContactPointProperties *m_contactPointProperties;
    float m_projectedVelocity;
    hkpContactPointAccept m_status;
    hkpDynamicsContactMgr *m_internalContactMgr;
    const hkpProcessCollisionInput *m_collisionInput;
    hkpProcessCollisionOutput *m_collisionOutput;
};

struct hkpToiPointAddedEvent : public hkpContactPointAddedEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpToiPointAddedEvent);
    hkpToiPointAddedEvent(hkpDynamicsContactMgr *, const hkpProcessCollisionInput *, hkpProcessCollisionOutput *, const hkpCdBody *, const hkpCdBody *, hkContactPoint *, const hkpGskCache *, hkpContactPointProperties *, float, float);
    float m_toi;
};

struct hkpManifoldPointAddedEvent : public hkpContactPointAddedEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpManifoldPointAddedEvent);
    hkpManifoldPointAddedEvent(unsigned short, hkpDynamicsContactMgr *, const hkpProcessCollisionInput *, hkpProcessCollisionOutput *, const hkpCdBody *, const hkpCdBody *, hkContactPoint *, const hkpGskCache *, hkpContactPointProperties *, float);
    unsigned short m_contactPointId;
    unsigned short m_nextProcessCallbackDelay;
};

struct hkpContactPointConfirmedEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpContactPointConfirmedEvent);
    hkBool isToi() const;
    int getEntityIndex(const hkpEntity *) const;
    const hkpSimpleContactConstraintAtom *getAtom() const;
    int getNumExtendedUserDatas(const hkpEntity *) const;
    void getExtendedUserDatas(const hkpEntity *, unsigned int *, int) const;
    void setExtendedUserDatas(const hkpEntity *, unsigned int *, int) const;
    unsigned short getContactPointId() const;
    const hkpDynamicsContactMgr *getContactMgr() const;
    hkpContactPointConfirmedEvent(hkpContactPointAddedEvent::Type, const hkpCollidable *, const hkpCollidable *, const hkpSimpleContactConstraintData *, hkContactPoint *, hkpContactPointProperties *, float, float);
    const hkpCollidable *m_collidableA;
    const hkpCollidable *m_collidableB;
    hkpEntity *m_callbackFiredFrom;
    hkContactPoint *m_contactPoint;
    hkpContactPointProperties *m_contactPointProperties;
    float m_rotateNormal;
    float m_projectedVelocity;
    const hkEnum<hkpContactPointAddedEvent::Type, int> m_type;
    const hkpSimpleContactConstraintData *m_contactData;
};

struct hkpContactPointRemovedEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpContactPointRemovedEvent);
    int getEntityIndex(const hkpEntity *) const;
    const hkpSimpleContactConstraintAtom *getAtom() const;
    int getNumExtendedUserDatas(const hkpEntity *) const;
    void getExtendedUserDatas(const hkpEntity *, unsigned int *, int) const;
    void setExtendedUserDatas(const hkpEntity *, unsigned int *, int) const;
    hkBool isToi();
    hkpContactPointRemovedEvent(unsigned short, hkpDynamicsContactMgr *, hkpConstraintOwner *, hkpContactPointProperties *, hkpEntity *, hkpEntity *);
    unsigned short m_contactPointId;
    hkpContactPointProperties *m_contactPointProperties;
    hkpEntity *m_entityA;
    hkpEntity *m_entityB;
    hkpEntity *m_callbackFiredFrom;
    hkpDynamicsContactMgr *m_internalContactMgr;
    hkpConstraintOwner *m_constraintOwner;
};

struct hkpContactProcessEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpContactProcessEvent);
    const hkpContactProcessEvent &operator=(const hkpContactProcessEvent &);
    int getEntityIndex(const hkpEntity *) const;
    const hkpSimpleContactConstraintAtom *getAtom() const;
    int getNumExtendedUserDatas(const hkpEntity *) const;
    void getExtendedUserDatas(int, const hkpEntity *, unsigned int *, int) const;
    void setExtendedUserDatas(int, const hkpEntity *, unsigned int *, int) const;
    void getToiExtendedUserDatas(const hkpEntity *, unsigned int *, int) const;
    void setToiExtendedUserDatas(const hkpEntity *, unsigned int *, int) const;
    hkpContactProcessEvent(hkpDynamicsContactMgr *, const hkpCollidable *, const hkpCollidable *, hkpProcessCollisionData *);
    const hkpCollidable *m_collidableA;
    const hkpCollidable *m_collidableB;
    hkpEntity *m_callbackFiredFrom;
    hkpProcessCollisionData *m_collisionData;
    hkpContactPointProperties *m_contactPointProperties[256];
    hkpDynamicsContactMgr *m_internalContactMgr;
};
