#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics2012/collide/agent/hkpprocesscdpoint.h"
#include "havok/physics2012/dynamics/constraint/contact/hkpcontactpointproperties.h"
#include "havok/physics2012/internal/collide/gjk/hkpgskcache.h"

class hkBool;
class hkpConstraintOwner;
class hkpContactPointProperties;

struct hkpProcessCollisionData {
    struct ToiInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ToiInfo);
        ToiInfo();
        void flip();
        hkContactPoint m_contactPoint;
        hkPadSpu<float> m_time;
        hkPadSpu<float> m_seperatingVelocity;
        hkGskCache16 m_gskCache;
        hkContactPointPropertiesWithExtendedUserData16 m_properties;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpProcessCollisionData);
    int getNumContactPoints() const { return static_cast<int>(m_firstFreeContactPoint.val() - m_contactPoints); }
    hkpProcessCdPoint &getContactPoint(int);
    hkpProcessCdPoint *getFirstContactPoint() { return m_contactPoints; }
    hkpProcessCdPoint *getEnd() { return m_firstFreeContactPoint; }
    hkBool isEmpty() const;
    hkBool hasToi() const;
    hkContactPoint &getToiContactPoint();
    float getToi() const;
    hkpContactPointProperties &getToiProperties();
    hkpProcessCollisionData(hkpConstraintOwner *);
    hkPadSpu<hkpProcessCdPoint *> m_firstFreeContactPoint;
    hkPadSpu<hkpConstraintOwner *> m_constraintOwner;
    hkpProcessCdPoint m_contactPoints[256];
    ToiInfo m_toi;
};
