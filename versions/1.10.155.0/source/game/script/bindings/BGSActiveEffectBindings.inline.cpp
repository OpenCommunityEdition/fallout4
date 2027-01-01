// The inline functions and templates of headers that the original's compiler wrote out for BGSActiveEffectBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/magic/activeeffect.h"
#ifdef BETAVERSION
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/magic/effectsetting.h"
#endif

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[57]>(char const (&)[57], unsigned int, BSScript::ErrorLogger::Severity) const;
template bool BSScript::SelfTraits<ActiveEffect>::IsValid(ActiveEffect *&);
template ActiveEffect * BSScript::SelfTraits<ActiveEffect>::TypeToPointer(ActiveEffect *&);

#ifdef BETAVERSION
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_EffectSetting)(const EffectSetting *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<EffectSetting>;
void (*pBSScript_Internal_BindCObject_EffectSetting)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const EffectSetting *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<EffectSetting>;
#endif
