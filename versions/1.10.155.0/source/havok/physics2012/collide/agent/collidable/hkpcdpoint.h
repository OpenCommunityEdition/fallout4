#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"

class hkSimdFloat32;
class hkpCdBody;

struct hkpCdPoint {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCdPoint);
    hkpCdPoint(const hkpCdBody &, const hkpCdBody &, const hkContactPoint &);
    hkpCdPoint(const hkpCdBody &, const hkpCdBody &);
    const hkContactPoint &getContact() const;
    void setContact(const hkVector4f &, const hkVector4f &, const hkVector4f &, float);
    void setContact(const hkVector4f &, const hkVector4f &, float);
    void setContact(const hkContactPoint &);
    void setContactDistance(const hkSimdFloat32 &);
    void setContactDistance(float);
    void setContactNormal(const hkVector4f &);
    void setUnweldedNormal(const hkVector4f &);
    const hkVector4f &getUnweldedNormal() const;
protected:
    hkContactPoint m_contact;
    hkVector4f m_unweldedNormal;
public:
    const hkpCdBody &m_cdBodyA;
    const hkpCdBody &m_cdBodyB;
};
