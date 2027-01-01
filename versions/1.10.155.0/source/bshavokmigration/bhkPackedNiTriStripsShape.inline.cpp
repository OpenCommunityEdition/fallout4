// The inline functions and templates of headers that the original's compiler wrote out for bhkPackedNiTriStripsShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#endif

#ifdef BETAVERSION
template NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::NiTArray<unsigned short, NiTMallocInterface<unsigned short>>(unsigned int, unsigned int);
template NiTPrimitiveArray<unsigned short>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::~NiTArray<unsigned short, NiTMallocInterface<unsigned short>>();
template NiTPrimitiveArray<unsigned short>::~NiTPrimitiveArray();
template unsigned int NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::Add(unsigned short const &);
template unsigned short * NiTMallocInterface<unsigned short>::Allocate(unsigned int);
template void NiTMallocInterface<unsigned short>::Deallocate(unsigned short *);
template unsigned short * NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::GetBase();
template unsigned int NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::GetSize() const;
template void NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::RemoveAll();
template void NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::SetAt(unsigned int, unsigned short const &);
template unsigned int NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::SetAtGrow(unsigned int, unsigned short const &);
template void NiTArray<unsigned short, NiTMallocInterface<unsigned short>>::SetSize(unsigned int);
#endif
