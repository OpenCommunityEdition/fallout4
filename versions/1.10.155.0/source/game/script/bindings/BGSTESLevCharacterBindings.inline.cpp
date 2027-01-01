// The inline functions and templates of headers that the original's compiler wrote out for BGSTESLevCharacterBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/objects/teslevcharacter.h"

template BSScript::NativeFunction0<TESLevCharacter, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESLevCharacter *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESLevCharacter, void, TESForm *, unsigned int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESLevCharacter *, TESForm *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESLevCharacter, void>::~NativeFunction0();
template BSScript::NativeFunction2<TESLevCharacter, void, TESForm *, unsigned int>::~NativeFunction2();
template bool BSScript::NativeFunction0<TESLevCharacter, void>::StubHandler<void, 0, BSScript::NativeFunction0<TESLevCharacter, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESLevCharacter *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESLevCharacter, void, TESForm *, unsigned int>::StubHandler<void, TESForm *, unsigned int, 0, BSScript::NativeFunction2<TESLevCharacter, void, TESForm *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESLevCharacter *, TESForm *, unsigned int), TESForm *, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESLevCharacter * BSScript::TypeTraits<TESLevCharacter *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESLevCharacter, void>::HasStub() const;
template bool BSScript::NativeFunction2<TESLevCharacter, void, TESForm *, unsigned int>::HasStub() const;
template bool BSScript::SelfTraits<TESLevCharacter>::IsValid(TESLevCharacter *&);
template bool BSScript::NativeFunction0<TESLevCharacter, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESLevCharacter, void, TESForm *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESLevCharacter *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESLevCharacter * BSScript::SelfTraits<TESLevCharacter>::TypeToPointer(TESLevCharacter *&);
