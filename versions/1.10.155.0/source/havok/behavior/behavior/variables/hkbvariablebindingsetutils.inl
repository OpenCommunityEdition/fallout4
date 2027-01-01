#pragma once
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"

// Copies a variable to the member that is bound to it, or the other way for an output. Only an output is kept between the bounds.
template <class VariableType, class MemberType>
void hkbVariableBindingSetUtils::VariableToMemberCopier<VariableType, MemberType>::copy(hkbSyncVariableSetup & setup, hkbVariableValue & variable,
                                                                                        int variableIndex, MemberType * member, bool isOutput) {
    if (isOutput) {
        VariableType value = MemberTypeToVariableTypeConverter<VariableType, MemberType>::convert(member);
        if (setup.m_variableBounds && variableIndex < setup.m_numMinMaxVariableValues) {
            const VariableType min = setup.m_variableBounds[variableIndex].m_min.get<VariableType>();
            const VariableType max = setup.m_variableBounds[variableIndex].m_max.get<VariableType>();
            value = value < min ? min : value > max ? max : value;
        }
        variable.set<VariableType>(value);
    } else {
        *member = static_cast<MemberType>(variable.get<VariableType>());
    }
}

// Returns whether the member changed.
template <class VariableType>
bool hkbVariableBindingSetUtils::VariableToMemberCopier<VariableType, hkBool>::copy(hkbVariableValue & variable, int, hkBool * member, bool isOutput) {
    if (isOutput) {
        variable.set<VariableType>(static_cast<VariableType>(static_cast<bool>(*member)));
        return false;
    }
    const hkBool previous = *member;
    *member = variable.get<VariableType>() != 0;
    return previous != *member;
}
