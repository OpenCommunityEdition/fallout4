#pragma once
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"

class hkBool;
class hkbBehaviorGraph;
class hkbBindable;
class hkbCharacterSetup;
class hkbVariableInfo;
class hkbVariableValueSet;
struct hkbSyncVariableSetup;
struct hkbVariableBounds;

struct __declspec(align(16)) hkbSyncVariableSetup {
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
    template <class VariableType, class MemberType>
    class VariableToMemberCopier {
    public:
        static void copy(hkbSyncVariableSetup & setup, hkbVariableValue & variable, int variableIndex, MemberType * member, bool isOutput);
    };

    template <class VariableType>
    class VariableToMemberCopier<VariableType, hkBool> {
    public:
        static bool copy(hkbVariableValue & variable, int variableIndex, hkBool * member, bool isOutput);
    };

    template <class VariableType, class MemberType>
    class MemberTypeToVariableTypeConverter {
    public:
        static VariableType convert(MemberType * member) { return static_cast<VariableType>(*member); }
    };

    template <class MemberType>
    class MemberTypeToVariableTypeConverter<bool, MemberType> {
    public:
        static bool convert(MemberType * member) { return *member != 0; }
    };

    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbVariableBindingSetUtils);
    static void copyVariablesToMembersInternal(hkbSyncVariableSetup &, const hkbVariableBindingSet::Binding &, const bool, hkbBindable *, bool);
private:
    static void * computeMemberDataPtr(const hkbVariableBindingSet::Binding &, hkbBindable *);

    template <class T>
    static bool checkIsFinite(T) { return true; }

    template <>
    static bool checkIsFinite<float>(float value) { return hkMath::isFinite(value); }
};

#include "havok/behavior/behavior/variables/hkbvariablebindingsetutils.inl"
