#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsnavmeshableobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/teswaterform.h"

namespace BGSAudio { void PlayOneShot(const BGSSoundDescriptorForm *apSound, unsigned int aiOtherFlags, const NiPoint3 *apPosition, NiAVObject *apToFollow); }
extern SettingT<GameSettingCollection> sWaterName;
BaseFormComponent *GetComponentsTESObjectACTI(TESForm *, unsigned int);

SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");

namespace {

RegisterComponentAccessFunction TESObjectACTIregister(27, GetComponentsTESObjectACTI);

}  // namespace

TESObjectACTI::TESObjectACTI() {
    SetFormType(ACTI_ID);
    pSoundLoop = 0;
    pSoundActivate = 0;
    pWaterForm = 0;
    uiFlags = 0;
    SetInitialized(true);
}

void TESObjectACTI::InitializeData() {
    pSoundLoop = 0;
    pSoundActivate = 0;
    pWaterForm = 0;
    uiFlags = 0;
}

bool TESObjectACTI::Load(TESFile *apFile) {
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        LoadActivatorData(apFile);
        LoadEmbeddedNavmesh(apFile);
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

void TESObjectACTI::SetDangerous(bool abVal) {
    SetFormFlags(0x20000, abVal);
}

void TESObjectACTI::SetIgnoreInteraction(bool abVal) {
    SetFormFlags(0x100000, abVal);
}

BGSDefaultObject kActivatorIsSwitch("ActivatorIsSwitch", 4, "Keyword to signify whether an Activator is a switch.");

namespace {

void PlaySoundAtActi(const BGSSoundDescriptorForm &arSoundForm, const TESObjectREFR &arActiRef) {
    NiAVObject *psoundNode = arActiRef.Get3D();
    NiAVObject *pattachNode = psoundNode ? psoundNode->GetObjectByName(FixedStrings::strAttachSound) : 0;
    psoundNode = pattachNode ? pattachNode : psoundNode;
    const NiPoint3 *position = psoundNode ? &psoundNode->GetWorldTranslate() : &arActiRef.GetLocationOnReference();
    BGSAudio::PlayOneShot(&arSoundForm, 0, position, psoundNode);
}

}  // namespace

void TESObjectACTI::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(4))
        apSaveGameBuffer->SaveString(GetFullName(), 0);
}

const char *TESObjectACTI::GetFullName() const {
    if (GetFullNameString().QString() && *GetFullNameString().QString() != 0)
        return GetFullNameString().QString();
    if (pWaterForm) {
        const char *pFullName = pWaterForm->GetFullName();
        if (pFullName && *pFullName != 0)
            return pFullName;
        return sWaterName.String();
    }
    return 0;
}

COMMAND_REFUSAL_TYPE TESObjectACTI::CalculateDoFavor(Actor *apActor, bool abOwned, TESObjectREFR *apItemActivated,
    float afMoralityMult) const {
    if (abOwned) {
        if (afMoralityMult > 2.0f) {
            apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_MORALITY_REFUSE, pPlayer, 0, false, false, true,
                false);
            return COMMAND_REFUSAL_MORAL;
        }
    }
    bool r = GetCanInteract(*apActor, *apItemActivated);
    if (!r) {
        apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_REFUSE, pPlayer, 0, r, r, true, r);
        apActor->GetCurrentAIProcess()->SetDoingCommand(false);
        return COMMAND_REFUSAL_IMPOSSIBLE;
    }
    return COMMAND_REFUSAL_NONE;
}
