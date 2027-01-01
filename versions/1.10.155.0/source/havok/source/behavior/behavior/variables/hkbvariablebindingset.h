#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbBindable;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbSyncVariableSetup;

class hkbVariableBindingSet : public hkReferencedObject {
public:
    struct Binding {
        enum BindingType {
            BINDING_TYPE_VARIABLE,
            BINDING_TYPE_CHARACTER_PROPERTY,
        };
        enum InternalBindingFlags {
            FLAG_NONE,
            FLAG_OUTPUT,
        };
        static const hkClass & staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Binding);
        Binding(hkFinishLoadedObjectFlag flag) : m_memberPath(flag) {}
        Binding(const char *, int, hkbVariableBindingSet::Binding::BindingType, signed char);
        Binding();
        static const hkInternalClassMember Members[0];
        hkStringPtr m_memberPath;  // 0x0
    private:
        const hkClass * m_memberClass;  // 0x8
        int m_offsetInObjectPlusOne;  // 0x10
        int m_offsetInArrayPlusOne;  // 0x14
        int m_rootVariableIndex;  // 0x18
    public:
        int m_variableIndex;  // 0x1c
        signed char m_bitIndex;  // 0x20
        hkEnum<hkbVariableBindingSet::Binding::BindingType, signed char> m_bindingType;  // 0x21
    private:
        hkEnum<hkClassMember::Type, unsigned char> m_memberType;  // 0x22
        signed char m_variableType;  // 0x23
        hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags, signed char> m_flags;  // 0x24
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbVariableBindingSet);
    static const hkClass & staticClass();
    hkbVariableBindingSet(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_bindings(flag) {}
    hkbVariableBindingSet() : m_indexOfBindingToEnable(-1), m_hasOutputBinding(false), m_initializedOffsets(false) {}
    virtual ~hkbVariableBindingSet();
    void copyVariablesToMembers(hkbSyncVariableSetup &, bool, hkbBindable *, hkbBehaviorGraph *);
    void copyVariableToEnable(hkbSyncVariableSetup &, hkbBindable *, hkbBehaviorGraph *);
    void addBinding(const char *, int, hkbVariableBindingSet::Binding::BindingType, int);
    void removeBinding(const char *, int, hkbVariableBindingSet::Binding::BindingType, int);
    void removeBinding(int);
    void removeAllBindings();
    void removeBindingsByType(hkbVariableBindingSet::Binding::BindingType);
    int numBindings() { return m_bindings.getSize(); }
    const hkbVariableBindingSet::Binding & getBinding(int index) { return m_bindings.begin()[index]; }
    const hkbVariableBindingSet::Binding * findBindingByMemberPath(const char *) const;
    int getIndexOfBindingToEnable() { return m_indexOfBindingToEnable; }
    unsigned int hasOutputBinding() { return m_hasOutputBinding; }
    void initMemberOffsets(hkbBindable *);
private:
    void initMemberOffsetsInternal(hkbVariableBindingSet::Binding &, hkbBindable *);
public:
    static const hkInternalClassMember Members[0];
private:
    hkArray<hkbVariableBindingSet::Binding, hkContainerHeapAllocator> m_bindings;  // 0x10
    int m_indexOfBindingToEnable;  // 0x20
    hkBool m_hasOutputBinding;  // 0x24
    hkBool m_initializedOffsets;  // 0x25
};
