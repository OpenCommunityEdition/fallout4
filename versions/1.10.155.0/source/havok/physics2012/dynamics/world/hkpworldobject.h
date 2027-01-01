#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/properties/hksimpleproperty.h"
#include "havok/physics2012/collide/agent3/machine/nn/hkplinkedcollidable.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMotionState;
class hkpCollidable;
class hkpShape;
class hkpShapeModifier;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

namespace hkWorldOperation {

enum Result {
    POSTPONED,
    DONE,
};

}  // namespace hkWorldOperation

class hkpWorldObject : public hkReferencedObject {
public:
    enum MtChecks {
        MULTI_THREADING_CHECKS_ENABLE,
        MULTI_THREADING_CHECKS_IGNORE,
    };
    enum BroadPhaseType {
        BROAD_PHASE_INVALID,
        BROAD_PHASE_ENTITY,
        BROAD_PHASE_PHANTOM,
        BROAD_PHASE_BORDER,
        BROAD_PHASE_MAX_ID,
    };
    virtual hkWorldOperation::Result setShape(const hkpShape *);
    virtual hkWorldOperation::Result updateShape(hkpShapeModifier *);
    virtual hkMotionState *getMotionState() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpWorldObject);
    static const hkClass &staticClass();
    void addProperty(unsigned int, hkSimplePropertyValue);
    hkSimplePropertyValue removeProperty(unsigned int);
    void setProperty(unsigned int, hkSimplePropertyValue);
    void editProperty(unsigned int, hkSimplePropertyValue, MtChecks);
    hkSimplePropertyValue getProperty(unsigned int key, MtChecks mtCheck) const;
    bool hasProperty(unsigned int key, MtChecks mtCheck) const;
    void lockProperty(unsigned int);
    void unlockProperty(unsigned int);
    void clearAndDeallocateProperties();
    hkpCollidable *getCollidableRw();
    const hkpCollidable *getCollidable() const;
    const hkpLinkedCollidable *getLinkedCollidable() const;
    hkpLinkedCollidable *getLinkedCollidable();
    const hkpLinkedCollidable *getCollidableMtUnchecked() const;
    hkBool isAddedToWorld() const;
    hkpWorld *getWorld() const;
    unsigned __int64 getUserData() const;
    void setUserData(unsigned __int64);
    const char *getName() const;
    void setName(const char *);
    void markForRead();
    void markForWrite();
    void markForWriteImpl();
    void unmarkForRead();
    void unmarkForWrite();
    void checkReadWrite();
    void checkReadOnly() const;
protected:
    void setWorld(hkpWorld *);
public:
    hkpWorldObject(hkFinishLoadedObjectFlag);
protected:
    hkpWorldObject(const hkpShape *, BroadPhaseType);
public:
    virtual ~hkpWorldObject();
    const hkMultiThreadCheck &getMultiThreadCheck() const;
    hkMultiThreadCheck &getMultiThreadCheck();
    void copyProperties(const hkpWorldObject *);
    static const hkInternalClassMember Members[];
protected:
    hkpWorld *m_world;
    unsigned __int64 m_userData;
    hkpLinkedCollidable m_collidable;
    hkMultiThreadCheck m_multiThreadCheck;
    hkStringPtr m_name;
public:
    hkArray<hkSimpleProperty, hkContainerHeapAllocator> m_properties;
};
