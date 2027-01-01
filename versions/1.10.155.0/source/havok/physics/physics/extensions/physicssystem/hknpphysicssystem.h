#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/hknptypes.h"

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
    HK_DECLARE_CLASS_ALLOCATOR(hknpPhysicsSystemData);
    static const hkClass &staticClass();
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
    hknpPhysicsSystemData &operator=(const hknpPhysicsSystemData &);
public:
    static const hkInternalClassMember Members[];
    hkArray<hknpMaterial, hkContainerHeapAllocator> m_materials;
    hkArray<hknpMotionProperties, hkContainerHeapAllocator> m_motionProperties;
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
    hkArray<hknpBodyCinfo, hkContainerHeapAllocator> m_bodyCinfos;
    hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedObjects;
    hkStringPtr m_name;
};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    enum Flags {
        CLONE_POWERABLE_CONSTRAINT_DATAS = 1,
        FORCE_EXPORTABLE_CONSTRAINTS,
        CREATE_CONSTRAINTS = 4,
        DEFAULT_FLAGS,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpPhysicsSystem);
    hknpPhysicsSystem(const hknpPhysicsSystemData *, hknpWorld *, const hkTransformf &, hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, Flags);
    virtual ~hknpPhysicsSystem();
    const hknpPhysicsSystemData *getData() const;
    const hknpWorld *getWorld() const;
    hknpWorld *accessWorld();
    const hkArray<hknpBodyId, hkContainerHeapAllocator> &getBodyIds() const { return m_bodyIds; }
    hkArray<hknpBodyId, hkContainerHeapAllocator> &accessBodyIds();
    const hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> &getConstraints() const {
        return m_constraintIds;
    }
    hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> &accessConstraints();
    void addToWorld(hknpWorld::AdditionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>, hknpActivationMode::Enum);
    void removeFromWorld();
    void disableCollisionsBetweenConstraintBodies(int);
    void onBodyDestroyedSignal(hknpWorld *, hknpBodyId);
    void onConstraintDestroyedSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
protected:
    void createConstraints(hknpWorld *, Flags);
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> m_constraintIds;
};
