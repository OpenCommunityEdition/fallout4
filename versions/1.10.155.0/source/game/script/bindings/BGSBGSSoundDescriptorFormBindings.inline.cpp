// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSSoundDescriptorFormBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSoundHandle;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR *>::NativeFunction1(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundDescriptorForm *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundDescriptorForm *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR *>::NativeLatentFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundDescriptorForm *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR *>::~NativeFunction1();
template BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::~NativeFunction2();
template BSScript::NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR *>::~NativeLatentFunction1();
template bool BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR *>::StubHandler<unsigned int, TESObjectREFR *, 0, BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundDescriptorForm *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::StubHandler<void, unsigned int, float, 1, BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, void *, unsigned int, float), unsigned int, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR *>::StubHandler<bool, TESObjectREFR *, 0, BSScript::NativeFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BGSSoundDescriptorForm *, TESObjectREFR *), TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template GameScript::SoundCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::Create();
template void BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::Destroy(GameScript::SoundCallbackMgr *);
template bool BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::HasStub() const;
template void BSTSingletonSDM<GameScript::SoundCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::InitSDM();
template bool BSScript::SelfTraits<BGSSoundDescriptorForm>::IsValid(BGSSoundDescriptorForm *&);
template void BSTSingletonSDM<GameScript::SoundCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::KillSDM();
template bool BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template void * BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::QBuffer();
template BGSSoundDescriptorForm * BSScript::SelfTraits<BGSSoundDescriptorForm>::TypeToPointer(BGSSoundDescriptorForm *&);
