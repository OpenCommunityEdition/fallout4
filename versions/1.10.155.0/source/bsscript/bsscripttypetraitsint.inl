#pragma once
#include "bsscript/bsscripttypetraits.h"

namespace BSScript {

template <>
struct TypeTraits<int> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::INT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static int ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsInt();
    }

    static int GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0;
    }

    static Variable CreateVarFromValue(int aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromInt(aValue);
        return var;
    }
};

template <>
struct TypeTraits<const int *> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::INT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static const int *ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsIntPointer();
    }

    static const int *GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0;
    }

    static Variable CreateVarFromValue(const int *aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        if (aValue)
            var.FromInt(*aValue);
        return var;
    }
};

template <>
struct TypeTraits<const int &> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::INT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static const int &ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsIntReference();
    }

    static const int &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        static const int invalidValue = 0;
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : invalidValue;
    }

    static Variable CreateVarFromValue(const int &aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromInt(aValue);
        return var;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::INT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static unsigned int ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        int iValue = akVar.AsInt();
        if (iValue < 0)
            iValue = 0;
        return iValue;
    }

    static unsigned int GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                          IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0;
    }

    static Variable CreateVarFromValue(unsigned int aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromInt(aValue);
        return var;
    }
};

}  // namespace BSScript
