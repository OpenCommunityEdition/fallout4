#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/combatutilities.local.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);

float CombatUtilities::GetTargetRadius(TESObjectREFR *apTarget) {
    if (apTarget) {
        TESObjectREFR *pREFR = apTarget->GetFormTypeAsChar() == 65 ? apTarget : 0;
        if (pREFR)
            return static_cast<Actor *>(pREFR)->GetRadius();
        return apTarget->GetModelBoundSize();
    }
    return 0.0f;
}

CheckMagicFunctor::CheckMagicFunctor(CombatFlagsT<int> aFlags) : Flags(aFlags) {}

bool CheckMagicFunctor::QMagic() const {
    return (Flags.QFlags() & ~0x7FFFFFFF) != 0;
}

namespace CombatNavmeshUtilities {

bool CheckNavmeshLineOfSightFilter::operator()(const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle,
                                             const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle2,
                                             EDGE_EXTRA_INFO_TYPE aeEDGE_EXTRA_INFO_TYPE) const {
    return static_cast<unsigned int>(aeEDGE_EXTRA_INFO_TYPE - 1) > 1;
}

bool CheckPathingLineOfSightFilter::operator()(const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle,
                                             const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle2,
                                             EDGE_EXTRA_INFO_TYPE aeEDGE_EXTRA_INFO_TYPE) const {
    return aeEDGE_EXTRA_INFO_TYPE != EIT_LEDGE_UP;
}

}  // namespace CombatNavmeshUtilities
