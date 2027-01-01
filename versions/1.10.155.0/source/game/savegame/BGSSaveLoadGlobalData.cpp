#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "game/ai/animation/animationobjects.h"
#include "game/ai/attractionobjectlos.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/vats.h"
#include "game/ai/detection/detectionmanager.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/processlists.h"
#include "game/dialogue/menutopic.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/misc/main.h"
#include "game/savegame/bgsreconstructformsinallfilesmap.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadglobaldata.h"
#include "game/savegame/bgssaveloadglobaldata.local.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadstoragewrappers.h"
#include "game/script/bgsgamevm.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorcause.h"
#include "shared/ai/bgsprocedurerange.h"
#include "shared/ai/bgsscenefiller.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/ingredientitem.h"
#include "shared/misc/screensplatter.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace BGSAnimationSystemUtils { bool GlobalLoadGame(BGSLoadGameBuffer *__formal); }
namespace MiscStatManager { void LoadGame(BGSLoadGameBuffer &arLoadGameBuffer); }
namespace RadioManager { void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer); }
namespace TESAudio { void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer); }
namespace UISaveLoadStaticData { void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer); }
void SaveGameWarning(const char *apMessage, ...);
namespace BGSAnimationSystemUtils { bool GlobalSaveGame(BGSSaveGameBuffer *__formal); }
namespace MiscStatManager { void SaveGame(BGSSaveGameBuffer &arSaveGameBuffer); }
namespace RadioManager { void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer); }
namespace TESAudio { void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer); }
namespace UISaveLoadStaticData { void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer); }
namespace UISaveLoadStaticData { void FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer); }
namespace NVFlex { void Reset(); }
void SaveGameDataToFileFunction(BGSSaveLoadFile *apFile, const void *apData, unsigned __int64 aSize);
extern DetectionManager *pDetectionManager;
namespace MiscStatManager { void Revert(); }
namespace RadioManager { void Revert(); }
namespace TESAudio { void Revert(BGSLoadGameBuffer *__formal); }
namespace UISaveLoadStaticData { void Revert(BGSLoadGameBuffer *apLoadGameBuffer); }
void SaveGameWarning(const char *, ...);

unsigned int BGSSaveLoadGlobalData::SaveGlobalDataRange(BGSSaveLoadFile *apFile, unsigned int auiStart, unsigned int auiEnd) {
    unsigned int uicount = 0;
    BGSSaveGameBuffer saveGameBuffer;
    for (unsigned int i = auiStart; i < auiEnd; ++i) {
        if (SaveGlobalData(i, &saveGameBuffer)) {
            SaveGameDataToFileFunction(apFile, &i, 4);
            saveGameBuffer.Save(apFile);
            saveGameBuffer.ClearPosition();
        } else {
            if (!(i == 1001 || i == 9))
                continue;
            SaveGameDataToFileFunction(apFile, &i, 4);
            unsigned int uifilePosition = 0;
            SaveGameDataToFileFunction(apFile, &uifilePosition, 4);
            unsigned int uisize = apFile->GetFilePosition();
            SaveGlobalData(i, apFile);
            uifilePosition = apFile->GetFilePosition() - uisize;
            apFile->SeekSet(uisize - 4);
            SaveGameDataToFileFunction(apFile, &uifilePosition, 4);
            apFile->SeekSet(uisize + uifilePosition);
        }
        ++uicount;
    }
    return uicount;
}

