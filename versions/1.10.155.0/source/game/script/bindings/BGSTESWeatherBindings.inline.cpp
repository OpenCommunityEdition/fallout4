// The inline functions and templates of headers that the original's compiler wrote out for BGSTESWeatherBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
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
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/world/tesweather.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESWeather)(const TESWeather *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESWeather>;
void (*pBSScript_Internal_BindCObject_TESWeather)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESWeather *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESWeather>;
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESWeather *>::NativeFunction0(char const *, char const *, TESWeather * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESWeather, int>::NativeFunction0(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, TESWeather *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESWeather *, unsigned int>::NativeFunction1(char const *, char const *, TESWeather * (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESWeather, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESWeather *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESWeather, void, bool, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESWeather *, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESWeather *>::~NativeFunction0();
template BSScript::NativeFunction0<TESWeather, int>::~NativeFunction0();
template BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESWeather *, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<TESWeather, void, bool>::~NativeFunction1();
template BSScript::NativeFunction2<TESWeather, void, bool, bool>::~NativeFunction2();
template bool BSScript::NativeFunction0<TESWeather, int>::StubHandler<int, 0, BSScript::NativeFunction0<TESWeather, int>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, TESWeather *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, unsigned int>::StubHandler<unsigned int, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESWeather *>::StubHandler<TESWeather *, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESWeather *>::DummyStruct>::CallStub(BSScript::Variable &, TESWeather * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESWeather *, unsigned int>::StubHandler<TESWeather *, unsigned int, 1, BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESWeather *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, TESWeather * (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESWeather, void, bool>::StubHandler<void, bool, 0, BSScript::NativeFunction1<TESWeather, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESWeather *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESWeather, void, bool, bool>::StubHandler<void, bool, bool, 0, BSScript::NativeFunction2<TESWeather, void, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESWeather *, bool, bool), bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::Variable BSScript::TypeTraits<TESWeather *>::CreateVarFromValue(TESWeather *, BSScript::IVirtualMachine &);
template TESWeather * BSScript::TypeTraits<TESWeather *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESWeather *>::HasStub() const;
template bool BSScript::NativeFunction0<TESWeather, int>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESWeather *, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<TESWeather, void, bool>::HasStub() const;
template bool BSScript::NativeFunction2<TESWeather, void, bool, bool>::HasStub() const;
template bool BSScript::SelfTraits<TESWeather>::IsValid(TESWeather *&);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, TESWeather *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESWeather, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, TESWeather *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESWeather, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESWeather, void, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<TESWeather *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESWeather const *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESWeather *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESWeather * BSScript::SelfTraits<TESWeather>::TypeToPointer(TESWeather *&);
