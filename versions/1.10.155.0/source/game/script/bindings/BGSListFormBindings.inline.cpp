// The inline functions and templates of headers that the original's compiler wrote out for BGSListFormBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgslistform.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
template BSScript::NativeFunction0<BGSListForm, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSListForm, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSListForm, int, TESForm *>::NativeFunction1(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSListForm, TESForm *, unsigned int>::NativeFunction1(char const *, char const *, TESForm * (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSListForm, void, TESForm *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSListForm, bool, TESForm *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSListForm, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<BGSListForm, void>::~NativeFunction0();
template BSScript::NativeFunction1<BGSListForm, int, TESForm *>::~NativeFunction1();
template BSScript::NativeFunction1<BGSListForm, TESForm *, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<BGSListForm, void, TESForm *>::~NativeFunction1();
template BSScript::NativeFunction1<BGSListForm, bool, TESForm *>::~NativeFunction1();
template bool BSScript::NativeFunction1<BGSListForm, int, TESForm *>::StubHandler<int, TESForm *, 0, BSScript::NativeFunction1<BGSListForm, int, TESForm *>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *, TESForm *), TESForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSListForm, unsigned int>::StubHandler<unsigned int, 0, BSScript::NativeFunction0<BGSListForm, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSListForm, TESForm *, unsigned int>::StubHandler<TESForm *, unsigned int, 0, BSScript::NativeFunction1<BGSListForm, TESForm *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, TESForm * (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSListForm, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSListForm, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSListForm, void, TESForm *>::StubHandler<void, TESForm *, 0, BSScript::NativeFunction1<BGSListForm, void, TESForm *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *, TESForm *), TESForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSListForm, bool, TESForm *>::StubHandler<bool, TESForm *, 0, BSScript::NativeFunction1<BGSListForm, bool, TESForm *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSListForm *, TESForm *), TESForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSListForm, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<BGSListForm, void>::HasStub() const;
template bool BSScript::NativeFunction1<BGSListForm, int, TESForm *>::HasStub() const;
template bool BSScript::NativeFunction1<BGSListForm, TESForm *, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<BGSListForm, void, TESForm *>::HasStub() const;
template bool BSScript::NativeFunction1<BGSListForm, bool, TESForm *>::HasStub() const;
template bool BSScript::SelfTraits<BGSListForm>::IsValid(BGSListForm *&);
template bool BSScript::NativeFunction0<BGSListForm, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BGSListForm, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSListForm, int, TESForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSListForm, TESForm *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSListForm, void, TESForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSListForm, bool, TESForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BGSListForm * BSScript::SelfTraits<BGSListForm>::TypeToPointer(BGSListForm *&);
