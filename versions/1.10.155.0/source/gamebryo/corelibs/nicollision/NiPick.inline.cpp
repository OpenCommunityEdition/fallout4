// The inline functions and templates of headers that the original's compiler wrote out for NiPick.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::NiTArray(unsigned int, unsigned int);
template NiTScrapArray<NiPick::Record *>::NiTScrapArray(unsigned int, unsigned int);
template NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::~NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>();
template NiTScrapArray<NiPick::Record *>::~NiTScrapArray<NiPick::Record *>();
template NiPick::Record ** NiTScrapHeapInterface<NiPick::Record *>::Allocate(unsigned int);
template void NiTScrapHeapInterface<NiPick::Record *>::Deallocate(NiPick::Record **);
template void NiTScrapHeapInterface<NiPick::Record>::Deallocate(NiPick::Record *);
template unsigned int NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::GetSize() const;
template void NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::RemoveAll();
template void NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::SetAt(unsigned int, NiPick::Record *const &);
