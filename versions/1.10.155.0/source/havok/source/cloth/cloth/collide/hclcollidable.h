#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclCollidable;
class hclShape;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hclCollidable : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclCollidable);
    static const hkClass & staticClass();
    hclCollidable(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag) {}
    hclCollidable(const hclCollidable *);
    hclCollidable(const hclShape *);
    virtual ~hclCollidable() {}
    const hclShape * getShape() const { return m_shape; }
    void getPointVelocity(const hkVector4f &, hkVector4f &) const;
    hclCollidable * createCopy() const;
    void implicitSet(const hkTransformf &, const hkTransformf &, float, bool);
    void implicitSet(const hkTransformf &, const hkVector4f &, const hkVector4f &, float);
    void _stepForward(float);
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    hkTransformf m_transform;  // 0x20
    hkVector4f m_linearVelocity;  // 0x60
    hkVector4f m_angularVelocity;  // 0x70
    hkBool m_pinchDetectionEnabled;  // 0x80
    signed char m_pinchDetectionPriority;  // 0x81
    float m_pinchDetectionRadius;  // 0x84
    const hclShape * m_shape;  // 0x88
};
