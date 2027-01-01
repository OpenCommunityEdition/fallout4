#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/boxbox/hkpboxboxcontactpoint.h"

class hkpCdBody;

class hkpBoxBoxManifold {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBoxBoxManifold);
    hkpBoxBoxManifold();
    int addPoint(const hkpCdBody &, const hkpCdBody &, hkpFeatureContactPoint &);
    void removePoint(int);
    int getNumPoints() const { return m_numPoints; }
    hkpFeatureContactPoint &operator[](int);
    bool findInManifold(const hkpFeatureContactPoint &) const;
    bool isComplete() const { return m_isComplete; }
    void setComplete(bool);
    bool hasNoPointsLeft() const { return m_numPoints >= 8; }
    unsigned int isNormalInitialized() const;
    void setNormalInitialized();
    void clearNormalInitialized();
    hkpFeatureContactPoint m_contactPoints[8];
    unsigned char m_faceVertexFeatureCount;
    unsigned char m_numPoints;
    bool m_isComplete;
    unsigned int m_manifoldNormalB;
    hkVector4f m_manifoldNormalA;
};
