// The inline functions and templates of headers that the original's compiler wrote out for BGSTESWeatherBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/world/tesweather.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESWeather)(const TESWeather *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESWeather>;
void (*pBSScript_Internal_BindCObject_TESWeather)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESWeather *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESWeather>;
template bool BSScript::SelfTraits<TESWeather>::IsValid(TESWeather *&);
template TESWeather * BSScript::SelfTraits<TESWeather>::TypeToPointer(TESWeather *&);
