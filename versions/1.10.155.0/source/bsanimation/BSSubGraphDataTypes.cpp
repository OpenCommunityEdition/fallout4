#include "bsanimation/bssubgraphdatatypes.h"

SubgraphHandle::SubgraphHandle() : ulHandle(0) {}

SubgraphHandle::SubgraphHandle(unsigned __int64 aulHandle) : ulHandle(aulHandle) {}

SubgraphIdentifier::SubgraphIdentifier() : ulIdentifier(0) {}

SubgraphIdentifier::SubgraphIdentifier(unsigned __int64 aulIdentifier) : ulIdentifier(aulIdentifier) {}
