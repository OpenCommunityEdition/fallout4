// The inline functions and templates of headers that the original's compiler wrote out for BGSTESPackageBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
#include "bscore/bscoremath.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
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
template bool BSScript::SelfTraits<TESPackage>::IsValid(TESPackage *&);
template TESPackage * BSScript::SelfTraits<TESPackage>::TypeToPointer(TESPackage *&);
