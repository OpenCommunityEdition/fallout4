// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectWEAPBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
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
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESAmmo)(const TESAmmo *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESAmmo>;
void (*pBSScript_Internal_BindCObject_TESAmmo)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESAmmo *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESAmmo>;
template BSScript::NativeFunction0<TESObjectWEAP, TESAmmo *>::NativeFunction0(char const *, char const *, TESAmmo * (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectWEAP *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR *, TESAmmo *>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectWEAP *, TESObjectREFR *, TESAmmo *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESObjectWEAP, TESAmmo *>::~NativeFunction0();
template BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR *, TESAmmo *>::~NativeFunction2();
template bool BSScript::NativeFunction0<TESObjectWEAP, TESAmmo *>::StubHandler<TESAmmo *, 0, BSScript::NativeFunction0<TESObjectWEAP, TESAmmo *>::DummyStruct>::CallStub(BSScript::Variable &, TESAmmo * (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectWEAP *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR *, TESAmmo *>::StubHandler<void, TESObjectREFR *, TESAmmo *, 0, BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR *, TESAmmo *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectWEAP *, TESObjectREFR *, TESAmmo *), TESObjectREFR *, TESAmmo *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::Variable BSScript::TypeTraits<TESAmmo *>::CreateVarFromValue(TESAmmo *, BSScript::IVirtualMachine &);
template TESAmmo * BSScript::TypeTraits<TESAmmo *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESObjectWEAP * BSScript::TypeTraits<TESObjectWEAP *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESAmmo * BSScript::TypeTraits<TESAmmo *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESObjectWEAP, TESAmmo *>::HasStub() const;
template bool BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR *, TESAmmo *>::HasStub() const;
template bool BSScript::SelfTraits<TESObjectWEAP>::IsValid(TESObjectWEAP *&);
template bool BSScript::NativeFunction0<TESObjectWEAP, TESAmmo *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR *, TESAmmo *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<TESAmmo *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESAmmo const *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESAmmo *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESObjectWEAP *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESObjectWEAP * BSScript::SelfTraits<TESObjectWEAP>::TypeToPointer(TESObjectWEAP *&);
