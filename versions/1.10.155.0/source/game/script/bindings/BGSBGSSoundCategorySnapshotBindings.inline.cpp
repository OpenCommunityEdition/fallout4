// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSSoundCategorySnapshotBindings.cpp, because its code used them.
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
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundCategorySnapshot *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundCategorySnapshot *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>::~NativeFunction0();
template BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>::~NativeFunction1();
template bool BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundCategorySnapshot *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>::StubHandler<void, float, 0, BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundCategorySnapshot *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSSoundCategorySnapshot * BSScript::TypeTraits<BGSSoundCategorySnapshot *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template struct Emit<float (*)(const BSScript::StackFrame &, unsigned int, unsigned int, BSScript::IVirtualMachine &), &BSScript::TypeTraits<float>::GetFromStackFrame>;
template bool BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>::HasStub() const;
template bool BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>::HasStub() const;
template bool BSScript::SelfTraits<BGSSoundCategorySnapshot>::IsValid(BGSSoundCategorySnapshot *&);
template bool BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSSoundCategorySnapshot *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSSoundCategorySnapshot * BSScript::SelfTraits<BGSSoundCategorySnapshot>::TypeToPointer(BGSSoundCategorySnapshot *&);
