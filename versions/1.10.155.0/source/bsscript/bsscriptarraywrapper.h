#pragma once
#include "bsscript/bsscriptvariable.h"

namespace BSScript { class IVirtualMachine; class TypeInfo; template <class T> class ArrayWrapper; }

namespace BSScript {

template <class T>
class ArrayWrapper {
public:
    ArrayWrapper(const BSScript::ArrayWrapper<T> & arVM);
    ArrayWrapper(const BSScript::Variable & akVarToWrap, BSScript::IVirtualMachine & arVM);
    ArrayWrapper(BSScript::IVirtualMachine & arVM);
    BSScript::ArrayWrapper<T> & operator=(const BSScript::ArrayWrapper<T> &);
    static BSScript::TypeInfo QTypeInfo(BSScript::IVirtualMachine & arVM);
    BSScript::Variable QVariable() const;
private:
    BSScript::Variable kWrappedVar;
};

}  // namespace BSScript
