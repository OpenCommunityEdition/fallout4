#include "bssystem/bsfixedstring.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesidlemanager.h"

namespace ActionInterpreter {

bool InterpretAction(BGSActionData &arData) {
    const char *result = arData.QAnimEvent().QString();
    if (result) {
        unsigned char uiValue = *result;
        if (uiValue)
            return true;
        TESIdleManager *pIdleManager = &TESIdleManager::QInstance();
        TESIdleForm *pIdleForm = pIdleManager->GetIdleToPlay(&arData);
        bool bretVal = pIdleForm != 0;
        if (!bretVal)
            arData.SetResult(-1);
        return bretVal;
    }
    TESIdleManager *pOtherIdleManager = &TESIdleManager::QInstance();
    TESIdleForm *otherResult = pOtherIdleManager->GetIdleToPlay(&arData);
    bool bResult = otherResult != 0;
    if (!bResult)
        arData.SetResult(-1);
    return bResult;
}

}  // namespace ActionInterpreter
