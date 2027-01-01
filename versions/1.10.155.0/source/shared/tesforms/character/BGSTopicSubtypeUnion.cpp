#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgstopicsubtypeunion.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicdef.h"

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

TESTopic *BGSTopicSubtypeUnion::QTopicSpecific() const {
    if (eMode == TOPIC_MODE_SPECIFIC)
        return static_cast<TESTopic *>(TESForm::GetFormByNumericID(eGeneralTopicSubtype));
    return 0;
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
