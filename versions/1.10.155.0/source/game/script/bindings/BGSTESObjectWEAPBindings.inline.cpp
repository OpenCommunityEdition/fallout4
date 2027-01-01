// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectWEAPBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#ifdef BETAVERSION
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/objects/tesammo.h"
#endif

template bool BSScript::SelfTraits<TESObjectWEAP>::IsValid(TESObjectWEAP *&);
template TESObjectWEAP * BSScript::SelfTraits<TESObjectWEAP>::TypeToPointer(TESObjectWEAP *&);

#ifdef BETAVERSION
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESAmmo)(const TESAmmo *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESAmmo>;
void (*pBSScript_Internal_BindCObject_TESAmmo)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESAmmo *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESAmmo>;
#endif
