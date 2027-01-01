#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbBindable;
class hkbBindableCollector;
class hkbVariableBindingSet;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbSyncVariableSetup;

class hkbBindableCollector {
public:
    virtual void collectBindable(hkbBindable *) = 0;
    virtual ~hkbBindableCollector();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkbBindable : public hkReferencedObject {
public:
    class CacheBindablesCollector : public hkbBindableCollector {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual void collectBindable(hkbBindable *);
        hkbBindable * m_rootBindable;  // 0x8
    };
    virtual void collectBindables(hkbBindableCollector &);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbBindable(hkFinishLoadedObjectFlag);
protected:
    hkbBindable(const hkbBindable &);
public:
    hkbBindable();
    virtual ~hkbBindable();
    void setVariableBindings(hkbVariableBindingSet *);
    hkbVariableBindingSet * getVariableBindings() const;
    bool hasBindings() const;
    bool hasEnableChanged() const;
    void orHasEnableChanged(bool);
    void clearHasEnableChanged();
protected:
    static unsigned int copyVariablesToMembersInternal(hkbBindable *, hkbSyncVariableSetup &, hkbVariableBindingSet &, hkbBehaviorGraph &, bool);
    static void copyVariableToEnableInternal(hkbBindable *, hkbSyncVariableSetup &, hkbVariableBindingSet &, hkbBehaviorGraph &);
private:
    void cacheBindables();
public:
    static const hkInternalClassMember Members[0];
private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // 0x10
    hkArray<hkbBindable *, hkContainerHeapAllocator> m_cachedBindables;  // 0x18
    hkBool m_areBindablesCached;  // 0x28
    hkBool m_hasEnableChanged;  // 0x29
};
