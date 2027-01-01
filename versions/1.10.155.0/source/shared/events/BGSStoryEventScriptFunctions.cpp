#include "bscore/bstsingleton.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/events/bgsstoryeventscriptfunctions.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgslistform.h"

extern const char *pEventDataFunctionNames[4];

const char *BGSStoryEventScriptFunctions::QFunctionName(BGSStoryEventScriptFunctions::FUNCTION aeFunction) {
    return pEventDataFunctionNames[aeFunction];
}

unsigned int BGSStoryEventScriptFunctions::GetEventData(const BGSStoryEvent *apEvent, BGSStoryEventScriptFunctions::FUNCTION aeFunction,
    unsigned int auiMemberID, void *apData) {
    if (!apEvent || aeFunction >= FUNCTION_COUNT)
        return 0;
    unsigned int uimemberIndex = apEvent->QEventIndex();
    unsigned int uiresult = 0;
    unsigned int index = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(uimemberIndex, auiMemberID);
    if (index != 0xFFFFFFFF) {
        switch (aeFunction) {
        case GET_IS_ID:
            if (const_cast<BGSStoryEvent *>(apEvent)->QBaseForm(index) == apData)
                uiresult = 1;
            break;
        case IS_IN_LIST: {
            TESForm *pform = const_cast<BGSStoryEvent *>(apEvent)->QBaseForm(index);
            if (apData && static_cast<BGSListForm *>(apData)->ContainsItem(pform))
                uiresult = 1;
            break;
        }
        case GET_VALUE:
            uiresult = const_cast<BGSStoryEvent *>(apEvent)->QValue(index);
            break;
        case HAS_KEYWORD: {
            BGSKeywordForm *pkeywordForm = BGSKeywordForm::GetFormAsKeywordForm(const_cast<BGSStoryEvent *>(apEvent)->QBaseForm(index));
            if (pkeywordForm && pkeywordForm->HasKeyword(static_cast<const BGSKeyword *>(apData), 0))
                uiresult = 1;
            break;
        }
        }
    }
    return uiresult;
}
