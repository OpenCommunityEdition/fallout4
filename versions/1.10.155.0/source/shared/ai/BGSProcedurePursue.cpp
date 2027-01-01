#include "shared/ai/bgsprocedurepursue.h"
#include "shared/ai/ipackagedata.h"

extern const IPackageDataTypeCheck *pTypeCheckTarget;
extern const IPackageDataTypeCheck *pTypeCheckLocation;
extern const IPackageDataTypeCheck *pTypeCheckBool;

const BGSProcedureParamInfo kProcedurePursueParamTypes[] = {
    { "Target", pTypeCheckTarget, true },
    { "WhileWithinLocation", pTypeCheckLocation, false },
    { "UntilWithinLocation", pTypeCheckLocation, false },
    { "WarnToLeave", pTypeCheckBool, false },
};

unsigned int BGSProcedurePursue::GetNumParamsExpected() const {
    return 4;
}
