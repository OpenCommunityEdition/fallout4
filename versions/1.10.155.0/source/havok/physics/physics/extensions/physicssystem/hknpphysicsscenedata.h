#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/world/hknpworldcinfo.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hknpPhysicsSystemData;
class hknpRefWorldCinfo;
class hknpShape;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpWorldCinfo;
template <class T> class hkRefPtr;

class hknpRefWorldCinfo : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpRefWorldCinfo);
    static const hkClass &staticClass();
    hknpRefWorldCinfo(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_info(flag) {}
    hknpRefWorldCinfo() {}
    static const hkInternalClassMember Members[];
    hknpWorldCinfo m_info;
};

class hknpPhysicsSceneData : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpPhysicsSceneData);
    static const hkClass &staticClass();
    hknpPhysicsSceneData(hkFinishLoadedObjectFlag);
    hknpPhysicsSceneData();
    virtual ~hknpPhysicsSceneData();
    void addWorld(const hknpWorld *);
    const hknpWorldCinfo *getWorldCinfo() const;
    void setWorldCinfo(const hknpWorldCinfo *);
    hknpPhysicsSystemData *getSystemByName(const char *);
    hknpBodyId getBodyByName(hkStringPtr) const;
    const hknpBodyCinfo *getBodyCinfo(hknpBodyId) const;
    hknpBodyCinfo *accessBodyCinfo(hknpBodyId);
    void tryRemoveShape(const hknpShape *);
    const hknpPhysicsSystemData *getBodySystem(hknpBodyId &) const;
    hknpPhysicsSystemData *accessBodySystem(hknpBodyId &);
    static const hkInternalClassMember Members[];
    hkArray<hkRefPtr<hknpPhysicsSystemData>, hkContainerHeapAllocator> m_systemDatas;
protected:
    hknpRefWorldCinfo *m_worldCinfo;
};
