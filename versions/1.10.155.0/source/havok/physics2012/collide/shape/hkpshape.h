#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/shape/hkpshapebase.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hkVector4fComparison;
class hkpShapeContainer;
struct hkInternalClassMember;
struct hkpShapeRayBundleCastInput;
struct hkpShapeRayBundleCastOutput;

class hkpShape : public hkpShapeBase {
public:
    struct CalcSizeForSpuInput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CalcSizeForSpuInput);
        bool m_midphaseAgent3Registered;
        bool m_isFixedOrKeyframed;
        bool m_hasDynamicMotionSaved;
    };
    virtual const hkpShapeContainer *getContainer() const { return 0; }
    virtual float getMaximumProjection(const hkVector4f &) const;
    virtual int calcSizeForSpu(const CalcSizeForSpuInput &, int) const;
    HK_DECLARE_CLASS_ALLOCATOR(hkpShape);
    static const hkClass &staticClass();
    hkpShape(hkFinishLoadedObjectFlag);
    hkpShape(hkcdShapeType::ShapeTypeEnum);
    hkpShape();
    unsigned __int64 getUserData() const { return m_userData; }
    void setUserData(unsigned __int64);
    virtual hkVector4fComparison castRayBundle(const hkpShapeRayBundleCastInput &, hkpShapeRayBundleCastOutput &, const hkVector4fComparison &) const;
    static const hkInternalClassMember Members[];
    unsigned __int64 m_userData;
};

class hkpShapeKeyPair {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeKeyPair);
    bool operator==(const hkpShapeKeyPair &) const;
    bool operator<(const hkpShapeKeyPair &) const;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
};

class hkpShapeModifier {
public:
    virtual ~hkpShapeModifier();
    virtual void modifyShape(hkpShape *) = 0;
};
