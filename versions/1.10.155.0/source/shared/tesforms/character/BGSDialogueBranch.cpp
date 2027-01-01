#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/testopic.h"

void BGSDialogueBranch::InitializeData() {
    uiFlags = 1;
    pQuest = 0;
    pStartingTopic = 0;
}

void BGSDialogueBranch::ClearData() {
    InitializeData();
}

void BGSDialogueBranch::SetStartingTopic(TESTopic *apStartingTopic) {
    pStartingTopic = apStartingTopic;
}
