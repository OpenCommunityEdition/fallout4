#include <math.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/compactingstore.h"
#include "facegen/trifileio.hpp"
#include "facegen/trifileio.local.h"

const float MIN_OFFSET = 0.01f;

bool ShortVert::NotZero(short asV, float afMult) {
    return fabsf(static_cast<float>(asV) * afMult) >= 0.01f;
}

bool ShortVert::NotZero(float afMult) const { return NotZero(sX, afMult) || NotZero(sY, afMult) || NotZero(sZ, afMult); }

bool Any4Value(const BSScrapArray<ShortVert> &arDataA, unsigned int auiIndex, float afMult) {
    for (unsigned int ui = 0; ui < 4; ++ui) {
        if (arDataA[auiIndex + ui].NotZero(afMult))
            return true;
    }
    return false;
}

const FffTriDiffMorphS *FffTriFileDataS::GetDiffMorph(CompactingStore::Accessor &arAccessor, unsigned int auiIndex) const {
    return &(diffMorphList.QSize() ? &diffMorphList.GetFirst() : 0)[auiIndex];
}

const FffTriStatMorphS *FffTriFileDataS::GetStatMorph(CompactingStore::Accessor &arAccessor, unsigned int auiIndex) const {
    return &(statMorphList.QSize() ? &statMorphList.GetFirst() : 0)[auiIndex];
}
