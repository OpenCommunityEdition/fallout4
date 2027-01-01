#pragma once
#include "bsscript/bsscripttypetraits.h"

namespace BSScript {

template <>
struct TypeTraits<bool> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::BOOL);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static bool ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsBool();
    }

    static bool GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : false;
    }

    static Variable CreateVarFromValue(bool aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromBool(aValue);
        return var;
    }
};

}  // namespace BSScript
