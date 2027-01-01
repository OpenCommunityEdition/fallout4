#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkMotionState;
class hkTransformf;
class hkpCollidable;
class hkpShape;
struct hkInternalClassMember;

class hkpCdBody {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCdBody);
    static const hkClass &staticClass();
    hkpCdBody(const hkpCdBody *, const hkTransformf *);
    hkpCdBody(const hkpCdBody *, const hkMotionState *);
    hkpCdBody(const hkpCdBody *);
    hkpCdBody(const hkpCdBody &);
    hkpCdBody(const hkpShape *, const hkTransformf *);
    hkpCdBody(const hkpShape *, const hkMotionState *);
    hkpCdBody() {}
    const hkTransformf &getTransform() const { return *static_cast<const hkTransformf *>(m_motion); }
    const hkpShape *getShape() const { return m_shape; }
    const hkpCollidable *getRootCollidable() const;
    unsigned int getShapeKey() const { return m_shapeKey; }
    unsigned int getTopLevelShapeKey() const;
    const hkpCdBody *getParent() const { return m_parent; }
    void setShape(const hkpShape *, unsigned int);
    const hkMotionState *getMotionState() const { return static_cast<const hkMotionState *>(m_motion); }
    void setMotionState(const hkMotionState *);
    void setTransform(const hkTransformf *);
    static const hkInternalClassMember Members[];
    const hkpShape *m_shape;
    unsigned int m_shapeKey;
private:
    const void *m_motion;
public:
    const hkpCdBody *m_parent;
};
