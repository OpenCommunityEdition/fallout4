#include "game/ai/procedure.h"
#include "shared/sharedenums.h"

extern char ProcedureCount[52];

int Procedure::GetProcedureCount(PACKAGE_PROCEDURE_TYPE aetype) {
    if (aetype >= PACKAGE_PROCEDURE_EXPLORE_TRAVEL && aetype <= PACKAGE_PROCEDURE_CLEAR_POWER_ARMOR_EXIT)
        return ProcedureCount[aetype];
    return -1;
}
