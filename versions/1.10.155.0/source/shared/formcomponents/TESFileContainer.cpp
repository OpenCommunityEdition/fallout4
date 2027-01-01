#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesfilecontainer.h"

namespace { extern BSTArray<const TESFileArray *, BSTArrayHeapAllocator> ArrayA; }

const TESFileArray *TESFileArray::GetFileArrayByIndex(unsigned char aucIndex) {
    if (aucIndex < ArrayA.QSize())
        return ArrayA[aucIndex];
    return 0;
}

bool TESFileArray::WouldEqualMinusEnd(const TESFileArray &arArray) const {
    bool bResult = uiNumElements == arArray.uiNumElements - 1;
    for (unsigned int i = 0; bResult; ++i) {
        if (i >= uiNumElements)
            return bResult;
        TESFile *pFile = arArray.pElements[i];
        TESFile *pFile2 = pElements[i];
        bResult = pFile2 == pFile;
    }
    return bResult;
}
