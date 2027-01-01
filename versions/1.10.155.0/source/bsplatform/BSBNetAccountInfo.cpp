#include "bscore/bstarray.h"
#include "bsplatform/bsbnetaccountinfo.h"

BSPlatform::BSBNetAccountInfo::BSBNetAccountInfo() : sEmailAddress(""), sUsername(""), bNewsOptIn(false), bCoppaCompliant(false),
    AcceptedLegalDocuments(10) {
}

namespace BSPlatform {

void BSBNetAccountInfo::AcceptLegalDocument(int aiDocumentId) {
    for (unsigned int i = 0; i < AcceptedLegalDocuments.QSize(); ++i) {
        if (AcceptedLegalDocuments[i] == aiDocumentId)
            return;
    }
    AcceptedLegalDocuments.Add(aiDocumentId);
}

void BSBNetAccountInfo::GetAcceptedLegalDocuments(BSTArray<int, BSTArrayHeapAllocator> &arAcceptedDocuments) const {
    AcceptedLegalDocuments.CopyTo(arAcceptedDocuments);
}

}  // namespace BSPlatform
