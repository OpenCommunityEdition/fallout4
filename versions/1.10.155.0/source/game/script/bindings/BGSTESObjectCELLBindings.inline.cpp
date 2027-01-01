// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectCELLBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/world/tesobjectcell.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESNPC)(const TESNPC *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESNPC>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESFaction)(const TESFaction *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESFaction>;
void (*pBSScript_Internal_BindCObject_TESNPC)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESNPC *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESNPC>;
void (*pBSScript_Internal_BindCObject_TESFaction)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESFaction *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESFaction>;
template BSScript::NativeFunction0<TESObjectCELL, TESFaction *>::NativeFunction0(char const *, char const *, TESFaction * (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESObjectCELL, TESNPC *>::NativeFunction0(char const *, char const *, TESNPC * (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESObjectCELL, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESObjectCELL, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESObjectCELL, void, float>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESObjectCELL, void, TESFaction *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, TESFaction *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESObjectCELL, void, TESNPC *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, TESNPC *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESObjectCELL, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESObjectCELL, void, float, float>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, float, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::NativeFunction6(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESObjectCELL, TESFaction *>::~NativeFunction0();
template BSScript::NativeFunction0<TESObjectCELL, TESNPC *>::~NativeFunction0();
template BSScript::NativeFunction0<TESObjectCELL, void>::~NativeFunction0();
template BSScript::NativeFunction0<TESObjectCELL, bool>::~NativeFunction0();
template BSScript::NativeFunction1<TESObjectCELL, void, float>::~NativeFunction1();
template BSScript::NativeFunction1<TESObjectCELL, void, TESFaction *>::~NativeFunction1();
template BSScript::NativeFunction1<TESObjectCELL, void, TESNPC *>::~NativeFunction1();
template BSScript::NativeFunction1<TESObjectCELL, void, bool>::~NativeFunction1();
template BSScript::NativeFunction2<TESObjectCELL, void, float, float>::~NativeFunction2();
template BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::~NativeFunction6();
template bool BSScript::NativeFunction0<TESObjectCELL, TESFaction *>::StubHandler<TESFaction *, 0, BSScript::NativeFunction0<TESObjectCELL, TESFaction *>::DummyStruct>::CallStub(BSScript::Variable &, TESFaction * (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESObjectCELL, TESNPC *>::StubHandler<TESNPC *, 0, BSScript::NativeFunction0<TESObjectCELL, TESNPC *>::DummyStruct>::CallStub(BSScript::Variable &, TESNPC * (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESObjectCELL, void>::StubHandler<void, 0, BSScript::NativeFunction0<TESObjectCELL, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::StubHandler<void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, 0, BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int), unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESObjectCELL, void, float>::StubHandler<void, float, 0, BSScript::NativeFunction1<TESObjectCELL, void, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESObjectCELL, void, float, float>::StubHandler<void, float, float, 0, BSScript::NativeFunction2<TESObjectCELL, void, float, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, float, float), float, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESObjectCELL, void, TESFaction *>::StubHandler<void, TESFaction *, 0, BSScript::NativeFunction1<TESObjectCELL, void, TESFaction *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, TESFaction *), TESFaction *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESObjectCELL, void, TESNPC *>::StubHandler<void, TESNPC *, 0, BSScript::NativeFunction1<TESObjectCELL, void, TESNPC *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, TESNPC *), TESNPC *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESObjectCELL, void, bool>::StubHandler<void, bool, 0, BSScript::NativeFunction1<TESObjectCELL, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESObjectCELL, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<TESObjectCELL, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectCELL *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESObjectCELL * BSScript::TypeTraits<TESObjectCELL *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESNPC * BSScript::TypeTraits<TESNPC *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESObjectCELL, TESFaction *>::HasStub() const;
template bool BSScript::NativeFunction0<TESObjectCELL, TESNPC *>::HasStub() const;
template bool BSScript::NativeFunction0<TESObjectCELL, void>::HasStub() const;
template bool BSScript::NativeFunction0<TESObjectCELL, bool>::HasStub() const;
template bool BSScript::NativeFunction1<TESObjectCELL, void, float>::HasStub() const;
template bool BSScript::NativeFunction1<TESObjectCELL, void, TESFaction *>::HasStub() const;
template bool BSScript::NativeFunction1<TESObjectCELL, void, TESNPC *>::HasStub() const;
template bool BSScript::NativeFunction1<TESObjectCELL, void, bool>::HasStub() const;
template bool BSScript::NativeFunction2<TESObjectCELL, void, float, float>::HasStub() const;
template bool BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::HasStub() const;
template bool BSScript::SelfTraits<TESObjectCELL>::IsValid(TESObjectCELL *&);
template bool BSScript::NativeFunction0<TESObjectCELL, TESFaction *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESObjectCELL, TESNPC *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESObjectCELL, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESObjectCELL, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESObjectCELL, void, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESObjectCELL, void, TESFaction *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESObjectCELL, void, TESNPC *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESObjectCELL, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESObjectCELL, void, float, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction6<TESObjectCELL, void, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESObjectCELL *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESObjectCELL * BSScript::SelfTraits<TESObjectCELL>::TypeToPointer(TESObjectCELL *&);
