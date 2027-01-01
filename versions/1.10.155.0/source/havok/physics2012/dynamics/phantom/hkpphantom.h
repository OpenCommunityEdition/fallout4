#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomoverlaplistener.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomtype.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCollidable;
class hkpPhantomListener;
class hkpPhantomOverlapListener;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpPhantom : public hkpWorldObject {
public:
    virtual hkpPhantomType getType() const = 0;
    virtual void calcAabb(hkAabb &) = 0;
    virtual void addOverlappingCollidable(hkpCollidable *) = 0;
    virtual hkBool isOverlappingCollidableAdded(const hkpCollidable *) = 0;
    virtual void removeOverlappingCollidable(hkpCollidable *) = 0;
    virtual void ensureDeterministicOrder() = 0;
    virtual hkpPhantom *clone() const = 0;
    virtual void updateShapeCollectionFilter();
    virtual void deallocateInternalArrays();
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpPhantom);
    virtual ~hkpPhantom();
    void addPhantomListener(hkpPhantomListener *);
    void removePhantomListener(hkpPhantomListener *);
    void addPhantomOverlapListener(hkpPhantomOverlapListener *);
    void removePhantomOverlapListener(hkpPhantomOverlapListener *);
    const hkArray<hkpPhantomListener *, hkContainerHeapAllocator> &getPhantomListeners() const;
    const hkArray<hkpPhantomOverlapListener *, hkContainerHeapAllocator> &getPhantomOverlapListeners() const;
    void firePhantomAdded();
    void firePhantomRemoved();
    void firePhantomShapeSet();
    hkpPhantom(hkFinishLoadedObjectFlag);
protected:
    hkpPhantom(const hkpShape *);
    void firePhantomDeleted();
    hkpCollidableAccept fireCollidableAdded(const hkpCollidable *);
    void fireCollidableRemoved(const hkpCollidable *, hkBool);
public:
    void updateBroadPhase(const hkAabb &);
    void setBoundingVolumeData(const hkAabb &);
protected:
    void removeNullOverlapListeners();
    void removeNullPhantomListeners();
public:
    static const hkInternalClassMember Members[];
protected:
    hkArray<hkpPhantomOverlapListener *, hkContainerHeapAllocator> m_overlapListeners;
    hkArray<hkpPhantomListener *, hkContainerHeapAllocator> m_phantomListeners;
};
