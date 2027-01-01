// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenmorphdata.h"

template NiPointer<NiGeometryData>::NiPointer<NiGeometryData>();
template NiPointer<NiGeometryData>::~NiPointer<NiGeometryData>();
template NiPointer<BSSkin::Instance> & NiPointer<BSSkin::Instance>::operator=(BSSkin::Instance *);
template bool NiPointer<BSFaceGenMorphData>::operator!=(BSFaceGenMorphData *) const;
template bool NiPointer<BSSkin::Instance>::operator!=(BSSkin::Instance *) const;
template BSSkin::Instance * NiPointer<BSSkin::Instance>::Acquire(BSSkin::Instance *);
template void NiPointer<BSSkin::Instance>::Release(BSSkin::Instance *);
template void NiPointer<NiGeometryData>::Release(NiGeometryData *);
