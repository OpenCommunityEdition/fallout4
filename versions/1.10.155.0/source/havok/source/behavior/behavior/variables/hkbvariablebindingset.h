#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Binding(hkFinishLoadedObjectFlag);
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbVariableBindingSet(hkFinishLoadedObjectFlag);
    hkbVariableBindingSet();
    virtual ~hkbVariableBindingSet();
    void copyVariablesToMembers(hkbSyncVariableSetup &, bool, hkbBindable *, hkbBehaviorGraph *);
    void copyVariableToEnable(hkbSyncVariableSetup &, hkbBindable *, hkbBehaviorGraph *);
    void addBinding(const char *, int, hkbVariableBindingSet::Binding::BindingType, int);
    void removeBinding(const char *, int, hkbVariableBindingSet::Binding::BindingType, int);
    void removeBinding(int);
    void removeAllBindings();
    void removeBindingsByType(hkbVariableBindingSet::Binding::BindingType);
    int numBindings();
    const hkbVariableBindingSet::Binding & getBinding(int index);
    const hkbVariableBindingSet::Binding * findBindingByMemberPath(const char *) const;
    int getIndexOfBindingToEnable();
    unsigned int hasOutputBinding();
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
