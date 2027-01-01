#include "shared/ai/bgsprocedureorbit.h"

unsigned int BGSProcedureOrbit::GetNumParamsExpected() const {
    return 5;
}

bool BGSProcedureOrbit::GetContinueWhenDone() const {
    return true;
}
