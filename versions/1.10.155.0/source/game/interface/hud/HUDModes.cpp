#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudmodes.h"

#undef BS_FILE
#define BS_FILE "Interface\\HUD\\HUDModes.cpp"

bool ContainsHUDMode(const BSTArray<HUDModeType> &arModesA, const HUDModeType &arMode);

namespace HUDMode {

const HUDModeType &QActivateTypeMode() {
    static const HUDModeType ActivateTypeModeMode("ActivateTypeMode");
    return ActivateTypeModeMode;
}

const HUDModeType &QAll() {
    static const HUDModeType AllMode("All");
    return AllMode;
}

const HUDModeType &QAutoVanity() {
    static const HUDModeType AutoVanityMode("AutoVanity");
    return AutoVanityMode;
}

const HUDModeType &QBookMode() {
    static const HUDModeType BookModeMode("BookMode");
    return BookModeMode;
}

const HUDModeType &QCharGen_Init() {
    static const HUDModeType CharGen_InitMode("CharGen_Init");
    return CharGen_InitMode;
}

const HUDModeType &QCharGen_WalkingToVault() {
    static const HUDModeType CharGen_WalkingToVaultMode("CharGen_WalkingToVault");
    return CharGen_WalkingToVaultMode;
}

const HUDModeType &QContainerMode() {
    static const HUDModeType ContainerModeMode("ContainerMode");
    return ContainerModeMode;
}

const HUDModeType &QDialogueCameraMode() {
    static const HUDModeType DialogueCameraModeMode("DialogueCameraMode");
    return DialogueCameraModeMode;
}

const HUDModeType &QDialogueMode() {
    static const HUDModeType DialogueModeMode("DialogueMode");
    return DialogueModeMode;
}

const HUDModeType &QFavor() {
    static const HUDModeType FavorMode("Favor");
    return FavorMode;
}

const HUDModeType &QFurnitureEnterExit() {
    static const HUDModeType FurnitureEnterExitMode("FurnitureEnterExit");
    return FurnitureEnterExitMode;
}

const HUDModeType &QHolotape() {
    static const HUDModeType HolotapeMode("Holotape");
    return HolotapeMode;
}

const HUDModeType &QInspectMode() {
    static const HUDModeType InspectModeMode("InspectMode");
    return InspectModeMode;
}

const HUDModeType &QInsideMemory() {
    static const HUDModeType InsideMemoryMode("InsideMemory");
    return InsideMemoryMode;
}

const HUDModeType &QIronSights() {
    static const HUDModeType IronSightsMode("IronSights");
    return IronSightsMode;
}

const HUDModeType &QLoading() {
    static const HUDModeType LoadingMode("Loading");
    return LoadingMode;
}

const HUDModeType &QLockpickingMode() {
    static const HUDModeType LockpickingModeMode("LockpickingMode");
    return LockpickingModeMode;
}

const HUDModeType &QLooksMenu() {
    static const HUDModeType LooksMenuMode("LooksMenu");
    return LooksMenuMode;
}

const HUDModeType &QMessageMode() {
    static const HUDModeType MessageModeMode("MessageMode");
    return MessageModeMode;
}

const HUDModeType &QMovementDisabled() {
    static const HUDModeType MovementDisabledMode("MovementDisabled");
    return MovementDisabledMode;
}

const HUDModeType &QNone() {
    static const HUDModeType NoneMode("None");
    return NoneMode;
}

const HUDModeType &QPauseMode() {
    static const HUDModeType PauseModeMode("PauseMode");
    return PauseModeMode;
}

const HUDModeType &QPipboy() {
    static const HUDModeType PipboyMode("Pipboy");
    return PipboyMode;
}

const HUDModeType &QPowerArmor() {
    static const HUDModeType PowerArmorMode("PowerArmor");
    return PowerArmorMode;
}

const HUDModeType &QScopeMenu() {
    static const HUDModeType ScopeMenuMode("ScopeMenu");
    return ScopeMenuMode;
}

const HUDModeType &QSitWaitMode() {
    static const HUDModeType SitWaitModeMode("SitWaitMode");
    return SitWaitModeMode;
}

const HUDModeType &QSleepWaitMode() {
    static const HUDModeType SleepWaitModeMode("SleepWaitMode");
    return SleepWaitModeMode;
}

const HUDModeType &QSpecialMode() {
    static const HUDModeType SpecialModeMode("SpecialMode");
    return SpecialModeMode;
}

const HUDModeType &QTerminalMode() {
    static const HUDModeType TerminalModeMode("TerminalMode");
    return TerminalModeMode;
}

const HUDModeType &QVATS() {
    static const HUDModeType VATSMode("VATS");
    return VATSMode;
}

const HUDModeType &QVATSPlayback() {
    static const HUDModeType VATSPlaybackMode("VATSPlayback");
    return VATSPlaybackMode;
}

const HUDModeType &QVertibirdMode() {
    static const HUDModeType VertibirdModeMode("VertibirdMode");
    return VertibirdModeMode;
}

const HUDModeType &QWorkshopMode() {
    static const HUDModeType WorkshopModeMode("WorkshopMode");
    return WorkshopModeMode;
}

const HUDModeType &QWorkshopCaravanMode() {
    static const HUDModeType WorkshopCaravanModeMode("WorkshopCaravanMode");
    return WorkshopCaravanModeMode;
}

const HUDModeType &QEndingVideo() {
    static const HUDModeType EndingVideoMode("EndingVideo");
    return EndingVideoMode;
}

const HUDModeType &QInvalid() {
    static const HUDModeType InvalidMode("Invalid");
    return InvalidMode;
}

}  // namespace HUDMode

