// The inline functions and templates of headers that the original's compiler wrote out for BGSIngredientItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/magic/ingredientitem.h"

template BSScript::NativeFunction0<IngredientItem, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, IngredientItem *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<IngredientItem, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, IngredientItem *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<IngredientItem, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, IngredientItem *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<IngredientItem, void, unsigned int>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, IngredientItem *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<IngredientItem, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<IngredientItem, void>::~NativeFunction0();
template BSScript::NativeFunction0<IngredientItem, bool>::~NativeFunction0();
template BSScript::NativeFunction1<IngredientItem, void, unsigned int>::~NativeFunction1();
template bool BSScript::NativeFunction0<IngredientItem, unsigned int>::StubHandler<unsigned int, 0, BSScript::NativeFunction0<IngredientItem, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, IngredientItem *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<IngredientItem, void>::StubHandler<void, 0, BSScript::NativeFunction0<IngredientItem, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, IngredientItem *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<IngredientItem, void, unsigned int>::StubHandler<void, unsigned int, 0, BSScript::NativeFunction1<IngredientItem, void, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, IngredientItem *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<IngredientItem, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<IngredientItem, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, IngredientItem *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template IngredientItem * BSScript::TypeTraits<IngredientItem *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<IngredientItem, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<IngredientItem, void>::HasStub() const;
template bool BSScript::NativeFunction0<IngredientItem, bool>::HasStub() const;
template bool BSScript::NativeFunction1<IngredientItem, void, unsigned int>::HasStub() const;
template bool BSScript::SelfTraits<IngredientItem>::IsValid(IngredientItem *&);
template bool BSScript::NativeFunction0<IngredientItem, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<IngredientItem, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<IngredientItem, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<IngredientItem, void, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<IngredientItem *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template IngredientItem * BSScript::SelfTraits<IngredientItem>::TypeToPointer(IngredientItem *&);
