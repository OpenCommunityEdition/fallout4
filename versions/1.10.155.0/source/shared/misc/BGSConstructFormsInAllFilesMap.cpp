#include "bscore/bsthashmap.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsconstructformsinallfilesmap.h"
#include "shared/misc/bgsconstructformsinallfilesmap.local.h"

BGSConstructFormsMap::BGSConstructFormsMap() : iFlags(0) {}

BGSConstructCellsMap::BGSConstructCellsMap() {}

namespace {

GetFlagFunctor::GetFlagFunctor(unsigned int auiFlags) : uiFlags(auiFlags), bFound(false) {}

GetFlagFunctor::~GetFlagFunctor() {}

}  // namespace

BGSConstructCellSubBlocksMap::BGSConstructCellSubBlocksMap() {}

BGSConstructCellBlocksMap::BGSConstructCellBlocksMap(bool abExteriors) : pPersistentCell(0), bExteriors(abExteriors) {}

BGSConstructWorldSpacesMap::BGSConstructWorldSpacesMap() {}

BGSConstructFormsInFileMap::BGSConstructFormsInFileMap() : pInteriorCells(0), pWorldSpaces(0), iCount(0) {}

OffsetData::OffsetData() : iOffset(0), pFormsMap(0) {}

OffsetData::OffsetData(unsigned int aiOffset, BGSConstructFormsMap *apFormsMap) : iOffset(aiOffset), pFormsMap(apFormsMap) {}

bool OffsetData::IsValid() {
    return iOffset != 0;
}

void OffsetData::Clear() {
    iOffset = 0;
    pFormsMap = 0;
}

int OffsetDataSortFunction(const OffsetData &apData1, const OffsetData &apData2) {
    if (apData1.iOffset > apData2.iOffset)
        return 1;
    return apData1.iOffset < apData2.iOffset ? -1 : 0;
}

bool BGSConstructedForms::FindForm(TESForm *apForm) const {
    return FindForm(apForm->GetFormID());
}

namespace {

ConstructFormsFunctor::ConstructFormsFunctor(BGSConstructedForms &arForms) : rForms(arForms) {}

ConstructFormsFunctor::~ConstructFormsFunctor() {}

InitReconstructedFormFunctor::InitReconstructedFormFunctor(bool abStillLoading) : bStillLoading(abStillLoading) {}

}  // namespace
