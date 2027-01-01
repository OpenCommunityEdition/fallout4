// The inline functions and templates of headers that the original's compiler wrote out for BGSInputEnableLayerBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSInputEnableLayer;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsdevices/bsinputenablemanager.h"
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
#include "game/script/bgsgamescripttypetraits.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_GameScript_Internal_BSInputEnableLayerWrapper)(const GameScript::Internal::BSInputEnableLayerWrapper *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<GameScript::Internal::BSInputEnableLayerWrapper>;
void (*pBSScript_Internal_BindCObject_GameScript_Internal_BSInputEnableLayerWrapper)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const GameScript::Internal::BSInputEnableLayerWrapper *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<GameScript::Internal::BSInputEnableLayerWrapper>;
template bool BSScript::SelfTraits<BSInputEnableLayer>::IsValid(BSInputEnableLayer *&);
template BSInputEnableLayer * BSScript::SelfTraits<BSInputEnableLayer>::TypeToPointer(BSInputEnableLayer *&);
