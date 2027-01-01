// The inline functions and templates of headers that the original's compiler wrote out for BGSTESObjectWEAPBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobjectweap.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESAmmo)(const TESAmmo *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESAmmo>;
void (*pBSScript_Internal_BindCObject_TESAmmo)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESAmmo *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESAmmo>;
template bool BSScript::SelfTraits<TESObjectWEAP>::IsValid(TESObjectWEAP *&);
template TESObjectWEAP * BSScript::SelfTraits<TESObjectWEAP>::TypeToPointer(TESObjectWEAP *&);
