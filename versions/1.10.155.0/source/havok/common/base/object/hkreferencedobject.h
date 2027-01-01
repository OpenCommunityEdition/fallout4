#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"

class hkClass;
class hkCriticalSection;
struct hkInternalClassMember;

class hkReferencedObject : public hkBaseObject {
public:
    enum LockMode {
        LOCK_MODE_NONE,
        LOCK_MODE_AUTO,
        LOCK_MODE_MANUAL,
    };
    virtual const hkClass *getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkReferencedObject);
    static const hkClass &staticClass();
    hkReferencedObject(hkFinishLoadedObjectFlag flag) : hkBaseObject(flag) {}
    hkReferencedObject(const hkReferencedObject &originalObject);
    hkReferencedObject();
    void operator=(const hkReferencedObject &originalObject);
    virtual ~hkReferencedObject() {}
    int getAllocatedSize() const;
    int getReferenceCount() const;
    void setReferenceCount(int newRefCount);
    int getMemorySizeAndFlags() const;
    void setMemorySizeAndFlags(int newMemSizeAndFlags);
    void setMemorySizeFlagsAndReferenceCount(int newMemSizeAndFlags, int newRefCount);
    void addReference() const;
    void removeReference() const;
    static void addReferences(const hkReferencedObject *const *, int, int);
    static void removeReferences(const hkReferencedObject *const *, int, int);

    template <class T>
    static void addReferences(const T *const *objects, int numObjects, int pointerStriding = sizeof(void *)) {
        addReferences(reinterpret_cast<const hkReferencedObject *const *>(objects), numObjects, pointerStriding);
    }

    template <class T>
    static void removeReferences(const T *const *objects, int numObjects, int pointerStriding = sizeof(void *)) {
        removeReferences(reinterpret_cast<const hkReferencedObject *const *>(objects), numObjects, pointerStriding);
    }

    static void setLockMode(LockMode);
    static LockMode getLockMode();
    static void lockAll();
    static void unlockAll();
    static hkCriticalSection *getLockCriticalSection();
    static void lockInit(LockMode);
    static unsigned int *getLockAllPtr();
    static void initializeLock();
    static void deinitializeLock();
    static const hkInternalClassMember Members[];
private:
    // The size of the memory in the upper half, 0xffff if it is the size of the class. The count is not kept while it is 0.
    mutable unsigned int m_memSizeAndRefCount;
};

#include "havok/common/base/object/hkreferencedobject.inl"
