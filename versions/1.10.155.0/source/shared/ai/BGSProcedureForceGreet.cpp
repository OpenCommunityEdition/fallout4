#include "bssystem/bsfixedstring.h"
#include "shared/ai/bgsproceduredialogueactivate.h"
#include "shared/ai/bgsprocedureforcegreet.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iproceduretreeitem.h"

unsigned int BGSProcedureForceGreet::GetNumParamsExpected() const {
    return 3;
}

bool BGSProcedureForceGreet::ValidateExecState(const IProcedureTreeExecState &arState) const {
    return arState.QType() == BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::QTypeS();
}
