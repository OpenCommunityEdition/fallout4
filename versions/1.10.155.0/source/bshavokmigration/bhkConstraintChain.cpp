#include "bshavokmigration/bhkconstraint.h"
#include "bshavokmigration/bhkconstraintchain.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

NiImplementRTTI(bhkConstraintChain, bhkConstraint);

void hkConstraintChainCinfo::LoadBinary(NiStream &arStream) {
    arStream.ReadMultipleLinkIDs();
    hkConstraintCinfo::LoadBinary(arStream);
}

void hkConstraintChainCinfo::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

bhkConstraintChain::~bhkConstraintChain() {
    Kill();
    --iCount;
}

void bhkConstraintChain::SaveBinary(NiStream &arStream) {
    bhkConstraint::SaveBinary(arStream);
}

void bhkConstraintChain::LoadBinary(NiStream &arStream) {
    bhkConstraint::LoadBinary(arStream);
}
