#pragma once
#include "bsscript/bsscriptarraywrapper.h"

namespace BSScript {

template <class T>
struct TypeTraits<ArrayWrapper<T> > {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        return ArrayWrapper<T>::QTypeInfo(arVM);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return akVar.QType() == QTypeInfo(arVM);
    }

    static ArrayWrapper<T> ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        return ArrayWrapper<T>(akVar, arVM);
    }

    static ArrayWrapper<T> GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                             IVirtualMachine &arVM) {
        return auiIndex < akFrame.QElementCount() ? ExtractFromVariable(akFrame.GetVariable(auiIndex, auiPageHint),
                                                                    arVM) : ArrayWrapper<T>(arVM);
    }

    static Variable CreateVarFromValue(ArrayWrapper<T> aValue, IVirtualMachine &) {
        return aValue.QVariable();
    }
};

}  // namespace BSScript
