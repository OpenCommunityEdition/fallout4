#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpShapeInstance(hkFinishLoadedObjectFlag);
    hknpShapeInstance(const hknpShape *, const hkTransformf &);
    hknpShapeInstance();
    void setShape(const hknpShape *);
    void setTransform(const hkTransformf &);
    void setScale(const hkVector4f &, hknpShape::ScaleMode);
    void setShapeTag(unsigned short);
    void setEnabled(bool isEnabledParam);
    void setShapeMemorySize(int);
    void setLeafIndex(int index);
    int getFlags() const;
    const hknpShape * getShape() const;
    const hkTransformf & getTransform() const;
    const hkVector4f & getScale() const;
    hknpShape::ScaleMode getScaleMode() const;
    unsigned short getShapeTag() const;
    bool isEnabled() const;
    int getShapeMemorySize() const;
    int getLeafIndex() const;
    void getFullTransform(hkTransformf &) const;
    void getFullTransformInverse(hkTransformf &) const;
    void calculateAabb(hkAabb &) const;
    static void setEmpty(hknpShapeInstance &, unsigned int);
    static unsigned int getNext(const hknpShapeInstance &);
    static unsigned int isEmpty(const hknpShapeInstance & shapeInstance);
protected:
    void setFlags(int flags);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkTransformf m_transform;  // 0x0
    hkVector4f m_scale;  // 0x40
    hkRefPtr<const hknpShape> m_shape;  // 0x50
    unsigned short m_shapeTag;  // 0x58
    unsigned short m_destructionTag;  // 0x5a
    unsigned char m_padding[30];  // 0x5c
};

struct hknpShapeInstanceIdDiscriminant {
};
