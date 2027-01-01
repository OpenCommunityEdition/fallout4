// The inline functions and templates of headers that the original's compiler wrote out for NiSkinPartition.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiSkinPartition;
class __declspec(dllexport) BSGeometry;

#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitset.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void NiStreamLoadBinary<unsigned char>(NiStream &, unsigned char *, unsigned int);
template void NiStreamSaveBinary<unsigned char>(NiStream &, unsigned char const *, unsigned int);
template bool NiPointer<BSGeometrySegmentData>::operator!=(BSGeometrySegmentData *) const;
template void NiTSet<unsigned short, NiTMallocInterface<unsigned short>>::Add(unsigned short const &);
template unsigned short * NiTMallocInterface<unsigned short>::Allocate(unsigned int);
template void NiTMallocInterface<unsigned short>::Deallocate(unsigned short *);
template unsigned short const & NiTSet<unsigned short, NiTMallocInterface<unsigned short>>::GetAt(unsigned int) const;
template NiSkinPartition::Interaction & NiTSet<NiSkinPartition::Interaction, NiTMallocInterface<NiSkinPartition::Interaction>>::GetAt(unsigned int);
template NiSkinPartition::Interaction const & NiTSet<NiSkinPartition::Interaction, NiTMallocInterface<NiSkinPartition::Interaction>>::GetAt(unsigned int) const;
template unsigned int NiTSet<unsigned short, NiTMallocInterface<unsigned short>>::GetSize() const;
template unsigned int NiTSet<NiSkinPartition::Interaction, NiTMallocInterface<NiSkinPartition::Interaction>>::GetSize() const;
template void NiTSet<NiSkinPartition::Interaction, NiTMallocInterface<NiSkinPartition::Interaction>>::OrderedRemoveAt(unsigned int);
template struct Emit<bool (NiSkinPartition::Partition::*)() const, &NiSkinPartition::Partition::QGlobalVB>;
template void NiTSet<unsigned short, NiTMallocInterface<unsigned short>>::Realloc(unsigned int);

#ifdef BETAVERSION
template struct Emit<BSGeometrySegmentData * (NiSkinPartition::Partition::*)() const, &NiSkinPartition::Partition::QSegmentData>;
#endif
