#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkhandle.h"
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
    hknpShapeInstance(hkFinishLoadedObjectFlag f) : m_shape(f) {}
    hknpShapeInstance(const hknpShape *shape, const hkTransformf &transform) {
        m_transform.setIdentity();
        m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeTag = 0xFFFF;
        m_destructionTag = 0xFFFF;
        setFlags(DEFAULT_FLAGS);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
        setShape(shape);
        setTransform(transform);
    }
    hknpShapeInstance() {
        m_transform.setIdentity();
        m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeTag = 0xFFFF;
        m_destructionTag = 0xFFFF;
        setFlags(DEFAULT_FLAGS);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    void setShape(const hknpShape *);
    void setTransform(const hkTransformf &);
    void setScale(const hkVector4f &, hknpShape::ScaleMode);
    void setShapeTag(unsigned short shapeTag) { m_shapeTag = shapeTag; }
    void setEnabled(bool isEnabledParam) { setFlags(isEnabledParam ? getFlags() | IS_ENABLED : getFlags() & ~IS_ENABLED); }
    void setShapeMemorySize(int size) { m_transform.getColumn(2).setInt24W(size); }
    void setLeafIndex(int index) { m_transform.getColumn(3).setInt24W(index); }
    int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    const hknpShape *getShape() const { return m_shape; }
    const hkTransformf &getTransform() const { return m_transform; }
    const hkVector4f &getScale() const { return m_scale; }
    hknpShape::ScaleMode getScaleMode() const {
        return getFlags() & SCALE_SURFACE ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
    }
    unsigned short getShapeTag() const { return m_shapeTag; }
    bool isEnabled() const { return (getFlags() & IS_ENABLED) ? true : false; }
    int getShapeMemorySize() const { return m_transform.getColumn<2>().getInt24W(); }
    int getLeafIndex() const { return m_transform.getColumn<3>().getInt24W(); }
    void getFullTransform(hkTransformf &) const;
    void getFullTransformInverse(hkTransformf &) const;
    void calculateAabb(hkAabb &) const;
    static void setEmpty(hknpShapeInstance &shapeInstance, unsigned int next) {
        ::new (reinterpret_cast<hkPlacementNewArg *>(&shapeInstance)) hknpShapeInstance();
        shapeInstance.m_padding[4] = 0xFF;
        reinterpret_cast<unsigned int &>(shapeInstance.m_padding) = next;
    }
    static unsigned int getNext(const hknpShapeInstance &shapeInstance) { return reinterpret_cast<const unsigned int &>(shapeInstance.m_padding); }
    static unsigned int isEmpty(const hknpShapeInstance &shapeInstance) { return shapeInstance.m_padding[4]; }
protected:
    void setFlags(int flags) { m_transform.getColumn(0).setInt24W(flags); }
public:
    static const hkInternalClassMember Members[];
protected:
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    // When the instance is free: the index of the next free one, and a mark that it is.
    unsigned char m_padding[30];
};

struct hknpShapeInstanceIdDiscriminant {
};

typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
