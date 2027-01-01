#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"

class hkBool;
class hkbBehaviorGraph;
class hkbBindable;
class hkbCharacterSetup;
class hkbVariableInfo;
class hkbVariableValueSet;
struct hkbSyncVariableSetup;
struct hkbVariableBounds;

struct hkbSyncVariableSetup {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbSyncVariableSetup);
    void setRootBehavior(hkbBehaviorGraph &);
    void setCurrentBehavior(hkbBehaviorGraph &);
    void setCharacterSetup(const hkbCharacterSetup &);
    hkbVariableValueSet * m_variableValues;  // 0x0
    hkbVariableValueSet * m_characterPropertyValues;  // 0x8
    const int * m_variableIdMap;  // 0x10
    const int * m_characterPropertyIdMap;  // 0x18
    hkbVariableInfo * m_variableInfos;  // 0x20
    hkbVariableInfo * m_characterPropertyInfos;  // 0x28
    hkbVariableBounds * m_variableBounds;  // 0x30
    int m_numVariableInfos;  // 0x38
    int m_numCharacterPropertyInfos;  // 0x3c
    int m_numMinMaxVariableValues;  // 0x40
    bool m_hasEnableChanged;  // 0x44
};

class hkbVariableBindingSetUtils {
public:
    template <class T, class U>
    class VariableToMemberCopier {
        // TODO copy: its parameters differ between instantiations
    };
    template <class T, class U>
    class MemberTypeToVariableTypeConverter {
    public:
        static T convert(U *);
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbVariableBindingSetUtils);
    static void copyVariablesToMembersInternal(hkbSyncVariableSetup &, const hkbVariableBindingSet::Binding &, const bool, hkbBindable *, bool);
private:
    static void * computeMemberDataPtr(const hkbVariableBindingSet::Binding &, hkbBindable *);
};
