#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkLocalFrame : public hkReferencedObject {
public:
    virtual void getLocalTransform(hkTransformf &) const = 0;
    virtual void setLocalTransform(const hkTransformf &) = 0;
    virtual void getLocalPosition(hkVector4f &) const;
    virtual void getNearbyFrames(const hkVector4f &, float, hkLocalFrameCollector &) const = 0;
    virtual const char * getName() const = 0;
    virtual const hkLocalFrame * getParentFrame() const = 0;
    virtual void setParentFrame(const hkLocalFrame *) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame * getChildFrame(int) const = 0;
    virtual const hkLocalFrameGroup * getGroup() const = 0;
    virtual void setGroup(const hkLocalFrameGroup *) = 0;
    virtual void getDescendants(hkArrayBase<const hkLocalFrame *> &, hkMemoryAllocator &) const;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkLocalFrame(hkFinishLoadedObjectFlag);
    hkLocalFrame();
    void getTransformToRoot(hkTransformf &) const;
    void getPositionInRoot(hkVector4f &) const;
    void getDescendants(hkArray<const hkLocalFrame *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[0];
};

class hkLocalFrameCollector : public hkReferencedObject {
public:
    virtual void addFrame(const hkLocalFrame *, float) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkLocalFrameGroup : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkLocalFrameGroup(hkFinishLoadedObjectFlag);
    hkLocalFrameGroup(const char *);
    const char * getName() const;
    static const hkInternalClassMember Members[0];
private:
    hkStringPtr m_name;  // 0x10
};

class hkSimpleLocalFrame : public hkLocalFrame {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSimpleLocalFrame(hkFinishLoadedObjectFlag);
    hkSimpleLocalFrame();
    virtual ~hkSimpleLocalFrame();
    virtual void getLocalTransform(hkTransformf &) const;
    virtual void setLocalTransform(const hkTransformf &);
    virtual void getLocalPosition(hkVector4f &) const;
    virtual void getNearbyFrames(const hkVector4f &, float, hkLocalFrameCollector &) const;
    virtual const char * getName() const;
    virtual const hkLocalFrame * getParentFrame() const;
    virtual void setParentFrame(const hkLocalFrame *);
    virtual int getNumChildFrames() const;
    virtual hkLocalFrame * getChildFrame(int) const;
    virtual const hkLocalFrameGroup * getGroup() const;
    virtual void setGroup(const hkLocalFrameGroup *);
    static const hkInternalClassMember Members[0];
    hkTransformf m_transform;  // 0x10
    hkArray<hkLocalFrame *, hkContainerHeapAllocator> m_children;  // 0x50
    const hkLocalFrame * m_parentFrame;  // 0x60
    const hkLocalFrameGroup * m_group;  // 0x68
    hkStringPtr m_name;  // 0x70
};
