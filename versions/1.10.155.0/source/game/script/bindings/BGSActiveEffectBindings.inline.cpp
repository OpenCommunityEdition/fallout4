// The inline functions and templates of headers that the original's compiler wrote out for BGSActiveEffectBindings.cpp, because its code used them.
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
#include "bsscript/bsscripterrorlogger.h"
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
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/magic/effectsetting.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_EffectSetting)(const EffectSetting *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<EffectSetting>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
void (*pBSScript_Internal_BindCObject_EffectSetting)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const EffectSetting *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<EffectSetting>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[57]>(char const (&)[57], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSScript::NativeFunction0<ActiveEffect, Actor *>::NativeFunction0(char const *, char const *, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<ActiveEffect, EffectSetting *>::NativeFunction0(char const *, char const *, EffectSetting * (*)(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<ActiveEffect, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<ActiveEffect, Actor *>::~NativeFunction0();
template BSScript::NativeFunction0<ActiveEffect, EffectSetting *>::~NativeFunction0();
template BSScript::NativeFunction0<ActiveEffect, void>::~NativeFunction0();
template bool BSScript::NativeFunction0<ActiveEffect, Actor *>::StubHandler<Actor *, 0, BSScript::NativeFunction0<ActiveEffect, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<ActiveEffect, EffectSetting *>::StubHandler<EffectSetting *, 0, BSScript::NativeFunction0<ActiveEffect, EffectSetting *>::DummyStruct>::CallStub(BSScript::Variable &, EffectSetting * (*)(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<ActiveEffect, void>::StubHandler<void, 0, BSScript::NativeFunction0<ActiveEffect, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, ActiveEffect *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::Variable BSScript::TypeTraits<Actor *>::CreateVarFromValue(Actor *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<EffectSetting *>::CreateVarFromValue(EffectSetting *, BSScript::IVirtualMachine &);
template ActiveEffect * BSScript::TypeTraits<ActiveEffect *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<ActiveEffect, Actor *>::HasStub() const;
template bool BSScript::NativeFunction0<ActiveEffect, EffectSetting *>::HasStub() const;
template bool BSScript::NativeFunction0<ActiveEffect, void>::HasStub() const;
template bool BSScript::SelfTraits<ActiveEffect>::IsValid(ActiveEffect *&);
template bool BSScript::NativeFunction0<ActiveEffect, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<ActiveEffect, EffectSetting *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<ActiveEffect, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<Actor *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<EffectSetting *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<ActiveEffect *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template ActiveEffect * BSScript::SelfTraits<ActiveEffect>::TypeToPointer(ActiveEffect *&);
