// The inline functions and templates of headers that the original's compiler wrote out for BGSEffectSettingBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/magic/effectsetting.h"

template BSScript::NativeFunction0<EffectSetting, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, EffectSetting *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction0<EffectSetting, BSFixedString const &>::NativeLatentFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, EffectSetting *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<EffectSetting, bool>::~NativeFunction0();
template BSScript::NativeLatentFunction0<EffectSetting, BSFixedString const &>::~NativeLatentFunction0();
template bool BSScript::NativeFunction0<EffectSetting, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<EffectSetting, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, EffectSetting *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<EffectSetting, bool>::HasStub() const;
template bool BSScript::SelfTraits<EffectSetting>::IsValid(EffectSetting *&);
template bool BSScript::NativeFunction0<EffectSetting, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template EffectSetting * BSScript::SelfTraits<EffectSetting>::TypeToPointer(EffectSetting *&);
