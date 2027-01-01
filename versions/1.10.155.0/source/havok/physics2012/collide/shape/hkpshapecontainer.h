#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/hkpshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;

class hkpShapeContainer {
public:
    enum ReferencePolicy {
        REFERENCE_POLICY_IGNORE,
        REFERENCE_POLICY_INCREMENT,
    };
    virtual ~hkpShapeContainer() {}
    virtual int getNumChildShapes() const;
    virtual unsigned int getFirstKey() const = 0;
    virtual unsigned int getNextKey(unsigned int) const = 0;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const = 0;
    virtual bool isWeldingEnabled() const { return true; }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeContainer);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};

class hkpSingleShapeContainer : public hkpShapeContainer {
public:
    static const hkClass &staticClass();
    hkpSingleShapeContainer(hkFinishLoadedObjectFlag) {}
    hkpSingleShapeContainer(const hkpShape *, hkpShapeContainer::ReferencePolicy);
    hkpSingleShapeContainer();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSingleShapeContainer);
    virtual ~hkpSingleShapeContainer() {
        if (m_childShape)
            m_childShape->removeReference();
    }
    virtual int getNumChildShapes() const { return 1; }
    virtual unsigned int getFirstKey() const { return 0; }
    virtual unsigned int getNextKey(unsigned int) const { return 0xFFFFFFFF; }
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    const hkpShape *getChild() const { return m_childShape; }
    const hkpShape *operator->() const { return m_childShape; }
    static const hkInternalClassMember Members[];
protected:
    const hkpShape *m_childShape;
};
