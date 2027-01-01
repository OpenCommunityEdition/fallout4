#include "bscore/compactingstore.h"
#include "facegen/trifileio.hpp"
#include "shared/facegen/bsfacegenmorphdata.h"
#include "shared/facegen/bsfacegenmorphdata.local.h"

BSFaceGenMorphData::~BSFaceGenMorphData() {}

const FffTriMorphS *BSFaceGenMorphData::GetMorph(CompactingStore::Accessor &arAccessor, unsigned int auiValue) const {
    if (auiValue < 176)
        return rTri.GetDiffMorph(arAccessor, auiValue);
    if (auiValue < 255)
        return rTri.GetStatMorph(arAccessor, auiValue - 176);
    return 0;
}

ExtractWrinkleDataFunctor::ExtractWrinkleDataFunctor(float *apfWeights, unsigned int &auiRLE, unsigned int &auiLastNonZero,
                                                     unsigned int auiMaxWeights) : pfWeights(apfWeights), uiRLE(auiRLE),
                                                     uiLastNonZero(auiLastNonZero), uiMaxWeights(auiMaxWeights), uiCurrWeights(0) {}
