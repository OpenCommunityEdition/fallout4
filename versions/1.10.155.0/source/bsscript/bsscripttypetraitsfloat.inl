#pragma once
#include "bsscript/bsscripttypetraits.h"

namespace BSScript {

template <>
struct TypeTraits<float> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::FLOAT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static float ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsFloat();
    }

    static float GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0.0f;
    }

    static Variable CreateVarFromValue(float aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromFloat(aValue);
        return var;
    }
};

template <>
struct TypeTraits<const float *> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::FLOAT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static const float *ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsFloatPointer();
    }

    static const float *GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                          IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : 0;
    }

    static Variable CreateVarFromValue(const float *aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        if (aValue)
            var.FromFloat(*aValue);
        return var;
    }
};

template <>
struct TypeTraits<const float &> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::FLOAT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static const float &ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsFloatReference();
    }

    static const float &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                          IVirtualMachine &arVM) {
        static const float invalidValue = 0.0f;
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : invalidValue;
    }

    static Variable CreateVarFromValue(const float &aValue, IVirtualMachine &arVM) {
        Variable var(QTypeInfo(arVM));
        var.FromFloat(aValue);
        return var;
    }
};

}  // namespace BSScript
