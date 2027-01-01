// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSReferenceEffectBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsattachtechniques.h"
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
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSScript::NativeFunction1<BGSReferenceEffect, void, TESObjectREFR *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSReferenceEffect *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<BGSReferenceEffect, void, TESObjectREFR *, float, TESObjectREFR *>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSReferenceEffect *, TESObjectREFR *, float, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSReferenceEffect, void, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction3<BGSReferenceEffect, void, TESObjectREFR *, float, TESObjectREFR *>::~NativeFunction3();
template bool BSScript::NativeFunction1<BGSReferenceEffect, void, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, 0, BSScript::NativeFunction1<BGSReferenceEffect, void, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSReferenceEffect *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<BGSReferenceEffect, void, TESObjectREFR *, float, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, float, TESObjectREFR *, 0, BSScript::NativeFunction3<BGSReferenceEffect, void, TESObjectREFR *, float, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSReferenceEffect *, TESObjectREFR *, float, TESObjectREFR *), TESObjectREFR *, float, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSReferenceEffect * BSScript::TypeTraits<BGSReferenceEffect *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction1<BGSReferenceEffect, void, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction3<BGSReferenceEffect, void, TESObjectREFR *, float, TESObjectREFR *>::HasStub() const;
template bool BSScript::SelfTraits<BGSReferenceEffect>::IsValid(BGSReferenceEffect *&);
template bool BSScript::NativeFunction1<BGSReferenceEffect, void, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<BGSReferenceEffect, void, TESObjectREFR *, float, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSReferenceEffect *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSReferenceEffect * BSScript::SelfTraits<BGSReferenceEffect>::TypeToPointer(BGSReferenceEffect *&);
