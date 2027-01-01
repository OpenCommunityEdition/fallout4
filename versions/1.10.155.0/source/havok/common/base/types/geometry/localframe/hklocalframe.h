#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkLocalFrame;
class hkLocalFrameCollector;
class hkLocalFrameGroup;
class hkMemoryAllocator;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkLocalFrame : public hkReferencedObject {
public:
    virtual void getLocalTransform(hkTransformf &) const = 0;
    virtual void setLocalTransform(const hkTransformf &) = 0;
    virtual void getLocalPosition(hkVector4f &) const;
    virtual void getNearbyFrames(const hkVector4f &, float, hkLocalFrameCollector &) const = 0;
    virtual const char *getName() const = 0;
    virtual const hkLocalFrame *getParentFrame() const = 0;
    virtual void setParentFrame(const hkLocalFrame *) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame *getChildFrame(int) const = 0;
    virtual const hkLocalFrameGroup *getGroup() const = 0;
    virtual void setGroup(const hkLocalFrameGroup *) = 0;
    virtual void getDescendants(hkArrayBase<const hkLocalFrame *> &, hkMemoryAllocator &) const;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkLocalFrame);
    hkLocalFrame(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkLocalFrame();
    void getTransformToRoot(hkTransformf &) const;
    void getPositionInRoot(hkVector4f &) const;
    void getDescendants(hkArray<const hkLocalFrame *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
};

class hkLocalFrameCollector : public hkReferencedObject {
public:
    virtual void addFrame(const hkLocalFrame *, float) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkLocalFrameCollector);
};

class hkLocalFrameGroup : public hkReferencedObject {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkLocalFrameGroup);
    hkLocalFrameGroup(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag) {}
    hkLocalFrameGroup(const char *);
    const char *getName() const;
    static const hkInternalClassMember Members[];
private:
    hkStringPtr m_name;
};

class hkSimpleLocalFrame : public hkLocalFrame {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkSimpleLocalFrame);
    hkSimpleLocalFrame(hkFinishLoadedObjectFlag flag) : hkLocalFrame(flag), m_children(flag), m_name(flag) {}
    hkSimpleLocalFrame();
    virtual ~hkSimpleLocalFrame();
    virtual void getLocalTransform(hkTransformf &) const;
    virtual void setLocalTransform(const hkTransformf &);
    virtual void getLocalPosition(hkVector4f &) const;
    virtual void getNearbyFrames(const hkVector4f &, float, hkLocalFrameCollector &) const;
    virtual const char *getName() const;
    virtual const hkLocalFrame *getParentFrame() const;
    virtual void setParentFrame(const hkLocalFrame *);
    virtual int getNumChildFrames() const;
    virtual hkLocalFrame *getChildFrame(int) const;
    virtual const hkLocalFrameGroup *getGroup() const;
    virtual void setGroup(const hkLocalFrameGroup *);
    static const hkInternalClassMember Members[];
    hkTransformf m_transform;
    hkArray<hkLocalFrame *, hkContainerHeapAllocator> m_children;
    const hkLocalFrame *m_parentFrame;
    const hkLocalFrameGroup *m_group;
    hkStringPtr m_name;
};