bool BGSSaveLoadGlobalData::SaveGlobalData(unsigned int auiGlobalDataType, BGSSaveGameBuffer *apSaveGameBuffer) {
    switch (auiGlobalDataType) {
    case 1:
        SaveLocationData(apSaveGameBuffer);
        return true;
    case 2:
        tes->SaveGame(apSaveGameBuffer);
        return true;
    case 3:
        SaveGlobals(apSaveGameBuffer);
        return true;
    case 100:
        ProcessLists::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 101:
        CombatManager::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData::SaveGame(apSaveGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 5:
        SaveEffects(apSaveGameBuffer);
        return true;
    case 0:
        MiscStatManager::SaveGame(*apSaveGameBuffer);
        return true;
    case 6:
        Sky::GetInstance()->SaveGame(apSaveGameBuffer);
        return true;
    case 103:
        ActorCause::SaveActorCausesList(apSaveGameBuffer);
        return true;
    case 7:
        TESAudio::SaveGame(apSaveGameBuffer);
        return true;
    case 8:
        TESWorldSpace::SaveAllSkyCellIDs(apSaveGameBuffer);
        return true;
    case 105:
        BGSLocation::SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 106:
        TESQuest::SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 10:
        BGSStoryTeller::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 11:
        TESForm::SaveGameUnloadedFormData(apSaveGameBuffer);
        return true;
    case 116:
        AnimationObjects::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 108:
        return BGSAnimationSystemUtils::GlobalSaveGame(apSaveGameBuffer);
    case 109:
        PlayerControls::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 113:
        MenuTopicManager::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 110:
        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 111:
        IngredientItem::SaveSharedData(apSaveGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 117:
        RadioManager::SaveGame(apSaveGameBuffer);
        return true;
    case 1000:
        ProcessLists::QInstance().SaveTempEffects(apSaveGameBuffer);
        return true;
    case 1002:
        AnimationObjects::QInstance().SaveAnimation(apSaveGameBuffer);
        return true;
    case 1003:
        VATS::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    case 1005:
        appMain->SaveGame(apSaveGameBuffer);
        return true;
    case 1006:
        TESTopicInfo::SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 1007:
        Explosion::Manager::QInstance().SaveGame(apSaveGameBuffer);
        return true;
    default:
        SaveGameWarning("Unknown global data type %u in SaveGlobalData()", auiGlobalDataType);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}

bool BGSSaveLoadGlobalData::SaveGlobalData(unsigned int auiGlobalDataType, BGSSaveLoadFile *apSaveGameBuffer) {
    SaveStorageWrapper kSaveStorageWrapper(*apSaveGameBuffer);
    if (auiGlobalDataType != 9) {
        if (auiGlobalDataType != 1001) {
            SaveGameWarning("Unknown global data type %u in SaveGlobalData()", auiGlobalDataType);
            return false;
        }
        GameVM::QInstance().SaveGame(kSaveStorageWrapper);
        return true;
    }
    return BSInputEnableManager::QInstance().SaveGame(kSaveStorageWrapper);
}

bool BGSSaveLoadGlobalData::LoadGlobalData(unsigned int auiGlobalDataType, BGSLoadGameBuffer *apLoadGameBuffer) {
    switch (auiGlobalDataType) {
    case 1:
        LoadLocationData(apLoadGameBuffer);
        return true;
    case 2:
        tes->LoadGame(apLoadGameBuffer);
        return true;
    case 3:
        LoadGlobals(apLoadGameBuffer);
        return true;
    case 100:
        ProcessLists::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 101:
        CombatManager::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData::LoadGame(apLoadGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 5:
        LoadEffects(apLoadGameBuffer);
        return true;
    case 0:
        MiscStatManager::LoadGame(*apLoadGameBuffer);
        return true;
    case 6:
        Sky::GetInstance()->LoadGame(apLoadGameBuffer);
        return true;
    case 103:
        ActorCause::LoadActorCausesList(apLoadGameBuffer);
        return true;
    case 7:
        TESAudio::LoadGame(apLoadGameBuffer);
        return true;
    case 8:
        TESWorldSpace::LoadAllSkyCellIDs(apLoadGameBuffer);
        return true;
    case 105:
        BGSLocation::LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 106:
        TESQuest::LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 10:
        BGSStoryTeller::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 11:
        TESForm::LoadGameUnloadedFormData(apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 108:
        return BGSAnimationSystemUtils::GlobalLoadGame(apLoadGameBuffer);
    case 109:
        PlayerControls::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 110:
        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 111:
        IngredientItem::LoadSharedData(apLoadGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 117:
        RadioManager::LoadGame(apLoadGameBuffer);
        return true;
    case 1000:
        ProcessLists::QInstance().LoadTempEffects(apLoadGameBuffer);
        return true;
    case 1002:
        AnimationObjects::QInstance().LoadAnimation(apLoadGameBuffer);
        return true;
    case 1003:
        VATS::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    case 1005:
        appMain->LoadGame(apLoadGameBuffer);
        return true;
    case 1006:
        TESTopicInfo::LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 1007:
        Explosion::Manager::QInstance().LoadGame(apLoadGameBuffer);
        return true;
    default:
        SaveGameWarning("Unknown global data type %u in LoadGlobalData()", auiGlobalDataType);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}

bool BGSSaveLoadGlobalData::LoadGlobalData(unsigned int auiGlobalDataType, BGSSaveLoadFile *apFile) {
    LoadStorageWrapper kstorage(*apFile);
    bool bretVal = false;
    switch (auiGlobalDataType) {
    case 9:
        bretVal = BSInputEnableManager::QInstance().LoadGame(kstorage);
        break;
    case 1001:
        GameVM::QInstance().LoadGame(kstorage);
        bretVal = true;
        break;
    default:
        SaveGameWarning("Unknown global data type %u in LoadGlobalData()", auiGlobalDataType);
        break;
    }
    return bretVal;
}

bool BGSSaveLoadGlobalData::InitGlobalData(unsigned int auiGlobalDataType, BGSLoadGameBuffer *apLoadGameBuffer) {
    switch (auiGlobalDataType) {
    case 100:
        ProcessLists::QInstance().InitLoadGame(apLoadGameBuffer);
        return true;
    case 103:
        ActorCause::InitLoadActorCausesList(apLoadGameBuffer);
        return true;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 101:
    case 102:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
    case 1000:
        break;
    case 1001:
        break;
    case 1003:
        break;
    case 1004:
        break;
    case 1005:
        break;
    case 1006:
        break;
    case 1007:
        break;
    default:
        SaveGameWarning("Unknown global data type %u in InitGlobalData()", auiGlobalDataType);
        break;
    }
    return false;
}

bool BGSSaveLoadGlobalData::FinishLoadGlobalData(unsigned int auiGlobalDataType, BGSLoadGameBuffer *apLoadGameBuffer) {
    switch (auiGlobalDataType) {
    case 2:
        tes->FinishLoadGame(apLoadGameBuffer);
        return true;
    case 101:
        CombatManager::QInstance().FinishLoadGame(apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData::FinishLoadGame(apLoadGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager::QInstance().PerformQueuedDeletes();
        return true;
    case 6:
        Sky::GetInstance()->FinishLoadGame(apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects::QInstance().FinishLoadGame();
        return true;
    case 109:
        PlayerControls::QInstance().FinishLoadGame(apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager::QInstance().FinishLoadGame(apLoadGameBuffer);
        return true;
    case 1000:
        ProcessLists::QInstance().FinishLoadTempEffects(apLoadGameBuffer);
        return true;
    case 0:
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 100:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 110:
    case 111:
    case 112:
    case 114:
    case 115:
    case 117:
        break;
    case 1001:
        break;
    case 1002:
        break;
    case 1003:
        break;
    case 1004:
        break;
    case 1005:
        break;
    case 1006:
        break;
    case 1007:
        break;
    default:
        SaveGameWarning("Unknown global data type %u in FinishLoadGlobalData()", auiGlobalDataType);
        break;
    }
    return false;
}

void BGSSaveLoadGlobalData::RevertGlobalDataRange(unsigned int auiStart, unsigned int auiEnd, bool abFullRevert) {
    BGSLoadGameBuffer kLoadGameBuffer;
    for (unsigned int i = auiStart; i < auiEnd; ++i)
        RevertGlobalData(i, &kLoadGameBuffer, abFullRevert);
}

bool BGSSaveLoadGlobalData::RevertGlobalData(unsigned int auiGlobalDataType, BGSLoadGameBuffer *apLoadGameBuffer, bool abFullRevert) {
    switch (auiGlobalDataType) {
    case 2:
        tes->Revert(apLoadGameBuffer);
        return true;
    case 3:
        if (!abFullRevert)
            return false;
        RevertGlobals();
        return true;
    case 100:
        ProcessLists::QInstance().Revert(apLoadGameBuffer);
        return true;
    case 101:
        CombatManager::QInstance().Revert(apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData::Revert(apLoadGameBuffer);
        return true;
    case 9:
        BSInputEnableManager::QInstance().Revert();
        return true;
    case 5:
        RevertEffects();
        return true;
    case 0:
        MiscStatManager::Revert();
        return true;
    case 6:
        Sky::GetInstance()->Revert(apLoadGameBuffer);
        return true;
    case 103:
        ActorCause::RevertActorCausesList(apLoadGameBuffer);
        return true;
    case 7:
        TESAudio::Revert(apLoadGameBuffer);
        return true;
    case 105:
        BGSLocation::RevertStaticData(apLoadGameBuffer);
        return true;
    case 106:
        TESQuest::RevertStaticData(apLoadGameBuffer);
        return true;
    case 107:
        AttractionObjectLOSManager::QInstance().Clear();
        return true;
    case 10:
        BGSStoryTeller::QInstance().Revert(apLoadGameBuffer);
        return true;
    case 11:
        TESForm::RevertUnloadedFormData(apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects::QInstance().ReleaseAnimationObjects();
        return true;
    case 104:
        pDetectionManager->Clear();
        return true;
    case 109:
        PlayerControls::QInstance().Revert(apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager::QInstance().Revert(apLoadGameBuffer);
        return true;
    case 110:
        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().Revert(apLoadGameBuffer);
        return true;
    case 111:
        IngredientItem::RevertSharedData(apLoadGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton::QInstance().Revert(apLoadGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton::QInstance().Revert(apLoadGameBuffer);
        return true;
    case 117:
        RadioManager::Revert();
        return true;
    case 1000:
        ProcessLists::QInstance().RevertTempEffects(apLoadGameBuffer);
        return true;
    case 1001:
        GameVM::QInstance().Revert();
        return true;
    case 1003:
        VATS::QInstance().SetMagicTimeSlowdown(0.0f, 1.0f);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager::QInstance().Revert();
        return true;
    case 1005:
        appMain->Revert(apLoadGameBuffer);
        return true;
    case 1006:
        TESTopicInfo::RevertStaticData(apLoadGameBuffer);
        return true;
    case 1007:
        Explosion::Manager::QInstance().Revert();
        return true;
    case 1:
    case 4:
    case 8:
    case 108:
    case 112:
    case 1002:
        return false;
    default:
        SaveGameWarning("Unknown global data type %u in RevertGlobalData()", auiGlobalDataType);
        return false;
    }
}

namespace {

SaveGlobalsFunctor::SaveGlobalsFunctor(BGSSaveGameBuffer *apSave) : apSaveGameBuffer(apSave), uiSaveGameCount(0) {}

AddToGlobalsMapFunctor::AddToGlobalsMapFunctor(BSTScrapHashMap<TESGlobal *, bool> &arGlobalsMap) : rGlobalsMap(arGlobalsMap) {}

RevertGlobalsFunctor::RevertGlobalsFunctor(BGSReconstructFormsInAllFilesMap &arReconstructForms) : rReconstructForms(arReconstructForms) {}

BSContainer::ForEachResult RevertGlobalsFunctor::operator()(TESForm *apForm) {
    rReconstructForms.AddForm(apForm, 0);
    return BSContainer::Continue;
}

}  // namespace

void BGSSaveLoadGlobalData::RevertEffects() {
    ScreenSplatter::Clear();
    BSParticleSystemManager::GetMasterParticleSystemManager()->ClearAllParticles();
    NVFlex::Reset();
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *plist = tes->GetActiveImageSpaceModifierList();
    while (plist) {
        ImageSpaceModifierInstance *pmod = plist->GetItem();
        if (pmod && !pmod->QPermanent()) {
            NiPointer<ImageSpaceModifierInstance> spModifier(pmod);
            plist->Remove(spModifier);
        } else {
            if (pmod)
                pmod->SetStrength(0.0f);
            plist = plist->GetNext();
        }
    }
}
