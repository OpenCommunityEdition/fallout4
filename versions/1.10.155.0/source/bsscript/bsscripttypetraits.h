#pragma once
#include <utility>
#include "bscore/bscoretypes.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"

namespace BSScript { class IVirtualMachine; }

namespace BSScript {

// How the object that a native function is called on is passed: a pointer to it.
template <class T>
struct SelfTraits {
    typedef T *Type;

    static T *TypeToPointer(Type &arSelf) {
        return arSelf;
    }

    static bool IsValid(Type &arSelf) {
        return arSelf != 0;
    }
};

// How a type of the game is converted to a script variable and back. Only the specializations exist.
template <class T>
struct TypeTraits;

template <>
struct TypeTraits<void> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo();
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static void ExtractFromVariable(const Variable &, IVirtualMachine &) {}

    static void GetFromStackFrame(const StackFrame &, unsigned int, unsigned int, IVirtualMachine &) {}

    static Variable CreateVarFromValue(IVirtualMachine &) {
        return Variable::QNoneValue();
    }
};

template <>
struct TypeTraits<Variable> {
    static TypeInfo QTypeInfo(IVirtualMachine &) {
        return TypeInfo(TypeInfo::VAR);
    }

    static bool TypeMatches(const Variable &, IVirtualMachine &) {
        return true;
    }

    static Variable ExtractFromVariable(const Variable &akVar, IVirtualMachine &) {
        return akVar.AsVar();
    }

    static Variable GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint), arVM) : Variable();
    }

    static Variable CreateVarFromValue(Variable akValue, IVirtualMachine &arVM) {
        if (akValue.QType().GetRawType() == TypeInfo::VAR)
            return std::move(akValue);
        Variable var(QTypeInfo(arVM));
        var.FromVar(akValue);
        return var;
    }
};

}  // namespace BSScript

#include "bsscript/bsscripttypetraitsint.inl"
#include "bsscript/bsscripttypetraitsfloat.inl"
#include "bsscript/bsscripttypetraitsbool.inl"
#include "bsscript/bsscripttypetraitsstring.inl"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscripttypetraitsstruct.inl"
#include "bsscript/bsscripttypetraitsarray.inl"
