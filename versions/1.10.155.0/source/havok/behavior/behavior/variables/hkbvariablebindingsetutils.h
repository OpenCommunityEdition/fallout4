#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<bool, hkBool> ?$VariableToMemberCopier@_NVhkBool@@;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<bool, signed char> ?$VariableToMemberCopier@_NC;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<bool, short> ?$VariableToMemberCopier@_NF;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<bool, int> ?$VariableToMemberCopier@_NH;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<bool, float> ?$VariableToMemberCopier@_NM;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, hkBool> ?$VariableToMemberCopier@CVhkBool@@;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, signed char> ?$VariableToMemberCopier@CC;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, short> ?$VariableToMemberCopier@CF;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, int> ?$VariableToMemberCopier@CH;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, float> ?$VariableToMemberCopier@CM;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<short, hkBool> ?$VariableToMemberCopier@FVhkBool@@;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<short, signed char> ?$VariableToMemberCopier@FC;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<short, short> ?$VariableToMemberCopier@FF;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<short, int> ?$VariableToMemberCopier@FH;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<short, float> ?$VariableToMemberCopier@FM;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<int, hkBool> ?$VariableToMemberCopier@HVhkBool@@;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<int, signed char> ?$VariableToMemberCopier@HC;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<int, short> ?$VariableToMemberCopier@HF;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<int, int> ?$VariableToMemberCopier@HH;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<int, float> ?$VariableToMemberCopier@HM;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<float, hkBool> ?$VariableToMemberCopier@MVhkBool@@;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<float, signed char> ?$VariableToMemberCopier@MC;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<float, short> ?$VariableToMemberCopier@MF;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<float, int> ?$VariableToMemberCopier@MH;
    typedef hkbVariableBindingSetUtils::VariableToMemberCopier<float, float> ?$VariableToMemberCopier@MM;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<bool, signed char> ?$MemberTypeToVariableTypeConverter@_NC;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<bool, short> ?$MemberTypeToVariableTypeConverter@_NF;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<bool, int> ?$MemberTypeToVariableTypeConverter@_NH;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<bool, float> ?$MemberTypeToVariableTypeConverter@_NM;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char, signed char> ?$MemberTypeToVariableTypeConverter@CC;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char, short> ?$MemberTypeToVariableTypeConverter@CF;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char, int> ?$MemberTypeToVariableTypeConverter@CH;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char, float> ?$MemberTypeToVariableTypeConverter@CM;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short, signed char> ?$MemberTypeToVariableTypeConverter@FC;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short, short> ?$MemberTypeToVariableTypeConverter@FF;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short, int> ?$MemberTypeToVariableTypeConverter@FH;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short, float> ?$MemberTypeToVariableTypeConverter@FM;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, signed char> ?$MemberTypeToVariableTypeConverter@HC;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, short> ?$MemberTypeToVariableTypeConverter@HF;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, int> ?$MemberTypeToVariableTypeConverter@HH;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, float> ?$MemberTypeToVariableTypeConverter@HM;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<float, signed char> ?$MemberTypeToVariableTypeConverter@MC;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<float, short> ?$MemberTypeToVariableTypeConverter@MF;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<float, int> ?$MemberTypeToVariableTypeConverter@MH;
    typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<float, float> ?$MemberTypeToVariableTypeConverter@MM;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void copyVariablesToMembersInternal(hkbSyncVariableSetup &, const hkbVariableBindingSet::Binding &, const bool, hkbBindable *, bool);
private:
    static void * computeMemberDataPtr(const hkbVariableBindingSet::Binding &, hkbBindable *);
};
