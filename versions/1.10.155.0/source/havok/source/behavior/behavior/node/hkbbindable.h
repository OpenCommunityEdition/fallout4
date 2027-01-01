#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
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
    virtual ~hkbBindableCollector() {}
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbBindableCollector);
};

class hkbBindable : public hkReferencedObject {
public:
    class CacheBindablesCollector : public hkbBindableCollector {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CacheBindablesCollector);
        virtual void collectBindable(hkbBindable *);
        hkbBindable * m_rootBindable;  // 0x8
    };
    virtual void collectBindables(hkbBindableCollector &);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
    HK_DECLARE_CLASS_ALLOCATOR(hkbBindable);
    static const hkClass & staticClass();
    hkbBindable(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_variableBindingSet(flag), m_cachedBindables(flag) {}
protected:
    hkbBindable(const hkbBindable &);
public:
    hkbBindable() : m_areBindablesCached(false), m_hasEnableChanged(false) {}
    virtual ~hkbBindable();
    void setVariableBindings(hkbVariableBindingSet *);
    hkbVariableBindingSet * getVariableBindings() const { return m_variableBindingSet; }
    bool hasBindings() const { return m_variableBindingSet != 0; }
    bool hasEnableChanged() const { return m_hasEnableChanged; }
    void orHasEnableChanged(bool abValue) {
        if (!m_hasEnableChanged && !abValue)
            m_hasEnableChanged = abValue;
        else
            m_hasEnableChanged = true;
    }
    void clearHasEnableChanged() { m_hasEnableChanged = false; }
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
