#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"

class hkSimdFloat32;
class hkVector4f;
class hkpCollidable;

struct hkpRootCdPoint {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRootCdPoint);
    const hkContactPoint &getContact() const;
    void setContact(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    void setContact(const hkVector4f &, const hkVector4f &, float);
    void setContact(const hkContactPoint &);
    void setContactDistance(const hkSimdFloat32 &);
    void setContactDistance(float);
    unsigned int operator<(const hkpRootCdPoint &) const;
    hkContactPoint m_contact;
    const hkpCollidable *m_rootCollidableA;
    unsigned int m_shapeKeyA;
    const hkpCollidable *m_rootCollidableB;
    unsigned int m_shapeKeyB;
};
