#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpConstraintCinfo;
class hknpMaterial;
class hknpMotionProperties;
class hknpPhysicsSystemData;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpCollisionFlags;
struct hknpConstraintIdDiscriminant;
struct hknpMaterialId;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionPropertiesId;
template <class T, class U> class hkFlags;
template <class T, int U, class V> struct hkHandle;
template <class T> class hkRefPtr;

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    virtual void checkConsistency() const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    hknpPhysicsSystemData(const hknpPhysicsSystemData &);
public:
    hknpPhysicsSystemData(hkFinishLoadedObjectFlag);
    hknpPhysicsSystemData();
    virtual ~hknpPhysicsSystemData();
    void addBodies(const hknpWorld *, const hknpBodyId *, int);
    void addWorld(const hknpWorld *, hknpCollisionFlags);
    hknpBodyId findBodyByName(const char *) const;
    void removeBody(hknpBodyId);
    void removeMotion(hknpMotionId);
    void removeMotionProperty(hknpMotionPropertiesId);
    void removeMaterial(hknpMaterialId);
    void removeConstraint(int);
    void collapse();
    void disableCollisionsBetweenConstraintBodies(int);
    bool isUnique(hknpMotionId) const;
    hknpMotionId addMotion(const hknpMotionCinfo &);
private:
    hknpPhysicsSystemData & operator=(const hknpPhysicsSystemData &);
public:
    static const hkInternalClassMember Members[0];
    hkArray<hknpMaterial, hkContainerHeapAllocator> m_materials;  // 0x10
    hkArray<hknpMotionProperties, hkContainerHeapAllocator> m_motionProperties;  // 0x20
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;  // 0x30
    hkArray<hknpBodyCinfo, hkContainerHeapAllocator> m_bodyCinfos;  // 0x40
    hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraintCinfos;  // 0x50
    hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedObjects;  // 0x60
    hkStringPtr m_name;  // 0x70
};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    enum Flags {
        CLONE_POWERABLE_CONSTRAINT_DATAS = 1,
        FORCE_EXPORTABLE_CONSTRAINTS,
        CREATE_CONSTRAINTS = 4,
        DEFAULT_FLAGS,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpPhysicsSystem(const hknpPhysicsSystemData *, hknpWorld *, const hkTransformf &, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, hknpPhysicsSystem::Flags);
    virtual ~hknpPhysicsSystem();
    const hknpPhysicsSystemData * getData() const;
    const hknpWorld * getWorld() const;
    hknpWorld * accessWorld();
    const hkArray<hknpBodyId, hkContainerHeapAllocator> & getBodyIds() const;
    hkArray<hknpBodyId, hkContainerHeapAllocator> & accessBodyIds();
    const hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> & getConstraints() const;
    hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> & accessConstraints();
    void addToWorld(hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, hknpActivationMode::Enum);
    void removeFromWorld();
    void disableCollisionsBetweenConstraintBodies(int);
    void onBodyDestroyedSignal(hknpWorld *, hknpBodyId);
    void onConstraintDestroyedSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
protected:
    void createConstraints(hknpWorld *, hknpPhysicsSystem::Flags);
    hkRefPtr<const hknpPhysicsSystemData> m_data;  // 0x10
    hkRefPtr<hknpWorld> m_world;  // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;  // 0x20
    hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> m_constraintIds;  // 0x30
};
