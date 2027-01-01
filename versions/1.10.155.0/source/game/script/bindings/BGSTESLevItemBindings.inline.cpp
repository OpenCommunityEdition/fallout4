// The inline functions and templates of headers that the original's compiler wrote out for BGSTESLevItemBindings.cpp, because its code used them.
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
#include "shared/tesforms/objects/teslevitem.h"

template BSScript::NativeFunction0<TESLevItem, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESLevItem *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<TESLevItem, void, TESForm *, unsigned int, unsigned int>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESLevItem *, TESForm *, unsigned int, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESLevItem, void>::~NativeFunction0();
template BSScript::NativeFunction3<TESLevItem, void, TESForm *, unsigned int, unsigned int>::~NativeFunction3();
template bool BSScript::NativeFunction0<TESLevItem, void>::StubHandler<void, 0, BSScript::NativeFunction0<TESLevItem, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESLevItem *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<TESLevItem, void, TESForm *, unsigned int, unsigned int>::StubHandler<void, TESForm *, unsigned int, unsigned int, 0, BSScript::NativeFunction3<TESLevItem, void, TESForm *, unsigned int, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESLevItem *, TESForm *, unsigned int, unsigned int), TESForm *, unsigned int, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESLevItem * BSScript::TypeTraits<TESLevItem *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESLevItem, void>::HasStub() const;
template bool BSScript::NativeFunction3<TESLevItem, void, TESForm *, unsigned int, unsigned int>::HasStub() const;
template bool BSScript::SelfTraits<TESLevItem>::IsValid(TESLevItem *&);
template bool BSScript::NativeFunction0<TESLevItem, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<TESLevItem, void, TESForm *, unsigned int, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESLevItem *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESLevItem * BSScript::SelfTraits<TESLevItem>::TypeToPointer(TESLevItem *&);
