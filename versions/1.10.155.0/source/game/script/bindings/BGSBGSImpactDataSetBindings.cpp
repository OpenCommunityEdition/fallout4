#include "bsscript/bsscriptivirtualmachine.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"

namespace GameScript {

void BindBGSImpactDataSetTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSImpactDataSet::uiTypeID, "ImpactDataSet");
}

}  // namespace GameScript
