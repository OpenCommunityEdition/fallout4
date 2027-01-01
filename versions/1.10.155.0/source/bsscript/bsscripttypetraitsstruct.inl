#pragma once
#include "bsscript/bsscriptstruct.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscripttypetraits.h"

namespace BSScript {

template <>
struct TypeTraits<BSTSmartPointer<Struct>> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::STRUCT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &) {
        return akVar.QType().GetRawType() == TypeInfo::STRUCT;
    }

    static Variable CreateVarFromValue(const BSTSmartPointer<Struct> &apValue, IVirtualMachine &arVM) {
        TypeInfo type(QTypeInfo(arVM));
        if (apValue) {
            BSTSmartPointer<StructTypeInfo> pStructType;
            apValue->QStructType(pStructType);
            type = TypeInfo(pStructType, false);
        }
        Variable var(type);
        var.FromStruct(apValue);
        return var;
    }
};

template <>
struct TypeTraits<const BSTSmartPointer<Struct> &> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::STRUCT);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &) {
        return akVar.QType().GetRawType() == TypeInfo::STRUCT;
    }

    static const BSTSmartPointer<Struct> &ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsStructReference();
    }

    static const BSTSmartPointer<Struct> &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                            IVirtualMachine &arVM) {
        static const BSTSmartPointer<Struct> pInvalidValue;
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : pInvalidValue;
    }

    static Variable CreateVarFromValue(const BSTSmartPointer<Struct> &apValue, IVirtualMachine &arVM) {
        TypeInfo type(QTypeInfo(arVM));
        if (apValue) {
            BSTSmartPointer<StructTypeInfo> pStructType;
            apValue->QStructType(pStructType);
            type = TypeInfo(pStructType, false);
        }
        Variable var(type);
        var.FromStruct(apValue);
        return var;
    }
};

}  // namespace BSScript
