#pragma once
#include "havok/common/base/object/hkbaseobject.h"

class hkClass;
class hkCriticalSection;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
struct hkInternalClassMember;

class hkReferencedObject : public hkBaseObject {
public:
    enum LockMode {
        LOCK_MODE_NONE,
        LOCK_MODE_AUTO,
        LOCK_MODE_MANUAL,
    };
    virtual const hkClass * getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkReferencedObject(hkFinishLoadedObjectFlag);
    hkReferencedObject(const hkReferencedObject &);
    hkReferencedObject();
    void operator=(const hkReferencedObject & originalObject);
    virtual ~hkReferencedObject();
    int getAllocatedSize() const;
    int getReferenceCount() const;
    void setReferenceCount(int);
    int getMemorySizeAndFlags() const;
    void setMemorySizeAndFlags(int newMemSizeAndFlags);
    void setMemorySizeFlagsAndReferenceCount(int, int);
    void addReference() const;
    void removeReference() const;
    static void addReferences(const hkReferencedObject * const *, int, int);
    static void removeReferences(const hkReferencedObject * const *, int, int);
    static void setLockMode(hkReferencedObject::LockMode);
    static hkReferencedObject::LockMode getLockMode();
    static void lockAll();
    static void unlockAll();
    static hkCriticalSection * getLockCriticalSection();
    static void lockInit(hkReferencedObject::LockMode);
    static unsigned int * getLockAllPtr();
    static void initializeLock();
    static void deinitializeLock();
    static const hkInternalClassMember Members[0];
private:
    unsigned int m_memSizeAndRefCount;  // 0x8
};
