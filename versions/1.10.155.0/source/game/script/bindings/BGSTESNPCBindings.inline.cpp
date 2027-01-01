// The inline functions and templates of headers that the original's compiler wrote out for BGSTESNPCBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) TESActorBaseData;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#ifdef BETAVERSION
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#endif

template bool BSScript::SelfTraits<TESNPC>::IsValid(TESNPC *&);
template TESNPC * BSScript::SelfTraits<TESNPC>::TypeToPointer(TESNPC *&);

#ifdef BETAVERSION
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESClass)(const TESClass *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESClass>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSListForm)(const BGSListForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSListForm>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESRace)(const TESRace *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESRace>;
void (*pBSScript_Internal_BindCObject_TESClass)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESClass *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESClass>;
void (*pBSScript_Internal_BindCObject_BGSListForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSListForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSListForm>;
void (*pBSScript_Internal_BindCObject_TESRace)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESRace *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESRace>;
#endif
