// The inline functions and templates of headers that the original's compiler wrote out for BGSTESPackageBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
#include "bscore/bscoremath.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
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
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/package.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESQuest)(const TESQuest *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESQuest>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESPackage)(const TESPackage *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESPackage>;
void (*pBSScript_Internal_BindCObject_TESQuest)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESQuest *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESQuest>;
void (*pBSScript_Internal_BindCObject_TESPackage)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESPackage *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESPackage>;
template BSScript::NativeFunction0<TESPackage, TESQuest *>::NativeFunction0(char const *, char const *, TESQuest * (*)(BSScript::IVirtualMachine *, unsigned int, TESPackage *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESPackage, TESPackage const *>::NativeFunction0(char const *, char const *, TESPackage const * (*)(BSScript::IVirtualMachine *, unsigned int, TESPackage *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESPackage, TESQuest *>::~NativeFunction0();
template BSScript::NativeFunction0<TESPackage, TESPackage const *>::~NativeFunction0();
template bool BSScript::NativeFunction0<TESPackage, TESQuest *>::StubHandler<TESQuest *, 0, BSScript::NativeFunction0<TESPackage, TESQuest *>::DummyStruct>::CallStub(BSScript::Variable &, TESQuest * (*)(BSScript::IVirtualMachine *, unsigned int, TESPackage *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESPackage, TESPackage const *>::StubHandler<TESPackage const *, 0, BSScript::NativeFunction0<TESPackage, TESPackage const *>::DummyStruct>::CallStub(BSScript::Variable &, TESPackage const * (*)(BSScript::IVirtualMachine *, unsigned int, TESPackage *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESPackage * BSScript::TypeTraits<TESPackage *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESPackage, TESQuest *>::HasStub() const;
template bool BSScript::NativeFunction0<TESPackage, TESPackage const *>::HasStub() const;
template bool BSScript::SelfTraits<TESPackage>::IsValid(TESPackage *&);
template bool BSScript::NativeFunction0<TESPackage, TESQuest *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESPackage, TESPackage const *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESPackage *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESPackage * BSScript::SelfTraits<TESPackage>::TypeToPointer(TESPackage *&);
