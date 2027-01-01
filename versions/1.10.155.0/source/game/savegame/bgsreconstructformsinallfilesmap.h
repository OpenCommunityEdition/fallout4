#pragma once
#include "bscore/bscoretypes.h"
#include "shared/misc/bgsconstructformsinallfilesmap.h"

struct ConstructFormData;

enum RECONSTRUCT_FLAGS {
    RECONSTRUCT_REVERT_ONLY = 0x10000,
};

class BGSReconstructFormsInAllFilesMap : public BGSConstructFormsInAllFilesMap {
public:
    BGSReconstructFormsInAllFilesMap();
    ~BGSReconstructFormsInAllFilesMap();
    void ReconstructForms(bool abStillLoading);
    static BSContainer::ForEachResult InitReconstructedForm(const ConstructFormData & arFormData);
};
