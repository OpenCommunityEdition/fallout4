#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpShape;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;

class hkpShapeContainer {
public:
    enum ReferencePolicy {
        REFERENCE_POLICY_IGNORE,
        REFERENCE_POLICY_INCREMENT,
    };
    virtual ~hkpShapeContainer();
    virtual int getNumChildShapes() const;
    virtual unsigned int getFirstKey() const = 0;
    virtual unsigned int getNextKey(unsigned int) const = 0;
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const = 0;
    virtual bool isWeldingEnabled() const;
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
    virtual ~hkpSingleShapeContainer();
    virtual int getNumChildShapes() const;
    virtual unsigned int getFirstKey() const;
    virtual unsigned int getNextKey(unsigned int) const;
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    const hkpShape *getChild() const;
    const hkpShape *operator->() const;
    static const hkInternalClassMember Members[];
protected:
    const hkpShape *m_childShape;
};
