// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptSleepEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptsleepeventhandler.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
template BSTSingletonSDM<GameScript::SleepEventHandler, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<GameScript::SleepEventHandler, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>::~BSTSingletonSDMOpStaticBuffer();
template BSScript::Variable BSScript::TypeTraits<TESObjectREFR &>::CreateVarFromValue(TESObjectREFR &, BSScript::IVirtualMachine &);
template GameScript::SleepEventHandler *& BSTSingletonSDMBase<BSTSDMTraits<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::SleepEventHandler>>>::QInstancePtr();
