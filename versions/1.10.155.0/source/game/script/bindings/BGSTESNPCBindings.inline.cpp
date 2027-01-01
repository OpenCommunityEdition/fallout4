// The inline functions and templates of headers that the original's compiler wrote out for BGSTESNPCBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) TESActorBaseData;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgslistform.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESClass)(const TESClass *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESClass>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSListForm)(const BGSListForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSListForm>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESRace)(const TESRace *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESRace>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
void (*pBSScript_Internal_BindCObject_TESClass)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESClass *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESClass>;
void (*pBSScript_Internal_BindCObject_BGSListForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSListForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSListForm>;
void (*pBSScript_Internal_BindCObject_TESRace)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESRace *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESRace>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
template bool BSScript::SelfTraits<TESNPC>::IsValid(TESNPC *&);
template TESNPC * BSScript::SelfTraits<TESNPC>::TypeToPointer(TESNPC *&);
