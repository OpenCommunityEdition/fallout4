#include "bscore/bsstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern DIALOGUE_SUBTYPE_DATA pTopicSubtypeData[125];

BGSTopicSubtypeUnion::BGSTopicSubtypeUnion() : eMode(TOPIC_MODE_SPECIFIC), eGeneralTopicSubtype(DST_PLAYERDIALOGUE_CUSTOM) {}

BGSTopicSubtypeUnion::~BGSTopicSubtypeUnion() {
    eMode = TOPIC_MODE_SPECIFIC;
    eGeneralTopicSubtype = DST_PLAYERDIALOGUE_CUSTOM;
}

void BGSTopicSubtypeUnion::SetTopic(TESTopic *apTopic) {
    eMode = TOPIC_MODE_SPECIFIC;
    eGeneralTopicSubtype = static_cast<DIALOGUE_SUBTYPE>(apTopic ? apTopic->GetFormID() : 0);
}

void BGSTopicSubtypeUnion::SetTopicSubtype(DIALOGUE_SUBTYPE aeSubtype) {
    eMode = TOPIC_MODE_GENERAL;
    eGeneralTopicSubtype = aeSubtype;
}

void BGSTopicSubtypeUnion::InitItem(TESForm *apOwner) {}

void BGSTopicSubtypeUnion::Copy(const BGSTopicSubtypeUnion *apOther) {
    TOPIC_MODE kind = apOther->eMode;
    if (!kind) {
        TESForm *found = TESForm::GetFormByNumericID(apOther->eGeneralTopicSubtype);
        eMode = TOPIC_MODE_SPECIFIC;
        DIALOGUE_SUBTYPE resultValue = DST_PLAYERDIALOGUE_CUSTOM;
        if (found)
            resultValue = static_cast<DIALOGUE_SUBTYPE>(found->GetFormID());
        eGeneralTopicSubtype = resultValue;
        return;
    }
    DIALOGUE_SUBTYPE eValue;
    if (kind == TOPIC_MODE_GENERAL)
        eValue = apOther->eGeneralTopicSubtype;
    else
        eValue = DST_COUNT;
    eMode = TOPIC_MODE_GENERAL;
    eGeneralTopicSubtype = eValue;
}

void BGSTopicSubtypeUnion::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf) const {
    if (!eMode) {
        TESForm *object = TESForm::GetFormByNumericID(eGeneralTopicSubtype);
        const char *name;
        if (object)
            name = object->GetFormEditorID();
        else
            name = "NONE";
        arBuf.SPrintF("%s", name);
        return;
    }
    arBuf.SPrintF("(%s)", pTopicSubtypeData[eGeneralTopicSubtype].pName);
}

TESTopic *BGSTopicSubtypeUnion::QTopicSpecific() const {
    if (eMode == TOPIC_MODE_SPECIFIC)
        return static_cast<TESTopic *>(TESForm::GetFormByNumericID(eGeneralTopicSubtype));
    return 0;
}

TESTopicInfo *BGSTopicSubtypeUnion::GetTopicInfo(TESObjectREFR *apSpeaker, TESObjectREFR *apTalkTarget,
    bool &arbDispositionFailureOut) const {
    TESTopicInfo *presult = 0;
    arbDispositionFailureOut = false;
    if (!eMode) {
        TESTopic *ptopic = static_cast<TESTopic *>(TESForm::GetFormByNumericID(eGeneralTopicSubtype));
        if (ptopic)
            presult = ptopic->GetMatchingInfo(arbDispositionFailureOut, apSpeaker, apTalkTarget, false, 0, 0, 0);
    } else {
        DIALOGUE_SUBTYPE subtype = eGeneralTopicSubtype;
        DIALOGUE_TYPE etype = subtype < DST_COUNT ? pTopicSubtypeData[subtype].eType : DIALOGUE_TYPE_COUNT;
        presult = BGSStoryTeller::QInstance().GetRunningQuestTopicInfo(etype, subtype, apSpeaker, apTalkTarget, 0, 0, 0);
    }
    return presult;
}

void BGSTopicSubtypeUnion::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveDataEndian(this, 4, 4, 0);
    if (eMode == TOPIC_MODE_SPECIFIC)
        apSaveGameBuffer->SaveFormID(eGeneralTopicSubtype, 0);
    else
        apSaveGameBuffer->SaveDataEndian(&eGeneralTopicSubtype, 4, 4, 0);
}

void BGSTopicSubtypeUnion::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
    if (eMode == TOPIC_MODE_SPECIFIC)
        apLoadGameBuffer->LoadFormID(uiSpecificTopicID);
    else
        apLoadGameBuffer->LoadDataEndian(&eGeneralTopicSubtype, 4, 4);
}
