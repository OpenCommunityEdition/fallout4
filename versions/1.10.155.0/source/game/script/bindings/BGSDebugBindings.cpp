#include "bsmain/bslog.h"
#include "bsmain/xinisetting.h"
#include "game/script/bindings/bgsdebugbindings.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> bVMEnableTrace("bEnableTrace:Papyrus", false);

namespace GameScript { namespace {

AliasDumpFunctor::AliasDumpFunctor(const TESQuest &arkParent, BSLog &arkLog) : rkParent(arkParent), rkLog(arkLog) {}

}}  // namespace GameScript

namespace GameScript {

void CreateRefIndicator(TESObjectREFR *apRef) {}

}  // namespace GameScript
