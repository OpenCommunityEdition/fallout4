#pragma once

namespace BSScript { class IVirtualMachine; class TypeInfo; class Variable; }

namespace BSScript {

template <class T>
struct TypeTraits {
    static BSScript::TypeInfo QTypeInfo(BSScript::IVirtualMachine & arVM);
    static bool TypeMatches(const BSScript::Variable & akVar, BSScript::IVirtualMachine & arVM);
    // TODO ExtractFromVariable: its parameters differ between instantiations
    // TODO GetFromStackFrame: its parameters differ between instantiations
    // TODO CreateVarFromValue: its parameters differ between instantiations
};

}  // namespace BSScript
