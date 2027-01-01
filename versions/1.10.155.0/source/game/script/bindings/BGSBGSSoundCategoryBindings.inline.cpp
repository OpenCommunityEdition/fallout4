// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSSoundCategoryBindings.cpp, because its code used them.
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
#include "shared/tesforms/gameplay/bgssoundcategory.h"

template BSScript::NativeFunction0<BGSSoundCategory, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundCategory *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSSoundCategory, void, float>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundCategory *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSSoundCategory, void>::~NativeFunction0();
template BSScript::NativeFunction1<BGSSoundCategory, void, float>::~NativeFunction1();
template bool BSScript::NativeFunction0<BGSSoundCategory, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSSoundCategory, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundCategory *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSSoundCategory, void, float>::StubHandler<void, float, 0, BSScript::NativeFunction1<BGSSoundCategory, void, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundCategory *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSSoundCategory * BSScript::TypeTraits<BGSSoundCategory *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSSoundCategory, void>::HasStub() const;
template bool BSScript::NativeFunction1<BGSSoundCategory, void, float>::HasStub() const;
template bool BSScript::SelfTraits<BGSSoundCategory>::IsValid(BGSSoundCategory *&);
template bool BSScript::NativeFunction0<BGSSoundCategory, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSSoundCategory, void, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSSoundCategory *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSSoundCategory * BSScript::SelfTraits<BGSSoundCategory>::TypeToPointer(BGSSoundCategory *&);
