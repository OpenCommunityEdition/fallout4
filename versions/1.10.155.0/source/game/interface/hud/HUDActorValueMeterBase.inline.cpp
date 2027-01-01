// The inline functions and templates of headers that the original's compiler wrote out for HUDActorValueMeterBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDDataBase;

#include <memory>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudactorvaluemeterbase.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "shared/ai/actorvalue.h"
#endif

template unsigned int BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::Add<BSTFunction<HUDActorValueMeterBase> *>(BSTFunction<HUDActorValueMeterBase> *);
template void UsesBSGFXFunctionHandler::AddFunction<HUDActorValueMeterBase>(HUDActorValueMeterBase &, void (HUDActorValueMeterBase::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template void BSTArray<std::unique_ptr<BSGFxFunctionBase, std::default_delete<BSGFxFunctionBase>>, BSTArrayHeapAllocator>::ConstructItems<BSTFunction<HUDActorValueMeterBase> *>(unsigned int, unsigned int, BSTFunction<HUDActorValueMeterBase> *);
template BSTFunction<HUDActorValueMeterBase>::BSTFunction(HUDActorValueMeterBase &, void (HUDActorValueMeterBase::*)(Scaleform::GFx::FunctionHandler::Params const &), BSFixedStringCS const &, Scaleform::GFx::Value const &);
template BSTFunction<HUDActorValueMeterBase>::~BSTFunction();
template void BSTFunction<HUDActorValueMeterBase>::CallFlashFunction(Scaleform::GFx::FunctionHandler::Params const &);

#ifdef BETAVERSION
template ActorValueInfo const & mustDerefHelper::mustDerefT<ActorValueInfo>(ActorValueInfo const *, char const *);
template HUDActorValueMeterBase & mustDerefHelper::mustDerefT<HUDActorValueMeterBase>(HUDActorValueMeterBase *, char const *);
#endif
