#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldcinfo.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpRefWorldCinfo(hkFinishLoadedObjectFlag);
    hknpRefWorldCinfo();
    static const hkInternalClassMember Members[0];
    hknpWorldCinfo m_info;  // 0x10
};

class hknpPhysicsSceneData : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpPhysicsSceneData(hkFinishLoadedObjectFlag);
    hknpPhysicsSceneData();
    virtual ~hknpPhysicsSceneData();
    void addWorld(const hknpWorld *);
    const hknpWorldCinfo * getWorldCinfo() const;
    void setWorldCinfo(const hknpWorldCinfo *);
    hknpPhysicsSystemData * getSystemByName(const char *);
    hknpBodyId getBodyByName(hkStringPtr) const;
    const hknpBodyCinfo * getBodyCinfo(hknpBodyId) const;
    hknpBodyCinfo * accessBodyCinfo(hknpBodyId);
    void tryRemoveShape(const hknpShape *);
    const hknpPhysicsSystemData * getBodySystem(hknpBodyId &) const;
    hknpPhysicsSystemData * accessBodySystem(hknpBodyId &);
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hknpPhysicsSystemData>, hkContainerHeapAllocator> m_systemDatas;  // 0x10
protected:
    hknpRefWorldCinfo * m_worldCinfo;  // 0x20
};
