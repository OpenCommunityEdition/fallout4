#include "bscore/bstarray.h"
#include "bsplatform/bsbnetaccountinfo.h"

namespace BSPlatform {

void BSBNetAccountInfo::GetAcceptedLegalDocuments(BSTArray<int, BSTArrayHeapAllocator> &arAcceptedDocuments) const {
    AcceptedLegalDocuments.CopyTo(arAcceptedDocuments);
}

}  // namespace BSPlatform
