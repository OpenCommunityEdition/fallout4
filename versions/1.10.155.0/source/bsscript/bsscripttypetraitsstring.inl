#pragma once
#include "bscore/bsstring.h"
#include "bssystem/bsfixedstring.h"
#include "bsscript/bsscripttypetraits.h"

namespace BSScript {

template <>
struct TypeTraits<BSFixedString> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::STRING);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static Variable CreateVarFromValue(const BSFixedString &aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromString(aValue);
        return var;
    }
};

template <>
struct TypeTraits<const BSFixedString *> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::STRING);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static const BSFixedString *ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsStringPointer();
    }

    static const BSFixedString *GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                  IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0;
    }

    static Variable CreateVarFromValue(const BSFixedString *aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        if (aValue)
            var.FromString(*aValue);
        return var;
    }
};

template <>
struct TypeTraits<const BSFixedString &> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::STRING);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static const BSFixedString &ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsStringReference();
    }

    static const BSFixedString &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                  IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint),
                                                                    arVM) : BSFixedString::QEmptyString();
    }

    static Variable CreateVarFromValue(const BSFixedString &aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromString(aValue);
        return var;
    }
};

template <>
struct TypeTraits<BSStringT<char, -1, DynamicMemoryManagementPol>> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::STRING);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static Variable CreateVarFromValue(BSStringT<char, -1, DynamicMemoryManagementPol> aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromString(BSFixedString(aValue.QString()));
        return var;
    }
};

template <>
struct TypeTraits<const BSStringT<char, -1, DynamicMemoryManagementPol> *> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::STRING);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static Variable CreateVarFromValue(const BSStringT<char, -1, DynamicMemoryManagementPol> *aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        if (aValue)
            var.FromString(BSFixedString(aValue->QString()));
        return var;
    }
};

template <>
struct TypeTraits<const BSStringT<char, -1, DynamicMemoryManagementPol> &> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::STRING);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static Variable CreateVarFromValue(const BSStringT<char, -1, DynamicMemoryManagementPol> &aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromString(BSFixedString(aValue.QString()));
        return var;
    }
};

}  // namespace BSScript
