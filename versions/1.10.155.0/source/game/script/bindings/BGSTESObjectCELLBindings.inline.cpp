// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectCELLBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/world/tesobjectcell.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESNPC)(const TESNPC *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESNPC>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESFaction)(const TESFaction *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESFaction>;
void (*pBSScript_Internal_BindCObject_TESNPC)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESNPC *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESNPC>;
void (*pBSScript_Internal_BindCObject_TESFaction)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESFaction *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESFaction>;
template bool BSScript::SelfTraits<TESObjectCELL>::IsValid(TESObjectCELL *&);
template TESObjectCELL * BSScript::SelfTraits<TESObjectCELL>::TypeToPointer(TESObjectCELL *&);
