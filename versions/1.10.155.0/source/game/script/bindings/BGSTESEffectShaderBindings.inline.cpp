// The inline functions and templates of headers that the original's compiler wrote out for BGSTESEffectShaderBindings.cpp, because its code used them.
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
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESEffectShader *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR *, float>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESEffectShader *, TESObjectREFR *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR *, float>::~NativeFunction2();
template bool BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, 0, BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESEffectShader *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR *, float>::StubHandler<void, TESObjectREFR *, float, 0, BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR *, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESEffectShader *, TESObjectREFR *, float), TESObjectREFR *, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template TESEffectShader * BSScript::TypeTraits<TESEffectShader *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR *, float>::HasStub() const;
template bool BSScript::SelfTraits<TESEffectShader>::IsValid(TESEffectShader *&);
template bool BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR *, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<TESEffectShader *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESEffectShader * BSScript::SelfTraits<TESEffectShader>::TypeToPointer(TESEffectShader *&);
