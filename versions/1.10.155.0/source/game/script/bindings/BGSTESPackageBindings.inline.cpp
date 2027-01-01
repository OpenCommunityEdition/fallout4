// The inline functions and templates of headers that the original's compiler wrote out for BGSTESPackageBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/package.h"
#include "shared/tesforms/character/bgsbasealias.h"
#ifdef BETAVERSION
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/tesquest.h"
#endif

template bool BSScript::SelfTraits<TESPackage>::IsValid(TESPackage *&);
template TESPackage * BSScript::SelfTraits<TESPackage>::TypeToPointer(TESPackage *&);

#ifdef BETAVERSION
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESQuest)(const TESQuest *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESQuest>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESPackage)(const TESPackage *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESPackage>;
void (*pBSScript_Internal_BindCObject_TESQuest)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESQuest *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESQuest>;
void (*pBSScript_Internal_BindCObject_TESPackage)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESPackage *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESPackage>;
#endif
