#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/radiant_story/bgsstorymanagertreeform.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopic.h"

extern FORM_ENUM_STRING formEnumString[159];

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

bool BGSDialogueBranch::BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly) {
    bool bretval = false;
    bool bResult = apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString;
    if (bResult) {
        TESQuest *powner = QQuest();
        if (powner) {
            if (abAllowParentGroups)
                bretval = powner->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!bretval) {
                if (apGroupFORM->iFormID == 10 && powner->FormIDMatchesWithoutIndex(apGroupFORM->flags)) {
                    bretval = true;
                } else if (!apGroupFORM->iFormID && apGroupFORM->flags == formEnumString[119].iFormString)
                    bretval = true;
            }
        }
    }
    return bretval;
}

void BGSDialogueBranch::CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup) {
    if (apOutGroupFORM) {
        apOutGroupFORM->form = 0;
        if (apParentGroup) {
            TESQuest *pQuest2 = pQuest;
            if (pQuest2 && apParentGroup->GroupData.iFormID == 0 && apParentGroup->GroupData.flags == formEnumString[80].iFormString) {
                unsigned int uiFormString = formEnumString[2].iFormString;
                apOutGroupFORM->iFormID = 10;
                apOutGroupFORM->form = uiFormString;
                unsigned int uiFormID = pQuest2->GetFormID();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->flags = uiFormID;
                apOutGroupFORM->iVersionControl = 0;
            }
        }
    }
}
