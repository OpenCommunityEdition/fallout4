#include "bscore/compactingstore.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "facegen/trifileio.hpp"
#include "gamebryo/corelibs/nimain/nipoint3.h"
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

const FffTriMorphS *BSFaceGenMorphDataHead::GetMorphByIndex(CompactingStore::Accessor &arAccessor, unsigned char aeMatchingIndex) const {
    const FffTriMorphS *presult = 0;
    for (unsigned int i = 0; i < 108; i += 2) {
        if (presult)
            break;
        if (MorphMapping[i] == aeMatchingIndex) {
            unsigned int slot = MorphMapping[i + 1];
            const FffTriDiffMorphS *match = 0;
            if (slot < 176) {
                match = rTri.GetDiffMorph(arAccessor, slot);
            } else if (slot < 255)
                match = reinterpret_cast<const FffTriDiffMorphS *>(rTri.GetStatMorph(arAccessor, slot - 176));
            presult = match;
        }
    }
    return presult;
}

ExtractWrinkleDataFunctor::ExtractWrinkleDataFunctor(float *apfWeights, unsigned int &auiRLE, unsigned int &auiLastNonZero,
                                                     unsigned int auiMaxWeights) : pfWeights(apfWeights), uiRLE(auiRLE),
                                                     uiLastNonZero(auiLastNonZero), uiMaxWeights(auiMaxWeights), uiCurrWeights(0) {}

void BSFaceGenBaseMorphExtraData::AllocateBaseVerts() {
    if (iVertsCount)
        pBaseVerts = new NiPoint3[iVertsCount];
    else
        pBaseVerts = 0;
}

void BSFaceGenBaseMorphExtraData::FreeBaseVerts() {
    NiPoint3 *ptr = pBaseVerts;
    if (ptr)
        MemoryManager::Instance().Deallocate(ptr);
}

NiPoint3 *BSFaceGenBaseMorphExtraData::AccessBaseVerts(CompactingStore::Accessor &arAccessor) const {
    return pBaseVerts;
}

void BSFaceGenBaseMorphExtraData::KillSDM() {
    sTag = BSFixedString(0);
}