namespace {

const HUDModeType pDefaultModesA[] = {
    HUDMode::QAll(),
};

const HUDModeType pPowerArmorGeometryModesA[] = {
    HUDMode::QPowerArmor(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QHolotape(),
    HUDMode::QMovementDisabled(),
    HUDMode::QPipboy(),
    HUDMode::QIronSights(),
    HUDMode::QVertibirdMode(),
    HUDMode::QFurnitureEnterExit(),
};

const HUDModeType pHealthMeterModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QVATS(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pEnemyHealthMeterModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QVATS(),
    HUDMode::QVATSPlayback(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pCrosshairModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QIronSights(),
    HUDMode::QPowerArmor(),
    HUDMode::QWorkshopMode(),
    HUDMode::QCharGen_Init(),
    HUDMode::QCharGen_WalkingToVault(),
    HUDMode::QInsideMemory(),
};

const HUDModeType pMessagesModesA[] = {
    HUDMode::QAll(),
    HUDMode::QVATS(),
    HUDMode::QVATSPlayback(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QDialogueCameraMode(),
    HUDMode::QVATS(),
    HUDMode::QVATSPlayback(),
    HUDMode::QHolotape(),
    HUDMode::QPipboy(),
    HUDMode::QTerminalMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QWorkshopMode(),
    HUDMode::QInspectMode(),
    HUDMode::QContainerMode(),
    HUDMode::QCharGen_Init(),
    HUDMode::QCharGen_WalkingToVault(),
};

const HUDModeType pSubtitlesModesA[] = {
    HUDMode::QAll(),
    HUDMode::QMovementDisabled(),
    HUDMode::QCharGen_Init(),
    HUDMode::QCharGen_WalkingToVault(),
    HUDMode::QDialogueMode(),
    HUDMode::QDialogueCameraMode(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QVATS(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QInsideMemory(),
    HUDMode::QFurnitureEnterExit(),
};

const HUDModeType pActivatePromptModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QCharGen_Init(),
    HUDMode::QCharGen_WalkingToVault(),
    HUDMode::QInsideMemory(),
};

const HUDModeType pItemInfoListModesA[] = {
    HUDMode::QAll(),
    HUDMode::QDialogueMode(),
    HUDMode::QDialogueCameraMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pHitIndicatorModesA[] = {
    HUDMode::QAll(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pStealthMeterModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pCompassModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QIronSights(),
    HUDMode::QCharGen_WalkingToVault(),
};

const HUDModeType pFQMModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QCharGen_WalkingToVault(),
    HUDMode::QInsideMemory(),
    HUDMode::QWorkshopMode(),
};

const HUDModeType pPerkVaultBoyModesA[] = {
    HUDMode::QAll(),
    HUDMode::QVATS(),
    HUDMode::QVATSPlayback(),
    HUDMode::QContainerMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QDialogueCameraMode(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QTerminalMode(),
    HUDMode::QMovementDisabled(),
    HUDMode::QLockpickingMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QWorkshopMode(),
    HUDMode::QHolotape(),
    HUDMode::QPipboy(),
    HUDMode::QFurnitureEnterExit(),
    HUDMode::QInsideMemory(),
};

const HUDModeType pQuestUpdateModesA[] = {
    HUDMode::QAll(),
    HUDMode::QVATS(),
    HUDMode::QVATSPlayback(),
    HUDMode::QContainerMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QDialogueCameraMode(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QTerminalMode(),
    HUDMode::QMovementDisabled(),
    HUDMode::QLockpickingMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QWorkshopMode(),
    HUDMode::QHolotape(),
    HUDMode::QPipboy(),
    HUDMode::QFurnitureEnterExit(),
    HUDMode::QInsideMemory(),
};

const HUDModeType pLocationTextModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QDialogueCameraMode(),
    HUDMode::QPowerArmor(),
};

const HUDModeType pActionPointsMeterModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QVATS(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QCharGen_WalkingToVault(),
};

const HUDModeType pActiveEffectsWidgetModesA[] = {
    HUDMode::QActivateTypeMode(),
    HUDMode::QAll(),
    HUDMode::QDialogueMode(),
    HUDMode::QIronSights(),
    HUDMode::QPowerArmor(),
    HUDMode::QScopeMenu(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVATS(),
    HUDMode::QVertibirdMode(),
};

const HUDModeType pAmmoTextModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QVATS(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pExplosiveAmmoTextModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QVATS(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QPowerArmor(),
};

const HUDModeType pFlashLightWidgetModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QVATS(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pTutorialTextModesA[] = {
    HUDMode::QAll(),
    HUDMode::QVATS(),
    HUDMode::QVATSPlayback(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QContainerMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QDialogueCameraMode(),
    HUDMode::QInspectMode(),
    HUDMode::QLockpickingMode(),
    HUDMode::QLooksMenu(),
    HUDMode::QPipboy(),
    HUDMode::QTerminalMode(),
    HUDMode::QWorkshopMode(),
    HUDMode::QWorkshopCaravanMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QFurnitureEnterExit(),
    HUDMode::QInsideMemory(),
};

const HUDModeType pVaultBoyConditionImageModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pRadiationMeterModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QVATS(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QPipboy(),
    HUDMode::QWorkshopMode(),
};

const HUDModeType pExperienceMeterModesA[] = {
    HUDMode::QAll(),
    HUDMode::QVATS(),
    HUDMode::QVATSPlayback(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QSitWaitMode(),
    HUDMode::QVertibirdMode(),
    HUDMode::QDialogueMode(),
    HUDMode::QDialogueCameraMode(),
    HUDMode::QTerminalMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
    HUDMode::QInspectMode(),
    HUDMode::QWorkshopMode(),
};

const HUDModeType pCritMeterModesA[] = {
    HUDMode::QAll(),
    HUDMode::QVATS(),
    HUDMode::QVATSPlayback(),
};

const HUDModeType pExplosiveIndicatorsModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

const HUDModeType pDirectionalHitIndicatorsModesA[] = {
    HUDMode::QAll(),
    HUDMode::QActivateTypeMode(),
    HUDMode::QPowerArmor(),
    HUDMode::QIronSights(),
    HUDMode::QScopeMenu(),
};

}  // namespace

namespace nsHUDModes {

const HUDModeInitParams &QActionPointsMeterModesA() {
    static const HUDModeInitParams InitParams(pActionPointsMeterModesA, ARRAYSIZE(pActionPointsMeterModesA), PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE);
    return InitParams;
}

const HUDModeInitParams &QActiveEffectsWidgetModesA() {
    static const HUDModeInitParams InitParams(pActiveEffectsWidgetModesA, ARRAYSIZE(pActiveEffectsWidgetModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QAmmoTextModesA() {
    static const HUDModeInitParams InitParams(pAmmoTextModesA, ARRAYSIZE(pAmmoTextModesA), PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE);
    return InitParams;
}

const HUDModeInitParams &QCompassModesA() {
    static const HUDModeInitParams InitParams(pCompassModesA, ARRAYSIZE(pCompassModesA), PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE);
    return InitParams;
}

const HUDModeInitParams &QCritMeterModesA() {
    static const HUDModeInitParams InitParams(pCritMeterModesA, ARRAYSIZE(pCritMeterModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QCrosshairModesA() {
    static const HUDModeInitParams InitParams(pCrosshairModesA, ARRAYSIZE(pCrosshairModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QDefaultModesA() {
    static const HUDModeInitParams InitParams(pDefaultModesA, ARRAYSIZE(pDefaultModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QDirectionalHitIndicatorsModesA() {
    static const HUDModeInitParams InitParams(pDirectionalHitIndicatorsModesA, ARRAYSIZE(pDirectionalHitIndicatorsModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QEnemyHealthMeterModesA() {
    static const HUDModeInitParams InitParams(pEnemyHealthMeterModesA, ARRAYSIZE(pEnemyHealthMeterModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QExperienceMeterModesA() {
    static const HUDModeInitParams InitParams(pExperienceMeterModesA, ARRAYSIZE(pExperienceMeterModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QExplosiveIndicatorsModesA() {
    static const HUDModeInitParams InitParams(pExplosiveIndicatorsModesA, ARRAYSIZE(pExplosiveIndicatorsModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QExplosiveAmmoTextModesA() {
    static const HUDModeInitParams InitParams(pExplosiveAmmoTextModesA, ARRAYSIZE(pExplosiveAmmoTextModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QFQMModesA() {
    static const HUDModeInitParams InitParams(pFQMModesA, ARRAYSIZE(pFQMModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QFlashLightWidgetModesA() {
    static const HUDModeInitParams InitParams(pFlashLightWidgetModesA, ARRAYSIZE(pFlashLightWidgetModesA), PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE);
    return InitParams;
}

const HUDModeInitParams &QHealthMeterModesA() {
    static const HUDModeInitParams InitParams(pHealthMeterModesA, ARRAYSIZE(pHealthMeterModesA), PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE);
    return InitParams;
}

const HUDModeInitParams &QHitIndicatorModesA() {
    static const HUDModeInitParams InitParams(pHitIndicatorModesA, ARRAYSIZE(pHitIndicatorModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QLocationTextModesA() {
    static const HUDModeInitParams InitParams(pLocationTextModesA, ARRAYSIZE(pLocationTextModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QMessagesModesA() {
    static const HUDModeInitParams InitParams(pMessagesModesA, ARRAYSIZE(pMessagesModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QPowerArmorGeometryModesA() {
    static const HUDModeInitParams InitParams(pPowerArmorGeometryModesA, ARRAYSIZE(pPowerArmorGeometryModesA), PAHVR_ONLY_WITH_PA_HUD_VISIBLE);
    return InitParams;
}

const HUDModeInitParams &QPerkVaultBoyModesA() {
    static const HUDModeInitParams InitParams(pPerkVaultBoyModesA, ARRAYSIZE(pPerkVaultBoyModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QQuestUpdateModesA() {
    static const HUDModeInitParams InitParams(pQuestUpdateModesA, ARRAYSIZE(pQuestUpdateModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QRadiationMeterModesA() {
    static const HUDModeInitParams InitParams(pRadiationMeterModesA, ARRAYSIZE(pRadiationMeterModesA), PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE);
    return InitParams;
}

const HUDModeInitParams &QActivatePromptModesA() {
    static const HUDModeInitParams InitParams(pActivatePromptModesA, ARRAYSIZE(pActivatePromptModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QStealthMeterModesA() {
    static const HUDModeInitParams InitParams(pStealthMeterModesA, ARRAYSIZE(pStealthMeterModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QSubtitlesModesA() {
    static const HUDModeInitParams InitParams(pSubtitlesModesA, ARRAYSIZE(pSubtitlesModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QTutorialTextModesA() {
    static const HUDModeInitParams InitParams(pTutorialTextModesA, ARRAYSIZE(pTutorialTextModesA), PAHVR_IGNORES_PA_HUD_VISIBILITY);
    return InitParams;
}

const HUDModeInitParams &QVaultBoyConditionImageModesA() {
    static const HUDModeInitParams InitParams(pVaultBoyConditionImageModesA, ARRAYSIZE(pVaultBoyConditionImageModesA), PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE);
    return InitParams;
}

}  // namespace nsHUDModes

HUDModes::HUDModes() : ePowerArmorHUDVisibilityRule(PAHVR_IGNORES_PA_HUD_VISIBILITY), bCanBeVisible(false) {}

HUDModes::HUDModes(const HUDModeInitParams &arInitParams)
    : ValidHUDModesA(arInitParams.NumHUDModes), ePowerArmorHUDVisibilityRule(arInitParams.ePowerArmorHUDVisibilityRule), bCanBeVisible(false) {
    BSASSERT(492, arInitParams.pValidHUDModes, "arInitParams.pValidHUDModes");
    for (unsigned int i = 0; i < arInitParams.NumHUDModes; ++i)
        ValidHUDModesA.Add(HUDModeType(static_cast<const char *>(arInitParams.pValidHUDModes[i].QModeString())));
    BSASSERT(498, ePowerArmorHUDVisibilityRule != PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE || !ContainsHUDMode(ValidHUDModesA, HUDMode::QPowerArmor()), "Power Armor Mode Conflict!");
}

void HUDModes::Init(const HUDModeInitParams &arInitParams) {
    ValidHUDModesA.Clear(false);
    ValidHUDModesA.SetAllocSize(arInitParams.NumHUDModes);
    ePowerArmorHUDVisibilityRule = arInitParams.ePowerArmorHUDVisibilityRule;
    BSASSERT(506, arInitParams.pValidHUDModes, "arInitParams.pValidHUDModes");
    for (unsigned int i = 0; i < arInitParams.NumHUDModes; ++i)
        ValidHUDModesA.Add(HUDModeType(static_cast<const char *>(arInitParams.pValidHUDModes[i].QModeString())));
}

bool ContainsHUDMode(const BSTArray<HUDModeType> &arModesA, const HUDModeType &arMode) {
    return Find(arModesA, arMode) != 0xFFFFFFFF;
}

const HUDModeType &GetTopMode(const BSTArray<HUDModeType> &arModesA) {
    return arModesA.QEmpty() ? HUDMode::QAll() : arModesA.GetLast();
}

bool HUDModes::HiddenByDialogueCamera(const BSTArray<HUDModeType> &arModesA) const {
    return ContainsHUDMode(arModesA, HUDMode::QDialogueCameraMode()) && !ContainsHUDMode(ValidHUDModesA, HUDMode::QDialogueCameraMode());
}

bool HUDModes::PowerArmorCanBeVisible(const BSTArray<HUDModeType> &arModesA) {
    static const HUDModes PowerArmorModesS(nsHUDModes::QPowerArmorGeometryModesA());
    return !PowerArmorModesS.HiddenByDialogueCamera(arModesA) && ContainsHUDMode(arModesA, HUDMode::QPowerArmor()) &&
           ContainsHUDMode(PowerArmorModesS.ValidHUDModesA, GetTopMode(arModesA));
}

void HUDModes::OnHUDModesChanged(const BSTArray<HUDModeType> &arModesA) {
    bCanBeVisible = ContainsHUDMode(ValidHUDModesA, GetTopMode(arModesA)) && !HiddenByDialogueCamera(arModesA);
    switch (ePowerArmorHUDVisibilityRule) {
    case PAHVR_ONLY_WITH_PA_HUD_VISIBLE:
        bCanBeVisible = bCanBeVisible && PowerArmorCanBeVisible(arModesA);
        break;
    case PAHVR_ONLY_WITH_PA_HUD_NOT_VISIBLE:
        bCanBeVisible = bCanBeVisible && !PowerArmorCanBeVisible(arModesA);
        break;
    }
}

namespace nsHUDModes {

const HUDModeType &GetCharGenHUDMode(unsigned int aModeIndex) {
    const HUDModeType *pmode = &HUDMode::QInvalid();
    switch (aModeIndex) {
    case 1:
        pmode = &HUDMode::QCharGen_Init();
        break;
    case 2:
        pmode = &HUDMode::QCharGen_WalkingToVault();
        break;
    case 3:
        pmode = &HUDMode::QEndingVideo();
        break;
    }
    return mustDeref(pmode);
}

}  // namespace nsHUDModes
