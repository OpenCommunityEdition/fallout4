#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hknpShapeInstance;

struct hknpShapeInstance {
    enum Flags {
        HAS_TRANSLATION = 2,
        HAS_ROTATION = 4,
        HAS_SCALE = 8,
        FLIP_ORIENTATION = 16,
        SCALE_SURFACE = 32,
        IS_ENABLED = 64,
        DEFAULT_FLAGS = 64,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeInstance);
    static const hkClass &staticClass();
    hknpShapeInstance(hkFinishLoadedObjectFlag);
    hknpShapeInstance(const hknpShape *, const hkTransformf &);
    hknpShapeInstance();
    void setShape(const hknpShape *);
    void setTransform(const hkTransformf &);
    void setScale(const hkVector4f &, hknpShape::ScaleMode);
    void setShapeTag(unsigned short shapeTag) { m_shapeTag = shapeTag; }
    void setEnabled(bool isEnabledParam);
    void setShapeMemorySize(int);
    void setLeafIndex(int index);
    int getFlags() const;
    const hknpShape *getShape() const;
    const hkTransformf &getTransform() const { return m_transform; }
    const hkVector4f &getScale() const { return m_scale; }
    hknpShape::ScaleMode getScaleMode() const;
    unsigned short getShapeTag() const { return m_shapeTag; }
    bool isEnabled() const;
    int getShapeMemorySize() const;
    int getLeafIndex() const;
    void getFullTransform(hkTransformf &) const;
    void getFullTransformInverse(hkTransformf &) const;
    void calculateAabb(hkAabb &) const;
    static void setEmpty(hknpShapeInstance &, unsigned int);
    static unsigned int getNext(const hknpShapeInstance &);
    static unsigned int isEmpty(const hknpShapeInstance &shapeInstance);
protected:
    void setFlags(int flags);
public:
    static const hkInternalClassMember Members[];
protected:
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];
};

struct hknpShapeInstanceIdDiscriminant {
};
