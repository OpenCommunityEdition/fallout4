#include "shared/formcomponents/tesform.h"
#include "shared/radiant_story/bgsstorymanagernodebase.h"

void BGSStoryManagerNodeBase::InitializeData() {
    TESForm::InitializeData();
    pParent = 0;
    pPrevSibling = 0;
    iMaxQuests = 0;
    iFlags = 0;
}
