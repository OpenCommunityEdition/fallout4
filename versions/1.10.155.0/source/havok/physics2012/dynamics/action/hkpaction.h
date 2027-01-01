#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStepInfo;
class hkpEntity;
class hkpPhantom;
class hkpSimulationIsland;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpAction : public hkReferencedObject {
public:
    virtual void applyAction(const hkStepInfo &) = 0;
    virtual void getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &) = 0;
    virtual void getPhantoms(hkArray<hkpPhantom *, hkContainerHeapAllocator> &);
    virtual void entityRemovedCallback(hkpEntity *) = 0;
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const = 0;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpAction);
    hkpAction(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag) {}
    hkpAction(unsigned __int64);
    virtual ~hkpAction() {}
    hkpWorld *getWorld() { return m_world; }
    unsigned __int64 getUserData() const { return m_userData; }
    void setUserData(unsigned __int64 data) { m_userData = data; }
    const char *getName() const;
    void setName(const char *);
    hkpSimulationIsland *getSimulationIsland() { return m_island; }
    void setSimulationIsland(hkpSimulationIsland *);
    void setWorld(hkpWorld *);
    static const hkInternalClassMember Members[];
private:
    hkpWorld *m_world;
    hkpSimulationIsland *m_island;
protected:
    unsigned __int64 m_userData;
    hkStringPtr m_name;
};
