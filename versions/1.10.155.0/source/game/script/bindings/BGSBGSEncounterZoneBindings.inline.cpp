// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSEncounterZoneBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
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
#include "game/ai/processlists.h"
#include "shared/tesforms/world/bgsencounterzone.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
template bool BSScript::SelfTraits<BGSEncounterZone>::IsValid(BGSEncounterZone *&);
template BGSEncounterZone * BSScript::SelfTraits<BGSEncounterZone>::TypeToPointer(BGSEncounterZone *&);
