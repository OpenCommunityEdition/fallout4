// The inline functions and templates of headers that the original's compiler wrote out for BGSTESFurnitureBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesfurniture.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
template BSScript::NativeFunction0<TESFurniture, TESForm *>::NativeFunction0(char const *, char const *, TESForm * (*)(BSScript::IVirtualMachine *, unsigned int, TESFurniture *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESFurniture, TESForm *>::~NativeFunction0();
template bool BSScript::NativeFunction0<TESFurniture, TESForm *>::StubHandler<TESForm *, 0, BSScript::NativeFunction0<TESFurniture, TESForm *>::DummyStruct>::CallStub(BSScript::Variable &, TESForm * (*)(BSScript::IVirtualMachine *, unsigned int, TESFurniture *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESFurniture * BSScript::TypeTraits<TESFurniture *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESFurniture, TESForm *>::HasStub() const;
template bool BSScript::SelfTraits<TESFurniture>::IsValid(TESFurniture *&);
template bool BSScript::NativeFunction0<TESFurniture, TESForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESFurniture *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESFurniture * BSScript::SelfTraits<TESFurniture>::TypeToPointer(TESFurniture *&);
